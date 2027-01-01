////////////////////////////////////////////////////////////////////////////////
// Estado do sistema: rádios, brilho, som e mídia. Tudo o que pode demorar roda em
// uma thread própria, que publica uma cópia do estado para a interface.

static void RefreshSystem(bool scan);
static void RequestParts(unsigned parts);
static unsigned PageParts(int page);
static void OnToggle();
static void MediaCommand(int what);
static void CloseStart();
static void UpdateWidgetVisibility();

// As redes que pedem só uma senha; nas outras (de empresa, abertas com página de entrada),
// quem conecta é o painel do Windows.
enum { AUTH_OTHER, AUTH_WPA, AUTH_WPA2, AUTH_WPA3 };
struct Network {
    std::wstring ssid, profile;
    int bars = 0;
    bool secure = false, connected = false;
    int auth = AUTH_OTHER;
    bool tkip = false;  // cifra antiga, no lugar da AES
    DOT11_SSID id{};    // o nome como o roteador o anuncia
};
struct AudioOut {
    std::wstring id, name;
    bool current = false;
};
// Um app com o som aberto na saída atual, como no mixer de volume do Windows. Sem `path` nem
// `aumid`, são os sons do sistema.
struct AudioApp {
    std::wstring aumid, path;
    float volume = 1;
    bool muted = false;
};
// O que identifica o app de uma sessão de som: o mesmo app, uma linha só.
static std::wstring AudioKey(const AudioApp& a) { return Lower(a.aumid.empty() ? a.path : a.aumid); }
struct BtDevice {
    std::wstring name;
    bool on = false;
    int battery = -1;  // -1: o dispositivo não informa
    PCWSTR glyph = L"\uE702";
};
struct SysState {
    bool wifi = false, wifiOn = false, wifiDenied = false;
    std::wstring ssid;
    std::vector<Network> nets;
    bool bt = false, btOn = false;
    std::vector<BtDevice> devices;
    bool air = false;
    bool quietOk = false, quiet = false;
    int bright = -1;
    std::vector<AudioOut> outs;
    std::vector<AudioApp> apps;
    bool media = false, playing = false;
    bool session = false;  // há uma sessão de mídia, mesmo sem título
    std::wstring title, artist, source;  // source: o app dono da sessão
    std::shared_ptr<IconImage> art;
    unsigned read = 0;  // quais assuntos já foram lidos alguma vez
} Y;

// Assuntos que os painéis mostram. Cada um é lido e publicado por conta própria.
enum { PART_WIFI, PART_NETWORKS, PART_BT, PART_DEVICES, PART_AIR, PART_QUIET, PART_BRIGHT, PART_SOUND, PART_MEDIA, PART_COUNT };

// Filas, cada uma com a própria thread, para um assunto lento não atrasar os outros. As
// mudanças de um assunto ficam na fila da leitura dele, na ordem em que foram pedidas; os
// comandos de mídia têm a sua, para a música obedecer mesmo com uma leitura presa.
enum { LANE_WIFI, LANE_BT, LANE_DEVICES, LANE_RADIO, LANE_BRIGHT, LANE_SOUND, LANE_MEDIA, LANE_COMMAND, LANE_UPDATE, LANE_DRIVE, LANE_NOTE, LANE_JOIN, LANE_COUNT };
static const int kLaneOf[PART_COUNT] = {LANE_WIFI, LANE_WIFI, LANE_BT, LANE_DEVICES, LANE_RADIO, LANE_RADIO, LANE_BRIGHT, LANE_SOUND, LANE_MEDIA};

struct Lane {
    std::mutex lock;
    std::condition_variable ready;
    std::deque<std::function<void()>> jobs;
    HANDLE thread = nullptr;  // criada no primeiro uso
};
Lane* const g_lanes = new Lane[LANE_COUNT];  // nunca destruídas: uma thread presa pode usá-las até o fim
std::atomic<bool> g_working;  // as filas podem criar e manter threads
HANDLE g_stopEvent;           // sinalizado quando o mod está saindo

static DWORD WINAPI LaneThread(void* p) {
    KeepMta();
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Lane& lane = *(Lane*)p;
    for (;;) {
        std::function<void()> f;
        {
            std::unique_lock l(lane.lock);
            lane.ready.wait(l, [&] { return !g_working || !lane.jobs.empty(); });
            if (!g_working)
                break;
            f = std::move(lane.jobs.front());
            lane.jobs.pop_front();
        }
        try {
            f();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Tarefa: %08X", (int)e.code());
        } catch (...) {
        }
    }
    CoUninitialize();
    return 0;
}

// Com a fila travada.
static void RunLane(Lane& lane) {
    if (g_working && !lane.thread && !lane.jobs.empty())
        lane.thread = CreateThread(nullptr, 0, LaneThread, &lane, 0, nullptr);
}

