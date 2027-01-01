// As chamadas que podem demorar ou que mudam algo fora do mod. Ficam reunidas para os
// testes trocarem por falsas, inclusive lentas.
// De onde vêm os apps: onde o Windows registra o que é instalado e removido.
struct AppSources {
    std::vector<std::wstring> folders;  // os atalhos do menu Iniciar
    std::wstring packages;              // a chave dos pacotes do usuário (apps da Store)
};

static AppSources ReadAppSources() {
    AppSources out;
    for (const KNOWNFOLDERID* id : {&FOLDERID_Programs, &FOLDERID_CommonPrograms}) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*id, 0, nullptr, &path)))
            out.folders.push_back(path);
        CoTaskMemFree(path);
    }
    out.packages = L"Software\\Classes\\Local Settings\\Software\\Microsoft\\Windows\\CurrentVersion\\AppModel\\Repository\\Packages";
    return out;
}

static bool PackagedHandles(const std::wstring& aumid, const std::wstring& ext);
static void ActivateFiles(const std::wstring& aumid, const std::vector<std::wstring>& files);

struct SystemCalls {
    void (*read[PART_COUNT])(SysState&);
    void (*setWifi)(bool on);
    void (*setBluetooth)(bool on);
    void (*media)(int what);
    void (*watchRadio)(bool on);
    void (*watchMedia)(bool on);
    // O que a ilha vigia para os avisos.
    void (*watchDevices)(bool on);
    std::vector<std::pair<GUID, int>> (*batteries)();
    bool (*link)(WifiLink&);
    bool (*output)(AudioEnd&);
    bool (*drive)(wchar_t letter, std::wstring& label);
    // Notificações.
    NoteList (*notes)(const std::set<uint32_t>& known, bool ask, bool content, bool marks);
    bool (*removeNote)(uint32_t id);
    void (*watchToasts)(bool on);
    bool (*present)();
    // A lista de apps e os ícones, lidos em outras threads.
    std::vector<TrashBin> (*bins)();
    AppSources (*sources)();
    AppDb (*apps)();
    std::shared_ptr<IconImage> (*icon)(const App&, int size);
    // Arquivos soltos no Dock.
    bool (*handles)(const std::wstring& aumid, const std::wstring& ext);
    void (*activate)(const std::wstring& aumid, const std::vector<std::wstring>& files);
    void (*recycle)(const std::vector<std::wstring>& files);
    // Volume e mudo de um app.
    void (*appSound)(const std::wstring& key, float volume, int mute);
};
static void WatchRadio(bool on);
static void WatchMedia(bool on);
static void WatchDevices(bool on);
static bool ReadLink(WifiLink& l);
static bool ReadOutput(AudioEnd& o);
static bool ReadDrive(wchar_t letter, std::wstring& label);
static void RecycleDropped(const std::vector<std::wstring>& files);
SystemCalls g_calls = {{ReadWifi, ReadNetworks, ReadBluetoothRadio, ReadDevices, ReadAirplane, ReadQuiet, ReadBright, ReadOutputs, ReadMedia},
                       SetWifi, SetBluetooth, SendMedia, WatchRadio, WatchMedia, WatchDevices, ReadBatteries, ReadLink, ReadOutput, ReadDrive,
                       ReadNotes, RemoveNote, WatchToasts, PersonPresent, ReadTrashBins, ReadAppSources, ReadApps, LoadAppIcon,
                       PackagedHandles, ActivateFiles, RecycleDropped, ApplyAppSound};

// A lixeira: o sistema de arquivos avisa quando algo entra ou sai da unidade do Windows, e o
// ícone muda na hora. A verificação de tempos em tempos continua como era, para as outras
// unidades e para quando o aviso não vem.
struct TrashWatch {
    std::wstring folder;
    HANDLE change = nullptr, wait = nullptr;
};
std::vector<TrashWatch> g_trashWatch;  // só na thread da interface