static void Job(int which, std::function<void()> f) {
    Lane& lane = g_lanes[which];
    {
        std::lock_guard l(lane.lock);
        lane.jobs.push_back(std::move(f));
        RunLane(lane);
    }
    lane.ready.notify_one();
}

// Espera uma chamada assíncrona do Windows sem prender a saída do mod: desiste quando ele
// está saindo ou quando a resposta demora demais.
template <class T>
static auto Await(T const& op, DWORD limit = 20000) {
    auto done = std::make_shared<winrt::handle>(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    op.Completed([done](auto&&, auto&&) { SetEvent(done->get()); });
    HANDLE wait[] = {done->get(), g_stopEvent};
    if (WaitForMultipleObjects(g_stopEvent ? 2 : 1, wait, FALSE, limit) != WAIT_OBJECT_0) {
        op.Cancel();
        throw winrt::hresult_canceled();
    }
    return op.GetResults();
}

namespace media = winrt::Windows::Media::Control;
namespace radios = winrt::Windows::Devices::Radios;
namespace devices = winrt::Windows::Devices::Enumeration;

// Objetos usados apenas pela thread de trabalho.
struct Worker {
    HANDLE wlan = nullptr;  // usado só pela fila do Wi-Fi
    GUID wlanId{};
    media::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};  // só pela fila de mídia
    media::GlobalSystemMediaTransportControlsSessionManager remote{nullptr};  // só pela de comandos
    // A sessão e o gerenciador vigiados, para a ilha. Só pela fila de mídia.
    media::GlobalSystemMediaTransportControlsSession seen{nullptr};
    winrt::event_token playbackToken, propertiesToken, currentToken, sessionsToken;
    bool watching = false;
    std::wstring artKey;
    std::shared_ptr<IconImage> art;
    radios::Radio radio{nullptr};  // o rádio Bluetooth vigiado
    winrt::event_token radioToken;
};
Worker& K = *new Worker;  // sem destrutor, pelo mesmo motivo de `G`

// Preenche se há Wi-Fi e se está ligado. Devolve verdadeiro quando há o que consultar.
static bool ReadWifiRadio(SysState& s) {
    DWORD v;
    if (!K.wlan && WlanOpenHandle(2, nullptr, &v, &K.wlan)) {
        K.wlan = nullptr;
        return false;
    }
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (WlanEnumInterfaces(K.wlan, nullptr, &list) || !list)
        return false;
    if (list->dwNumberOfItems) {
        s.wifi = true;
        K.wlanId = list->InterfaceInfo[0].InterfaceGuid;
    }
    WlanFreeMemory(list);
    if (!s.wifi)
        return false;
    DWORD cb = 0;
    WLAN_RADIO_STATE* rs = nullptr;
    if (!WlanQueryInterface(K.wlan, &K.wlanId, wlan_intf_opcode_radio_state, nullptr, &cb, (void**)&rs, nullptr) && rs) {
        for (DWORD i = 0; i < rs->dwNumberOfPhys; i++)
            s.wifiOn |= rs->PhyRadioState[i].dot11SoftwareRadioState == dot11_radio_state_on && rs->PhyRadioState[i].dot11HardwareRadioState != dot11_radio_state_off;
        WlanFreeMemory(rs);
    }
    return s.wifiOn;
}

static std::wstring SsidText(const DOT11_SSID& d) {
    std::wstring w(33, 0);
    w.resize((size_t)std::max(0, MultiByteToWideChar(CP_UTF8, 0, (const char*)d.ucSSID, (int)d.uSSIDLength, w.data(), 33)));
    return w;
}

// Ligado e em qual rede: o que a página principal mostra.
static void ReadWifi(SysState& s) {
    if (!ReadWifiRadio(s))
        return;
    DWORD cb = 0;
    WLAN_CONNECTION_ATTRIBUTES* ca = nullptr;
    if (!WlanQueryInterface(K.wlan, &K.wlanId, wlan_intf_opcode_current_connection, nullptr, &cb, (void**)&ca, nullptr) && ca) {
        if (ca->isState == wlan_interface_state_connected)
            s.ssid = SsidText(ca->wlanAssociationAttributes.dot11Ssid);
        WlanFreeMemory(ca);
    }
}

std::atomic<bool> g_scan;  // a página de Wi-Fi acabou de abrir: procurar redes novas