// Cada vigia avisa uma vez só e é refeita depois da consulta: uma pasta que sumisse ficaria
// avisando sem parar.
static void CALLBACK TrashChanged(void*, BOOLEAN) {
    PostMessageW(g_ctl, WM_APP_BIN, 0, 0);
}

static void WatchTrash(const std::vector<TrashBin>& bins) {
    std::vector<std::wstring> folders;
    for (auto& b : bins)
        if (b.watch)
            folders.push_back(b.folder);
    if (folders.size() == g_trashWatch.size() && std::equal(folders.begin(), folders.end(), g_trashWatch.begin(), [](auto& a, auto& b) { return a == b.folder; }))
        return;
    for (auto& w : g_trashWatch) {
        if (w.wait)
            UnregisterWaitEx(w.wait, INVALID_HANDLE_VALUE);  // espera o que estiver em andamento
        if (w.change)
            FindCloseChangeNotification(w.change);
    }
    g_trashWatch.clear();
    for (auto& folder : folders) {
        TrashWatch w{folder};
        HANDLE c = FindFirstChangeNotificationW(folder.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME);
        if (c != INVALID_HANDLE_VALUE) {
            w.change = c;
            if (!RegisterWaitForSingleObject(&w.wait, c, TrashChanged, nullptr, INFINITE, WT_EXECUTEONLYONCE))
                w.wait = nullptr;
        }
        g_trashWatch.push_back(std::move(w));
    }
}

static void CheckTrash(bool force) {
    static std::atomic<bool> running, forced;
    static int calls = 0;
    if (force || calls++ % 20 == 0)
        forced = true;
    if (running.exchange(true))
        return;
    std::thread([] {
        static ULONGLONG seen = 0;
        static std::wstring watched;  // as pastas já mandadas para a thread da interface
        auto bins = g_calls.bins();
        ULONGLONG stamp = 1;
        std::wstring folders;
        for (auto& b : bins) {
            stamp = stamp * 31 + b.changed;
            if (b.watch)
                folders += b.folder + L'|';
        }
        bool asked = forced.exchange(false);
        // A interface só é acordada quando há o que vigiar de novo.
        if (asked || folders != watched) {
            watched = folders;
            auto* list = new std::vector<TrashBin>(std::move(bins));
            if (!PostMessageW(g_ctl, WM_APP_BINS, 0, (LPARAM)list))
                delete list;
        }
        SHQUERYRBINFO rb{sizeof rb};
        if ((asked || stamp != seen) && SUCCEEDED(SHQueryRecycleBinW(nullptr, &rb))) {
            seen = stamp;
            PostMessageW(g_ctl, WM_APP_TRASH, rb.i64NumItems > 0, 0);
        }
        running = false;
        if (forced)  // um aviso chegou durante a consulta
            PostMessageW(g_ctl, WM_APP_BIN, 0, 0);
    }).detach();
}

// O que as outras threads descobriram, à espera da thread da interface.
std::mutex g_newsLock;
std::vector<std::function<void()>> g_news;

static void NewsLater(std::function<void()> f) {
    {
        std::lock_guard l(g_newsLock);
        g_news.push_back(std::move(f));
    }
    PostMessageW(g_ctl, WM_APP_NEWS, 0, 0);
}

static void BtFeed(BtSignal s) {
    NewsLater([s = std::move(s)] { g_rules.Bluetooth(s, GetTickCount64()); });
}