static void ReadNetworks(SysState& s) {
    if (!ReadWifiRadio(s))
        return;
    if (g_scan.exchange(false))
        WlanScan(K.wlan, &K.wlanId, nullptr, nullptr, nullptr);
    WLAN_AVAILABLE_NETWORK_LIST* nl = nullptr;
    DWORD e = WlanGetAvailableNetworkList(K.wlan, &K.wlanId, 0, nullptr, &nl);
    s.wifiDenied = e == ERROR_ACCESS_DENIED;  // exige o serviço de localização
    if (e || !nl)
        return;
    std::map<std::wstring, Network> by;
    for (DWORD i = 0; i < nl->dwNumberOfItems; i++) {
        auto& n = nl->Network[i];
        std::wstring ssid = SsidText(n.dot11Ssid);
        if (ssid.empty())
            continue;
        auto& d = by[ssid];
        d.ssid = ssid;
        d.bars = std::max(d.bars, std::clamp((int)n.wlanSignalQuality / 25 + 1, 1, 4));
        d.secure |= !!n.bSecurityEnabled;
        d.connected |= !!(n.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED);
        d.id = n.dot11Ssid;
        const auto a = n.dot11DefaultAuthAlgorithm;
        const auto cipher = n.dot11DefaultCipherAlgorithm;
        const int auth = a == DOT11_AUTH_ALGO_WPA3_SAE ? AUTH_WPA3 : a == DOT11_AUTH_ALGO_RSNA_PSK ? AUTH_WPA2 : a == DOT11_AUTH_ALGO_WPA_PSK ? AUTH_WPA : AUTH_OTHER;
        if (n.bSecurityEnabled && n.bNetworkConnectable && n.dot11BssType == dot11_BSS_type_infrastructure && auth > d.auth &&
            (cipher == DOT11_CIPHER_ALGO_CCMP || cipher == DOT11_CIPHER_ALGO_TKIP)) {
            d.auth = auth;
            d.tkip = cipher == DOT11_CIPHER_ALGO_TKIP;
        }
        if (n.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE)
            d.profile = n.strProfileName;
    }
    WlanFreeMemory(nl);
    for (auto& i : by)
        s.nets.push_back(i.second);
    std::stable_sort(s.nets.begin(), s.nets.end(), [](const Network& a, const Network& b) {
        auto k = [](const Network& n) { return std::make_tuple(!n.connected, n.profile.empty(), -n.bars); };
        return k(a) < k(b);
    });
}

static void SetWifi(bool on) {
    WLAN_RADIO_STATE* rs = nullptr;
    DWORD cb = 0;
    if (WlanQueryInterface(K.wlan, &K.wlanId, wlan_intf_opcode_radio_state, nullptr, &cb, (void**)&rs, nullptr) || !rs)
        return;
    for (DWORD i = 0; i < rs->dwNumberOfPhys; i++) {
        WLAN_PHY_RADIO_STATE p = rs->PhyRadioState[i];
        p.dot11SoftwareRadioState = on ? dot11_radio_state_on : dot11_radio_state_off;
        if (DWORD e = WlanSetInterface(K.wlan, &K.wlanId, wlan_intf_opcode_radio_state, sizeof p, &p, nullptr))
            Wh_Log(L"Wi-Fi: erro %u", e);
    }
    WlanFreeMemory(rs);
}

static void Command(int lane, unsigned parts, std::function<void()> f);

static void Join(const Network& n) {
    if (n.profile.empty()) {
        Open(L"ms-availablenetworks:");  // o que não se resolve com uma senha é com o Windows
        return;
    }
    Command(LANE_WIFI, 1 << PART_WIFI | 1 << PART_NETWORKS, [p = n.profile] {
        WLAN_CONNECTION_PARAMETERS c{wlan_connection_mode_profile, p.c_str(), nullptr, nullptr, dot11_BSS_type_any, 0};
        WlanConnect(K.wlan, &K.wlanId, &c, nullptr);
        Sleep(1500);  // tempo para conectar antes de ler de novo
    });
}

static radios::Radio BluetoothRadio() {
    for (auto r : Await(radios::Radio::GetRadiosAsync()))
        if (r.Kind() == radios::RadioKind::Bluetooth)
            return r;
    return nullptr;
}