// Lê o que veio nas propriedades de um aparelho; a atualização só traz o que mudou.
static void BtRead(winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, winrt::Windows::Foundation::IInspectable> const& props, bool le, BtSignal& s) {
    auto want = BtProperties(le);
    auto get = [&](int i) {
        auto v = props.TryLookup(want[(size_t)i]);
        return v ? v.try_as<winrt::Windows::Foundation::IPropertyValue>() : nullptr;
    };
    using winrt::Windows::Foundation::PropertyType;
    if (auto v = get(0); v && v.Type() == PropertyType::Boolean)
        s.paired = v.GetBoolean();
    if (auto v = get(1); v && v.Type() == PropertyType::Boolean)
        s.on = v.GetBoolean();
    if (auto v = get(2); v && v.Type() == PropertyType::Guid)
        s.container = v.GetGuid();
    int kind = 0, sub = 0;
    if (auto v = get(3); v && v.Type() == PropertyType::UInt16)
        kind = v.GetUInt16();
    if (auto v = get(4); v && v.Type() == PropertyType::UInt16)
        sub = v.GetUInt16();
    if (kind || !s.name.empty())
        s.glyph = DeviceGlyph(le, kind, sub, s.name);
}

// Vigia as conexões nas duas listas. Roda na fila do Bluetooth; com `on` falso, só desfaz.
// Os avisos chegam em threads do Windows e só deixam um recado. Nenhum nome é registrado.
struct DeviceWatch {
    devices::DeviceWatcher watcher{nullptr};
    winrt::event_token added, updated, removed, listed;
};
DeviceWatch* const g_deviceWatch = new DeviceWatch[2];  // nunca destruídas, como as filas
std::mutex g_deviceWatchLock;

static void WatchDevices(bool on) {
    std::lock_guard l(g_deviceWatchLock);
    for (int le = 0; le < 2; le++) {
        DeviceWatch& d = g_deviceWatch[le];
        if (!d.watcher)
            continue;
        try {
            d.watcher.Added(d.added);
            d.watcher.Updated(d.updated);
            d.watcher.Removed(d.removed);
            d.watcher.EnumerationCompleted(d.listed);
            d.watcher.Stop();
            // Parada a vigia, nenhum aviso chega mais: só então o mod pode sair da memória.
            for (int i = 0; i < 100 && d.watcher.Status() == devices::DeviceWatcherStatus::Stopping; i++)
                Sleep(10);
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Vigia do Bluetooth: %08X", (int)e.code());
        }
        d.watcher = nullptr;
    }
    if (!on)
        return;
    for (bool le : {false, true}) {
        DeviceWatch& d = g_deviceWatch[le];
        BtFeed({BtSignal::Reset, le});
        d.watcher = devices::DeviceInformation::CreateWatcher(winrt::hstring(BtQuery(le)), BtProperties(le), devices::DeviceInformationKind::AssociationEndpoint);
        d.added = d.watcher.Added([le](auto&&, devices::DeviceInformation const& info) {
            BtSignal s{BtSignal::Added, le, std::wstring(info.Id())};
            s.name = info.Name();
            BtRead(info.Properties(), le, s);
            BtFeed(std::move(s));
        });
        d.updated = d.watcher.Updated([le](auto&&, devices::DeviceInformationUpdate const& info) {
            BtSignal s{BtSignal::Updated, le, std::wstring(info.Id())};
            BtRead(info.Properties(), le, s);
            BtFeed(std::move(s));
        });
        d.removed = d.watcher.Removed([le](auto&&, devices::DeviceInformationUpdate const& info) {
            BtFeed({BtSignal::Removed, le, std::wstring(info.Id())});
        });
        d.listed = d.watcher.EnumerationCompleted([le](auto&&, auto&&) { BtFeed({BtSignal::Listed, le}); });
        d.watcher.Start();
    }
}

// Conectado a qual rede Wi-Fi. O estado vem do serviço de Wi-Fi e o nome, do perfil de rede
// do Windows: perguntar o nome ao adaptador exigiria o serviço de localização. Roda na fila
// do Wi-Fi.
static bool ReadLink(WifiLink& l) {
    DWORD v;
    if (!K.wlan && WlanOpenHandle(2, nullptr, &v, &K.wlan)) {
        K.wlan = nullptr;
        return false;
    }
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (WlanEnumInterfaces(K.wlan, nullptr, &list) || !list)
        return false;
    GUID adapter{};
    for (DWORD i = 0; i < list->dwNumberOfItems && !l.connected; i++)
        if (list->InterfaceInfo[i].isState == wlan_interface_state_connected) {
            l.connected = true;
            adapter = list->InterfaceInfo[i].InterfaceGuid;
        }
    WlanFreeMemory(list);
    if (!l.connected)
        return true;
    com_ptr<INetworkListManager> nlm;
    com_ptr<IEnumNetworkConnections> connections;
    if (FAILED(CoCreateInstance(CLSID_NetworkListManager, nullptr, CLSCTX_ALL, IID_PPV_ARGS(nlm.put()))) || FAILED(nlm->GetNetworkConnections(connections.put())))
        return true;
    for (;;) {
        com_ptr<INetworkConnection> c;
        ULONG n = 0;
        if (connections->Next(1, c.put(), &n) != S_OK || !n)
            break;
        GUID id{};
        com_ptr<INetwork> network;
        BSTR name = nullptr;
        if (SUCCEEDED(c->GetAdapterId(&id)) && IsEqualGUID(id, adapter) && SUCCEEDED(c->GetNetwork(network.put())) && SUCCEEDED(network->GetName(&name)) && name) {
            l.name = name;
            SysFreeString(name);
            break;
        }
    }
    return true;
}

// A saída de som padrão: qual é, o nome e o aparelho dela. Depois de Endpoint.
static bool ReadOutput(AudioEnd& o) {
    static const PROPERTYKEY container = {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};
    static const PROPERTYKEY form = {{0x1DA5D803, 0xD492, 0x4EDD, {0x8C, 0x23, 0xE0, 0xC0, 0xFF, 0xEE, 0x7F, 0x0E}}, 0};
    com_ptr<IMMDevice> d;
    PWSTR id = nullptr;
    if (!g_sound.devices || FAILED(g_sound.devices->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put())) || FAILED(d->GetId(&id)))
        return false;
    o.id = id;
    CoTaskMemFree(id);
    com_ptr<IPropertyStore> ps;
    if (FAILED(d->OpenPropertyStore(STGM_READ, ps.put())))
        return true;
    PROPVARIANT v;
    PropVariantInit(&v);
    if (SUCCEEDED(ps->GetValue(kPropDeviceName, &v)) && v.vt == VT_LPWSTR)
        o.name = v.pwszVal;
    PropVariantClear(&v);
    if (SUCCEEDED(ps->GetValue(container, &v)) && v.vt == VT_CLSID && v.puuid)
        o.container = *v.puuid;
    PropVariantClear(&v);
    if (SUCCEEDED(ps->GetValue(form, &v)) && v.vt == VT_UI4)  // EndpointFormFactor
        o.glyph = v.ulVal == 3 || v.ulVal == 5 ? L"\uE7F6" : v.ulVal == 9 ? L"\uE7F4" : L"\uE7F5";
    PropVariantClear(&v);
    return true;
}