// Categoria anunciada pelo dispositivo ou, na falta dela, o que o nome sugere.
static PCWSTR DeviceGlyph(bool le, int kind, int sub, const std::wstring& name) {
    enum { PHONE, PC, SOUND, HEADPHONES, HEADSET, MIC, KEYBOARD, MOUSE, GAME, PEN, WATCH, DISPLAY, PRINTER, CAMERA, CAR, NONE } t = NONE;
    if (le) {
        switch (kind) {
            case 1: t = PHONE; break;
            case 2: t = PC; break;
            case 3: t = WATCH; break;
            case 5: t = DISPLAY; break;
            case 15: t = sub == 1 ? KEYBOARD : sub == 2 ? MOUSE : sub == 3 || sub == 4 ? GAME : sub == 5 || sub == 7 ? PEN : NONE; break;
            case 33: t = SOUND; break;
            case 37: t = sub == 2 ? HEADSET : HEADPHONES; break;
        }
    } else {
        switch (kind) {
            case 1: t = PC; break;
            case 2: t = PHONE; break;
            case 4: t = sub == 1 || sub == 2 ? HEADSET : sub == 4 ? MIC : sub == 6 ? HEADPHONES : sub == 8 ? CAR : sub == 5 || sub == 7 || sub == 10 ? SOUND : sub >= 11 && sub <= 16 ? DISPLAY : NONE; break;
            case 5: t = sub & 16 ? KEYBOARD : sub & 32 ? MOUSE : (sub & 15) == 1 || (sub & 15) == 2 ? GAME : (sub & 15) == 5 || (sub & 15) == 7 ? PEN : NONE; break;
            case 6: t = sub & 32 ? PRINTER : sub & 8 ? CAMERA : DISPLAY; break;
            case 7: t = sub == 1 ? WATCH : NONE; break;
        }
    }
    if (t == NONE || t == HEADSET) {
        static const struct {
            PCWSTR word;
            int type;
        } words[] = {{L"mouse", MOUSE}, {L"mx master", MOUSE}, {L"mx anywhere", MOUSE}, {L"teclado", KEYBOARD}, {L"keyboard", KEYBOARD}, {L"keys", KEYBOARD}, {L"buds", HEADPHONES}, {L"airpods", HEADPHONES}, {L"fone", HEADPHONES}, {L"headphone", HEADPHONES}, {L"earphone", HEADPHONES}, {L"wh-1000", HEADPHONES}, {L"wf-1000", HEADPHONES}, {L"headset", HEADSET}, {L"xbox", GAME}, {L"controller", GAME}, {L"controle", GAME}, {L"gamepad", GAME}, {L"joy-con", GAME}, {L"caneta", PEN}, {L"stylus", PEN}, {L"watch", WATCH}, {L"speaker", SOUND}, {L"caixa de som", SOUND}, {L"soundbar", SOUND}};
        std::wstring n = Lower(name);
        for (auto& w : words)
            if (n.find(w.word) != n.npos) {
                t = decltype(t)(w.type);
                break;
            }
    }
    static const PCWSTR g[] = {L"\uE8EA", L"\uE7F8", L"\uE7F5", L"\uE7F6", L"\uE95B", L"\uE720", L"\uE92E", L"\uE962", L"\uE7FC", L"\uE70F", L"\uE916", L"\uE7F4", L"\uE749", L"\uE722", L"\uE804", L"\uE702"};
    return g[t];
}