// Uma unidade removível com um volume montado. Partições internas e um leitor de cartão
// vazio não contam; um disco externo ligado pelo USB conta, mesmo que o Windows o chame de
// fixo. Roda em uma fila própria: o disco pode levar um tempo para responder.
static bool ReadDrive(wchar_t letter, std::wstring& label) {
    const wchar_t root[] = {letter, L':', L'\\', 0}, volume[] = {L'\\', L'\\', L'.', L'\\', letter, L':', 0};
    UINT type = GetDriveTypeW(root);
    if (type != DRIVE_REMOVABLE && type != DRIVE_FIXED)
        return false;
    DWORD mode = 0;
    SetThreadErrorMode(SEM_FAILCRITICALERRORS, &mode);  // sem a janela "insira um disco"
    if (type == DRIVE_FIXED) {
        STORAGE_BUS_TYPE bus = BusTypeUnknown;
        HANDLE h = CreateFileW(volume, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h != INVALID_HANDLE_VALUE) {
            STORAGE_PROPERTY_QUERY q{StorageDeviceProperty, PropertyStandardQuery};
            BYTE b[1024]{};
            DWORD got = 0;
            if (DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof q, b, sizeof b, &got, nullptr) && got >= sizeof(STORAGE_DEVICE_DESCRIPTOR))
                bus = ((STORAGE_DEVICE_DESCRIPTOR*)b)->BusType;
            CloseHandle(h);
        }
        if (bus != BusTypeUsb && bus != BusType1394 && bus != BusTypeSd && bus != BusTypeMmc) {
            SetThreadErrorMode(mode, nullptr);
            return false;
        }
    }
    WCHAR name[MAX_PATH + 1]{};
    bool mounted = false;
    for (int i = 0; i < 4 && !mounted && g_working; i++) {  // o volume pode estar montando
        if (i)
            Sleep(400);
        mounted = GetVolumeInformationW(root, name, MAX_PATH, nullptr, nullptr, nullptr, nullptr, 0);
    }
    SetThreadErrorMode(mode, nullptr);
    label = name;
    return mounted;
}

// Uma leitura pronta, à espera da thread da interface.
struct Reading {
    int part;
    unsigned seen;  // g_edits + 1 quando foi pedida
    ULONGLONG at;   // quando começou
    SysState state;
};
std::mutex g_sysLock;
std::vector<Reading> g_readings;
unsigned g_edits[PART_COUNT];  // mudanças feitas em cada assunto; só a interface usa
std::atomic<unsigned> g_asked[PART_COUNT];  // leitura ainda na fila: o seu `seen`, ou 0

// Descarta as leituras pedidas antes: elas podem trazer o estado anterior.
static void Edited(unsigned parts) {
    for (int p = 0; p < PART_COUNT; p++)
        if (parts >> p & 1)
            g_edits[p]++;
}

static void Request(int part) {
    unsigned want = g_edits[part] + 1;
    if (g_asked[part].exchange(want) == want)
        return;  // já está na fila
    Job(kLaneOf[part], [part, want] {
        unsigned expected = want;
        g_asked[part].compare_exchange_strong(expected, 0);
        Reading r{part, want, GetTickCount64(), {}};
        try {
            g_calls.read[part](r.state);
        } catch (const winrt::hresult_canceled&) {
            return;  // o mod está saindo, ou o Windows não respondeu: fica o que havia
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Leitura %d: %08X", part, (int)e.code());
        }
        {
            std::lock_guard l(g_sysLock);
            g_readings.push_back(std::move(r));
        }
        PostMessageW(g_ctl, WM_APP_SYS, 0, 0);
    });
}

// Uma mudança pedida pela pessoa. Ao terminar, o que ela atinge é lido de novo.
static void Command(int lane, unsigned parts, std::function<void()> f) {
    Edited(parts);
    Job(lane, [parts, f = std::move(f)] {
        try {
            f();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Comando: %08X", (int)e.code());
        }
        PostMessageW(g_ctl, WM_APP_DONE, parts, 0);
    });
}

// O que cada página mostra e, por isso, precisa ler. Calendário e bateria não leem nada daqui.
static unsigned PageParts(int page) {
    switch (page) {
        case PAGE_WIFI:
            return 1 << PART_WIFI | 1 << PART_NETWORKS;
        case PAGE_BLUETOOTH:
            return 1 << PART_BT | 1 << PART_DEVICES;
        case PAGE_SOUND:
            return 1 << PART_SOUND;
        case PAGE_BATTERY:
        case PAGE_CALENDAR:
        case PAGE_WEATHER:
        case PAGE_WIFIKEY:
            return 0;
    }
    return 1 << PART_WIFI | 1 << PART_BT | 1 << PART_AIR | 1 << PART_QUIET | 1 << PART_BRIGHT | 1 << PART_MEDIA;
}

// O Windows avisa, em outra thread, quando o rádio Bluetooth é ligado ou desligado. Roda
// na fila do Bluetooth; com `on` falso, só desfaz.
static void WatchRadio(bool on) {
    if (K.radio)
        K.radio.StateChanged(K.radioToken);
    K.radio = nullptr;
    if (on && (K.radio = BluetoothRadio()))
        K.radioToken = K.radio.StateChanged([](auto&&, auto&&) { PostNotice(WM_APP_BLUETOOTH); });
}

// Avisos da mídia, para a ilha: a sessão atual, a faixa e o estado de reprodução mudam. Roda
// na fila da mídia, a cada leitura, porque a sessão atual pode ter mudado; com `on` falso,
// só desfaz. Os avisos chegam em threads do Windows e só deixam um recado.
static void WatchMedia(bool on) {
    auto drop = [] {
        if (!K.seen)
            return;
        try {
            K.seen.PlaybackInfoChanged(K.playbackToken);
            K.seen.MediaPropertiesChanged(K.propertiesToken);
        } catch (const winrt::hresult_error&) {  // o app já fechou
        }
        K.seen = nullptr;
    };
    if (!on) {
        drop();
        if (K.watching) {
            try {
                K.mgr.CurrentSessionChanged(K.currentToken);
                K.mgr.SessionsChanged(K.sessionsToken);
            } catch (const winrt::hresult_error&) {
            }
            K.watching = false;
        }
        return;
    }
    if (!K.mgr)
        K.mgr = Await(media::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    if (!K.watching) {
        K.currentToken = K.mgr.CurrentSessionChanged([](auto&&, auto&&) { PostNotice(WM_APP_MEDIA); });
        K.sessionsToken = K.mgr.SessionsChanged([](auto&&, auto&&) { PostNotice(WM_APP_MEDIA); });
        K.watching = true;
    }
    auto ses = g_pickSession(K.mgr);
    if (ses == K.seen)
        return;
    drop();
    if (!ses)
        return;
    K.playbackToken = ses.PlaybackInfoChanged([](auto&&, auto&&) { PostNotice(WM_APP_MEDIA); });
    K.propertiesToken = ses.MediaPropertiesChanged([](auto&&, auto&&) {
        g_artStale = true;
        PostNotice(WM_APP_MEDIA);
    });
    K.seen = ses;
}

// Um adaptador Bluetooth ligado ou retirado.
static DWORD CALLBACK RadioArrived(HCMNOTIFICATION, PVOID, CM_NOTIFY_ACTION, PCM_NOTIFY_EVENT_DATA, DWORD) {
    PostNotice(WM_APP_RADIO);
    return ERROR_SUCCESS;
}

static const GUID kBluetoothRadio = {0x0850302A, 0xB344, 0x4FDA, {0x9B, 0xE9, 0x90, 0x57, 0x6B, 0x8D, 0x46, 0xF0}};
static const GUID kPowerSource = {0x5D3E9A59, 0xE9D5, 0x4B00, {0xA6, 0xBD, 0xFF, 0x34, 0xFF, 0x51, 0x65, 0x48}};
static const GUID kBatteryLevel = {0xA7AD8041, 0xB45A, 0x4CAE, {0x87, 0xA3, 0xEE, 0xCB, 0xB4, 0x68, 0xA9, 0xE1}};
static const GUID kDisplayState = {0x6FE69556, 0x704A, 0x47A0, {0x8F, 0x24, 0xC2, 0x8D, 0x93, 0x6F, 0xDA, 0x47}};

// O brilho escolhido pela pessoa, nas teclas ou em um controle: o Windows o guarda no plano
// de energia. Escurecer sozinho (inatividade, economia de energia, sensor) não muda esse valor.
static const GUID kBrightness = {0xADED5E82, 0xB909, 0x4619, {0x99, 0x49, 0xF5, 0xD7, 0x1D, 0xAC, 0x0B, 0xCB}};

struct Notices {
    bool session = false;
    HANDLE net = nullptr;
    HPOWERNOTIFY power[4]{}, suspend{};
    HCMNOTIFICATION radio{};
} g_notices;

static void SensesApply();
static void SensesStop();

constexpr DWORD kInviteAfter = 20000;  // o convite das notificações não disputa com a partida
ULONGLONG g_inviteFrom;

// Pede ao Windows para avisar as mudanças, em vez de perguntar a toda hora. O volume e a
// saída de som são pedidos em Endpoint.
static void StartNotices() {
    g_pending = 0;
    NotifyIpInterfaceChange(AF_UNSPEC, NetChanged, nullptr, FALSE, &g_notices.net);
    const GUID* what[] = {&kPowerSource, &kBatteryLevel, &kDisplayState, &kBrightness};
    for (int i = 0; i < 4; i++)
        g_notices.power[i] = RegisterPowerSettingNotification(g_ctl, what[i], DEVICE_NOTIFY_WINDOW_HANDLE);
    g_notices.suspend = RegisterSuspendResumeNotification(g_ctl, DEVICE_NOTIFY_WINDOW_HANDLE);
    CM_NOTIFY_FILTER f{};
    f.cbSize = sizeof f;
    f.FilterType = CM_NOTIFY_FILTER_TYPE_DEVICEINTERFACE;
    f.u.DeviceInterface.ClassGuid = kBluetoothRadio;
    if (CM_Register_Notification(&f, nullptr, RadioArrived, &g_notices.radio) != CR_SUCCESS)
        g_notices.radio = nullptr;
    Job(LANE_BT, [] { g_calls.watchRadio(true); });
    // Bloqueio da sessão: a ilha não mostra nada na tela bloqueada.
    g_notices.session = WTSRegisterSessionNotification(g_ctl, NOTIFY_FOR_THIS_SESSION);
    IslandMediaRefresh();
    g_rules.Start(GetTickCount64());  // o que já está ligado não é notícia
    g_inviteFrom = GetTickCount64() + kInviteAfter;
    SensesApply();
}

// Depois de StopWorkers, para a fila do Bluetooth não refazer o que se desfaz aqui.
static void StopNotices() {
    if (g_notices.net)
        CancelMibChangeNotify2(g_notices.net);
    for (auto p : g_notices.power)
        if (p)
            UnregisterPowerSettingNotification(p);
    if (g_notices.suspend)
        UnregisterSuspendResumeNotification(g_notices.suspend);
    if (g_notices.radio)
        CM_Unregister_Notification(g_notices.radio);
    if (g_notices.session)
        WTSUnRegisterSessionNotification(g_ctl);
    g_notices = {};
    try {
        g_calls.watchRadio(false);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Bluetooth: %08X", (int)e.code());
    }
    try {
        g_calls.watchMedia(false);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Mídia: %08X", (int)e.code());
    }
    SensesStop();
    ReleaseVolume();
    ReleaseDevices();
}

static void StartWorkers() {
    if (!g_stopEvent)
        g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ResetEvent(g_stopEvent);
    g_working = true;
    for (int i = 0; i < LANE_COUNT; i++) {
        std::lock_guard l(g_lanes[i].lock);
        RunLane(g_lanes[i]);
    }
}

// Encerra as threads e espera por elas: nada pode continuar rodando depois que o mod sai.
static void StopWorkers() {
    g_working = false;
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    std::vector<HANDLE> threads;
    for (int i = 0; i < LANE_COUNT; i++) {
        Lane& lane = g_lanes[i];
        {
            std::lock_guard l(lane.lock);
            lane.jobs.clear();
            if (lane.thread)
                threads.push_back(lane.thread);
            lane.thread = nullptr;
        }
        lane.ready.notify_all();
    }
    if (g_brightThread) {
        { std::lock_guard l(g_brightLock); }
        g_brightReady.notify_all();
        threads.push_back(g_brightThread);
        g_brightThread = nullptr;
    }
    StopFrames();
    if (g_frameThread) {
        threads.push_back(g_frameThread);
        g_frameThread = nullptr;
    }
    if (!threads.empty() && WaitForMultipleObjects((DWORD)threads.size(), threads.data(), TRUE, 3000) == WAIT_TIMEOUT)
        Wh_Log(L"Uma leitura do sistema não terminou a tempo");
    for (HANDLE t : threads)
        CloseHandle(t);
    for (auto& a : g_asked)
        a = 0;
}

// A consulta do aviso de versão nova (o resto está junto dos menus da barra).
static int HoursNow() {
    FILETIME t;
    GetSystemTimeAsFileTime(&t);
    return (int)(((ULONGLONG)t.dwHighDateTime << 32 | t.dwLowDateTime) / 36000000000ULL);
}

// Roda em uma fila própria: a internet pode demorar.
static void AskLatest() {
    const WH_URL_CONTENT* c = Wh_GetUrlContent(kLatestUrl, nullptr);
    // Sem internet ou recusada. O limite de uso do GitHub é por endereço de internet, que
    // muita gente pode dividir: se contasse como a consulta do dia, o aviso poderia nunca vir.
    if (!c || c->statusCode != 200) {
        g_retryAt = GetTickCount64() + 3600000;
        if (c)
            Wh_FreeUrlContent(c);
        return;
    }
    Wh_SetIntValue(L"updateCheckedAt", HoursNow());
    std::wstring tag;
    if (c->data && c->length < 1 << 20) {
        try {
            wdj::JsonObject o{nullptr};
            if (wdj::JsonObject::TryParse(winrt::to_hstring(std::string_view(c->data, c->length)), o))
                tag = o.GetNamedString(L"tag_name", L"");
        } catch (const winrt::hresult_error&) {  // não é texto, ou tag_name não é uma palavra
        }
    }
    Wh_FreeUrlContent(c);
    std::array<int, 4> n;
    if (ParseVersion(tag, n))
        Wh_SetStringValue(L"updateLatest", tag.c_str() + (tag[0] == L'v'));
}

// Chamada a cada minuto; quase sempre não há nada a fazer.
static void CheckUpdate() {
    if (!S.updateCheck || GetTickCount64() < g_retryAt || abs(HoursNow() - Wh_GetIntValue(L"updateCheckedAt", 0)) < 24)
        return;
    if (!g_checking.exchange(true))
        Job(LANE_UPDATE, [] {
            AskLatest();
            g_checking = false;
        });
}

// Volume e mudo de um app. Um arraste pede mais rápido do que o Windows responde: de cada app,
// só o último pedido é aplicado.
std::mutex g_appSoundLock;
std::map<std::wstring, std::pair<float, int>> g_appSound;

static void SetAppSound(const std::wstring& key, float volume, int mute) {
    for (auto& a : Y.apps)
        if (AudioKey(a) == key) {
            if (volume >= 0)
                a.volume = std::min(volume, 1.f);
            if (mute >= 0)
                a.muted = mute;
        }
    {
        std::lock_guard l(g_appSoundLock);
        auto& want = g_appSound.try_emplace(key, -1.f, -1).first->second;
        if (volume >= 0)
            want.first = std::min(volume, 1.f);
        if (mute >= 0)
            want.second = mute;
    }
    Edited(1 << PART_SOUND);  // uma leitura já pedida não desfaz a mudança
    Job(LANE_SOUND, [] {
        decltype(g_appSound) now;
        {
            std::lock_guard l(g_appSoundLock);
            now.swap(g_appSound);
        }
        for (auto& [app, want] : now)
            g_calls.appSound(app, want.first, want.second);
    });
}

static void SetVolume(float v) {
    if (auto e = Endpoint()) {
        e->SetMasterVolumeLevelScalar(std::clamp(v, 0.f, 1.f), nullptr);
        if (v > 0)
            e->SetMute(FALSE, nullptr);
        UpdateVolume();
    }
}