// O Windows guarda a carga em um dos nós do dispositivo. Todos os nós de um mesmo
// aparelho têm o mesmo contêiner.
static std::vector<std::pair<GUID, int>> ReadBatteries() {
    static const DEVPROPKEY level = {{0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2};
    static const DEVPROPKEY container = {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};
    std::vector<std::pair<GUID, int>> r;
    for (PCWSTR e : {L"BTHLE", L"BTHENUM", L"BTHHFENUM", L"BTHLEDEVICE"}) {
        ULONG n = 0, flags = CM_GETIDLIST_FILTER_ENUMERATOR | CM_GETIDLIST_FILTER_PRESENT;
        if (CM_Get_Device_ID_List_SizeW(&n, e, flags) != CR_SUCCESS || !n)
            continue;
        std::vector<WCHAR> ids(n + 1);
        if (CM_Get_Device_ID_ListW(e, ids.data(), n, flags) != CR_SUCCESS)
            continue;
        for (PWSTR p = ids.data(); *p; p += wcslen(p) + 1) {
            DEVINST node;
            DEVPROPTYPE type;
            BYTE v = 0;
            GUID id{};
            ULONG size = sizeof v;
            if (CM_Locate_DevNodeW(&node, p, CM_LOCATE_DEVNODE_NORMAL) != CR_SUCCESS || CM_Get_DevNode_PropertyW(node, &level, &type, &v, &size, 0) != CR_SUCCESS || type != DEVPROP_TYPE_BYTE || v > 100)
                continue;
            size = sizeof id;
            if (CM_Get_DevNode_PropertyW(node, &container, &type, (BYTE*)&id, &size, 0) == CR_SUCCESS)
                r.push_back({id, v});
        }
    }
    return r;
}

static void SetBluetooth(bool on) {
    Await(radios::Radio::RequestAccessAsync());
    if (auto r = BluetoothRadio())
        Await(r.SetStateAsync(on ? radios::RadioState::On : radios::RadioState::Off));
    Sleep(400);
}

// Só o rádio: é o que a página principal mostra, sem procurar aparelhos.
static void ReadBluetoothRadio(SysState& s) {
    auto r = BluetoothRadio();
    s.bt = !!r;
    s.btOn = r && r.State() == radios::RadioState::On;
}

// Os aparelhos pareados, na lista clássica ou na de baixa energia: a mesma consulta para
// ler e para vigiar. `IssueInquiry:=False`: nada de procurar aparelhos novos pelo ar.
static std::vector<winrt::hstring> BtProperties(bool le) {
    std::wstring type = le ? L"System.Devices.Aep.Bluetooth.Le.Appearance." : L"System.Devices.Aep.Bluetooth.Cod.";
    return {L"System.Devices.Aep.IsPaired", L"System.Devices.Aep.IsConnected", L"System.Devices.Aep.ContainerId",
            winrt::hstring(type + (le ? L"Category" : L"Major")), winrt::hstring(type + (le ? L"Subcategory" : L"Minor"))};
}

static std::wstring BtQuery(bool le) {
    return std::wstring(L"System.Devices.DevObjectType:=5 AND System.Devices.Aep.ProtocolId:=\"") + (le ? L"{BB7BB05E-5972-42B5-94FC-76EAA7084D49}" : L"{E0CBF06C-CD8B-4647-BB8A-263B43F0F974}") +
           L"\" AND (System.Devices.Aep.IsPaired:=System.StructuredQueryType.Boolean#True OR System.Devices.Aep.Bluetooth.IssueInquiry:=System.StructuredQueryType.Boolean#False)";
}

static void ReadDevices(SysState& s) {
    ReadBluetoothRadio(s);
    if (!s.btOn)
        return;
    auto batteries = ReadBatteries();
    std::vector<GUID> seen;
    // Fones costumam aparecer duas vezes: pelo Bluetooth clássico e pelo de baixa energia.
    for (bool le : {false, true}) {
        auto want = BtProperties(le);
        for (auto d : Await(devices::DeviceInformation::FindAllAsync(winrt::hstring(BtQuery(le)), std::vector(want), devices::DeviceInformationKind::AssociationEndpoint))) {
            auto props = d.Properties();
            auto get = [&](int i) {
                auto v = props.TryLookup(want[(size_t)i]);
                return v ? v.try_as<winrt::Windows::Foundation::IPropertyValue>() : nullptr;
            };
            auto flag = [&](int i) {
                auto v = get(i);
                return v && v.Type() == winrt::Windows::Foundation::PropertyType::Boolean && v.GetBoolean();
            };
            auto number = [&](int i) {
                auto v = get(i);
                return v && v.Type() == winrt::Windows::Foundation::PropertyType::UInt16 ? v.GetUInt16() : 0;
            };
            if (!flag(0))
                continue;
            GUID id{};
            if (auto v = get(2); v && v.Type() == winrt::Windows::Foundation::PropertyType::Guid)
                id = v.GetGuid();
            BtDevice b;
            b.name = d.Name();
            b.on = flag(1);
            b.glyph = DeviceGlyph(le, number(3), number(4), b.name);
            if (b.on)
                for (auto& i : batteries)
                    if (IsEqualGUID(i.first, id))
                        b.battery = b.battery < 0 ? i.second : std::min(b.battery, i.second);
            size_t at = 0;
            while (at < seen.size() && (!IsEqualGUID(seen[at], id) || IsEqualGUID(id, GUID{})))
                at++;
            if (at == seen.size()) {
                seen.push_back(id);
                s.devices.push_back(b);
            } else if (b.on && !s.devices[at].on) {
                s.devices[at].on = true;
                s.devices[at].battery = b.battery;
            }
        }
    }
    std::stable_sort(s.devices.begin(), s.devices.end(), [](auto& a, auto& b) { return a.on > b.on; });
    if (s.devices.size() > 8)
        s.devices.resize(8);
}

static const CLSID kWbemLocator = {0x4590F811, 0x1D3A, 0x11D0, {0x89, 0x1F, 0x00, 0xAA, 0x00, 0x4B, 0x2E, 0x24}};

using Wmi = com_ptr<IWbemServices>;

static bool Connect(Wmi& wmi) {
    if (wmi)
        return true;
    com_ptr<IWbemLocator> loc;
    if (FAILED(CoCreateInstance(kWbemLocator, nullptr, CLSCTX_ALL, IID_PPV_ARGS(loc.put()))))
        return false;
    BSTR ns = SysAllocString(L"ROOT\\WMI");
    HRESULT hr = loc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, wmi.put());
    SysFreeString(ns);
    if (FAILED(hr))
        return false;
    CoSetProxyBlanket(wmi.get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
    return true;
}

static com_ptr<IWbemClassObject> WmiFirst(Wmi& wmi, PCWSTR query) {
    com_ptr<IWbemClassObject> o;
    com_ptr<IEnumWbemClassObject> en;
    if (!Connect(wmi))
        return o;
    BSTR lang = SysAllocString(L"WQL"), q = SysAllocString(query);
    ULONG n = 0;
    if (SUCCEEDED(wmi->ExecQuery(lang, q, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, en.put())))
        en->Next(2000, 1, o.put(), &n);
    SysFreeString(lang);
    SysFreeString(q);
    return o;
}

static int ReadBrightness(Wmi& wmi) {
    auto o = WmiFirst(wmi, L"SELECT CurrentBrightness FROM WmiMonitorBrightness WHERE Active=TRUE");
    VARIANT v;
    VariantInit(&v);
    if (!o || FAILED(o->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr)))
        return -1;
    return v.bVal;
}

// O método do Windows que altera o brilho, já localizado para as gravações seguidas.
struct BrightnessMethod {
    com_ptr<IWbemClassObject> in;
    VARIANT path;

    BrightnessMethod() { VariantInit(&path); }
    ~BrightnessMethod() { VariantClear(&path); }
    BrightnessMethod(const BrightnessMethod&) = delete;

    bool Find(Wmi& wmi) {
        auto o = WmiFirst(wmi, L"SELECT * FROM WmiMonitorBrightnessMethods WHERE Active=TRUE");
        if (!o || FAILED(o->Get(L"__RELPATH", 0, &path, nullptr, nullptr)) || path.vt != VT_BSTR)
            return false;
        BSTR cls = SysAllocString(L"WmiMonitorBrightnessMethods");
        com_ptr<IWbemClassObject> def, sig;
        bool ok = SUCCEEDED(wmi->GetObject(cls, 0, nullptr, def.put(), nullptr)) && SUCCEEDED(def->GetMethod(L"WmiSetBrightness", 0, sig.put(), nullptr)) &&
                  SUCCEEDED(sig->SpawnInstance(0, in.put()));
        SysFreeString(cls);
        return ok;
    }
    bool Set(Wmi& wmi, int level) {
        VARIANT v;
        v.vt = VT_I4;
        v.lVal = 0;
        in->Put(L"Timeout", 0, &v, 0);
        v.vt = VT_UI1;
        v.bVal = (BYTE)level;
        in->Put(L"Brightness", 0, &v, 0);
        BSTR method = SysAllocString(L"WmiSetBrightness");
        HRESULT hr = wmi->ExecMethod(path.bstrVal, method, 0, nullptr, in.get(), nullptr, nullptr);
        SysFreeString(method);
        return SUCCEEDED(hr);
    }
};

std::mutex g_brightLock;
std::condition_variable g_brightReady;
int g_brightTarget = -1;  // -1: nada a fazer
ULONGLONG g_brightAt = 0;  // último ajuste feito pelo usuário; só a interface usa
int g_brightShown = 0;     // o brilho no indicador da ilha e no antigo

// Leva o brilho da tela até `g_brightTarget`, em passos curtos e espaçados: mandar cada
// posição do controle sobrecarrega o driver de vídeo, que pode piscar.
static bool MoveBrightness() {
    Wmi wmi;
    BrightnessMethod method;
    if (!method.Find(wmi))
        return false;
    auto target = [] {
        std::lock_guard l(g_brightLock);
        return g_brightTarget;
    };
    int at = ReadBrightness(wmi), checks = 0;
    for (int to; !g_stopping && (to = target()) >= 0;) {
        if (at < 0)
            at = to;
        else if (int d = to - at; d)
            at += std::clamp(d / 2 + (d > 0 ? 1 : -1), -std::min(10, abs(d)), std::min(10, abs(d)));
        if (!method.Set(wmi, at))
            return false;
        Sleep(40);
        if (at != to) {
            checks = 0;
            continue;
        }
        // O driver às vezes descarta uma gravação feita logo após outra: confere e repete.
        for (int i = 0; i < 4 && target() == to; i++)
            Sleep(40);
        if (target() != to)
            continue;
        if (int now = ReadBrightness(wmi); now >= 0 && now != to && checks++ < 5) {
            Wh_Log(L"Brilho: pedido %d, lido %d", to, now);
            continue;
        }
        std::lock_guard l(g_brightLock);
        if (g_brightTarget == to)
            g_brightTarget = -1;
    }
    return true;
}

HANDLE g_brightThread;

static DWORD WINAPI BrightnessThread(void*) {
    KeepMta();
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        {
            std::unique_lock l(g_brightLock);
            g_brightReady.wait(l, [] { return g_brightTarget >= 0 || !g_working; });
        }
        if (g_stopping || !g_working)
            break;
        if (!MoveBrightness()) {
            std::lock_guard l(g_brightLock);
            g_brightTarget = -1;
        }
    }
    CoUninitialize();
    return 0;
}

// Tem uma thread própria: mandar o brilho não pode esperar a leitura de nada.
static void StartBrightness() {
    g_brightThread = CreateThread(nullptr, 0, BrightnessThread, nullptr, 0, nullptr);
}

static void ReadBright(SysState& s) {
    static auto& wmi = *new Wmi;
    s.bright = ReadBrightness(wmi);
}

// As sessões de som da saída padrão. Ficam de fora as encerradas e as de um processo que não dá
// para identificar.
static void ForAudioSessions(const std::function<void(const AudioApp&, ISimpleAudioVolume*)>& f) {
    com_ptr<IMMDeviceEnumerator> e;
    com_ptr<IMMDevice> d;
    com_ptr<IAudioSessionManager2> manager;
    com_ptr<IAudioSessionEnumerator> list;
    int n = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(e.put()))) ||
        FAILED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put())) ||
        FAILED(d->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, manager.put_void())) ||
        FAILED(manager->GetSessionEnumerator(list.put())) || FAILED(list->GetCount(&n)))
        return;
    for (int i = 0; i < n; i++) {
        com_ptr<IAudioSessionControl> c;
        AudioSessionState state;
        if (FAILED(list->GetSession(i, c.put())) || FAILED(c->GetState(&state)) || state == AudioSessionStateExpired)
            continue;
        auto control = c.try_as<IAudioSessionControl2>();
        auto volume = c.try_as<ISimpleAudioVolume>();
        if (!control || !volume)
            continue;
        AudioApp a;
        if (control->IsSystemSoundsSession() != S_OK) {
            DWORD pid = 0;
            control->GetProcessId(&pid);
            if (pid)
                a.path = ProcessPath(pid, &a.aumid);
            if (a.path.empty())
                continue;
        }
        f(a, volume.get());
    }
}

// Um app com várias sessões (um navegador, por exemplo) aparece uma vez, com o volume da mais
// alta, e mudo só quando todas estão.
static void ReadAudioApps(SysState& s) {
    ForAudioSessions([&](const AudioApp& found, ISimpleAudioVolume* v) {
        AudioApp a = found;
        BOOL mute = FALSE;
        if (FAILED(v->GetMasterVolume(&a.volume)) || FAILED(v->GetMute(&mute)))
            return;
        a.muted = mute;
        for (auto& o : s.apps)
            if (AudioKey(o) == AudioKey(a)) {
                o.volume = std::max(o.volume, a.volume);
                o.muted &= a.muted;
                return;
            }
        s.apps.push_back(a);
    });
}

// Muda o volume (`volume` de 0 a 1) ou o mudo (`mute` 0 ou 1) de todas as sessões de um app.
// O que vier negativo fica como está.
static void ApplyAppSound(const std::wstring& key, float volume, int mute) {
    ForAudioSessions([&](const AudioApp& a, ISimpleAudioVolume* v) {
        if (AudioKey(a) != key)
            return;
        if (volume >= 0)
            v->SetMasterVolume(volume, nullptr);
        if (mute >= 0)
            v->SetMute(mute, nullptr);
    });
}

static void ReadOutputs(SysState& s) {
    ReadAudioApps(s);
    com_ptr<IMMDeviceEnumerator> e;
    com_ptr<IMMDeviceCollection> col;
    com_ptr<IMMDevice> def;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(e.put()))) ||
        FAILED(e->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, col.put())))
        return;
    std::wstring current;
    PWSTR id = nullptr;
    if (SUCCEEDED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, def.put())) && SUCCEEDED(def->GetId(&id))) {
        current = id;
        CoTaskMemFree(id);
    }
    UINT n = 0;
    col->GetCount(&n);
    for (UINT i = 0; i < n && i < 8; i++) {
        com_ptr<IMMDevice> d;
        com_ptr<IPropertyStore> ps;
        PROPVARIANT v;
        PropVariantInit(&v);
        id = nullptr;
        if (FAILED(col->Item(i, d.put())) || FAILED(d->GetId(&id)))
            continue;
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, ps.put())) && SUCCEEDED(ps->GetValue(kPropDeviceName, &v)) && v.vt == VT_LPWSTR)
            s.outs.push_back({id, v.pwszVal, current == id});
        PropVariantClear(&v);
        CoTaskMemFree(id);
    }
}

static std::shared_ptr<IconImage> DecodeImage(IStream* st, int size) {
    com_ptr<IWICImagingFactory> f;
    com_ptr<IWICBitmapDecoder> d;
    com_ptr<IWICBitmapFrameDecode> fr;
    com_ptr<IWICFormatConverter> cv;
    com_ptr<IWICBitmapScaler> sc;
    UINT w = 0, h = 0;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_ALL, IID_PPV_ARGS(f.put()))) ||
        FAILED(f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnDemand, d.put())) || FAILED(d->GetFrame(0, fr.put())) ||
        FAILED(fr->GetSize(&w, &h)) || !w || !h)
        return nullptr;
    double k = (double)size / std::min(w, h);
    auto r = std::make_shared<IconImage>();
    r->w = std::max(1, (int)(w * k));
    r->h = std::max(1, (int)(h * k));
    r->px.resize((size_t)r->w * r->h);
    r->box = {0, 0, r->w, r->h};
    f->CreateBitmapScaler(sc.put());
    f->CreateFormatConverter(cv.put());
    if (FAILED(sc->Initialize(fr.get(), (UINT)r->w, (UINT)r->h, WICBitmapInterpolationModeFant)) ||
        FAILED(cv->Initialize(sc.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) ||
        FAILED(cv->CopyPixels(nullptr, (UINT)r->w * 4, (UINT)r->px.size() * 4, (BYTE*)r->px.data())))
        return nullptr;
    return r;
}

// A sessão que o Windows considera a atual. Os testes trocam para olhar só a deles.
static media::GlobalSystemMediaTransportControlsSession (*g_pickSession)(media::GlobalSystemMediaTransportControlsSessionManager const&) =
    [](media::GlobalSystemMediaTransportControlsSessionManager const& m) { return m.GetCurrentSession(); };
std::atomic<bool> g_artStale;  // o app trocou as informações: a capa guardada pode ser outra

static void ReadMedia(SysState& s) {
    if (!K.mgr)
        K.mgr = Await(media::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    auto ses = g_pickSession(K.mgr);
    if (!ses)
        return;
    s.session = true;
    s.source = ses.SourceAppUserModelId();
    s.playing = ses.GetPlaybackInfo().PlaybackStatus() == media::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    auto p = Await(ses.TryGetMediaPropertiesAsync());
    s.title = p.Title();
    s.artist = p.Artist();
    s.media = !s.title.empty();
    if (g_artStale.exchange(false))
        K.art = nullptr;
    std::wstring key = s.title + L"\n" + s.artist;
    if (key != K.artKey || !K.art) {
        K.art = nullptr;
        K.artKey = key;
        if (auto t = p.Thumbnail()) {
            auto ras = Await(t.OpenReadAsync());
            com_ptr<IStream> st;
            if (SUCCEEDED(CreateStreamOverRandomAccessStream((IUnknown*)winrt::get_abi(ras), IID_PPV_ARGS(st.put()))))
                K.art = DecodeImage(st.get(), 128);
        }
    }
    s.art = K.art;
}

// Roda na fila de comandos, com o próprio gerenciador: a leitura pode estar presa.
static void SendMedia(int what) {
    if (!K.remote)
        K.remote = Await(media::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    auto ses = g_pickSession(K.remote);
    if (!ses)
        return;
    if (what == 0)
        Await(ses.TrySkipPreviousAsync());
    else if (what == 1)
        Await(ses.TryTogglePlayPauseAsync());
    else
        Await(ses.TrySkipNextAsync());
}

static void ReadAirplane(SysState& s) {
    com_ptr<IRadioManager_> m;
    int on = 1, a = 0, b = 0;
    if (SUCCEEDED(CoCreateInstance(kRadioManager, nullptr, CLSCTX_ALL, __uuidof(IRadioManager_), m.put_void())) && SUCCEEDED(m->GetSystemRadioState(&on, &a, &b)))
        s.air = !on;
}

static void ReadQuiet(SysState& s) {
    com_ptr<IQuietHours> q;
    PWSTR p = nullptr;
    if (FAILED(CoCreateInstance(kQuietHours, nullptr, CLSCTX_ALL, __uuidof(IQuietHours), q.put_void())) || FAILED(q->get_UserSelectedProfile(&p)) || !p)
        return;
    s.quietOk = true;
    s.quiet = _wcsicmp(p, L"Microsoft.QuietHoursProfile.Unrestricted") != 0;
    CoTaskMemFree(p);
}

static void SetQuiet(bool on) {
    com_ptr<IQuietHours> q;
    if (SUCCEEDED(CoCreateInstance(kQuietHours, nullptr, CLSCTX_ALL, __uuidof(IQuietHours), q.put_void())))
        q->put_UserSelectedProfile(on ? L"Microsoft.QuietHoursProfile.PriorityOnly" : L"Microsoft.QuietHoursProfile.Unrestricted");
}
