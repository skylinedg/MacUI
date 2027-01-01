////////////////////////////////////////////////////////////////////////////////
// Barra de menus

// B_MORE reúne os menus que não cabem ao lado da ilha.
enum BarId { B_LOGO, B_APP, B_FILE, B_EDIT, B_VIEW, B_GO, B_WINDOW, B_HELP, B_MORE, B_NET, B_BT, B_BATTERY, B_VOLUME, B_SEARCH, B_CONTROL, B_CLOCK, B_BELL, B_COUNT };

static bool ControlOn(const Screen& s);
enum Page { PAGE_MAIN, PAGE_WIFI, PAGE_BLUETOOTH, PAGE_SOUND, PAGE_BATTERY, PAGE_CALENDAR, PAGE_WEATHER, PAGE_WIFIKEY };
constexpr int FROM_WEATHER = -2;  // o painel da previsão não sai de um ícone da barra
static void ToggleStart(bool spotlight);
static void BarCorner(const Screen& s, POINT p);  // os cantos de cima da tela são da barra
static void CornerLeft();
static void CornerClick();
static void ToggleControl(int page, int from);
static int ControlFrom();
static void CloseControl();
static bool StartOpen();
static bool StartOn(const Screen& s);
static void Alert(const std::wstring& title, const std::wstring& text, const std::wstring& ok, std::function<void()> act, bool only = false);

// A barra de uma tela: a janela e onde cada item ficou nela.
struct BarWin {
    GlassWin win;
    Rect hit[B_COUNT]{};
    int hot = -1;
    int menus = B_HELP - B_FILE + 1;  // quantos, a partir de Arquivo, cabem nesta largura
    bool appbar = false;
    Screen at;
};

// `B` é a barra da tela principal e guarda o que os indicadores mostram, igual em todas.
struct Bar : BarWin {
    std::wstring app = L"Windows";
    // Estado dos indicadores.
    int battery = -1;  // -1: sem bateria
    bool charging = false, muted = false, bt = false;
    int volume = -1;
    int net = 0;  // 0: nenhuma, 1: Wi-Fi, 2: cabo
    std::wstring clock;
    int day = 0;
} B;
std::vector<std::unique_ptr<BarWin>> g_otherBars;  // as das outras telas

static std::vector<BarWin*> Bars() {
    std::vector<BarWin*> out;
    if (B.win.hwnd)
        out.push_back(&B);
    for (auto& b : g_otherBars)
        out.push_back(b.get());
    return out;
}

static BarWin* BarOn(const Screen& s) {
    for (BarWin* b : Bars())
        if (SameScreen(b->at, s))
            return b;
    return nullptr;
}

// Data por extenso, com a inicial maiúscula. Segue a região do Windows quando ela está no
// idioma da interface: senão, os nomes dos meses sairiam em outro. Em inglês, há duas ordens:
// o mês antes do dia (Estados Unidos) ou depois. Nos outros idiomas, o formato da tabela
// parte do `dayFirst`.
static std::wstring DateText(const SYSTEMTIME& t, PCWSTR pt, PCWSTR monthFirst, PCWSTR dayFirst) {
    WCHAR region[LOCALE_NAME_MAX_LENGTH]{}, order[4]{}, b[80]{};
    GetUserDefaultLocaleName(region, LOCALE_NAME_MAX_LENGTH);
    PCWSTR locale = _wcsnicmp(region, Tr(L"pt", L"en"), 2) ? Tr(L"pt-BR", L"en-US") : LOCALE_NAME_USER_DEFAULT;
    GetLocaleInfoEx(locale, LOCALE_IDATE, order, 4);
    PCWSTR format = g_portuguese || g_language ? Tr(pt, dayFirst) : order[0] == L'0' ? monthFirst : dayFirst;
    GetDateFormatEx(locale, 0, &t, format, b, 80, nullptr);
    CharUpperBuffW(b, 1);
    return b;
}

// Inicial do dia da semana, a partir de domingo.
static std::wstring WeekdayLetter(int i) { return std::wstring(1, Tr(L"DSTQQSS", L"SMTWTFS")[i]); }

// O primeiro dia da semana escolhido na região do Windows, contado a partir do domingo.
static int FirstWeekday() {
    WCHAR b[4]{};  // o Windows conta a partir da segunda
    if (!GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK, b, 4) || b[0] < L'0' || b[0] > L'6')
        return 0;
    return (b[0] - L'0' + 1) % 7;
}

static std::wstring ClockText() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    WCHAR h[40]{};
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &t, nullptr, h, 40);
    return Replace(DateText(t, L"ddd d 'de' MMM", L"ddd MMM d", L"ddd d MMM"), L".", L"") + L"    " + h;
}

// Os avisos chegam em threads do Windows: elas só deixam um recado para a thread da
// interface, um por assunto de cada vez, por mais que se repitam.
std::atomic<unsigned> g_pending;

static void PostNotice(UINT msg) {
    unsigned bit = 1u << (msg - WM_APP_SOUND);
    if (!(g_pending.fetch_or(bit) & bit) && !PostMessageW(g_ctl, msg, 0, 0))
        g_pending &= ~bit;
}

// Antes de ler, para uma mudança durante a leitura deixar outro recado.
static void NoticeTaken(UINT msg) {
    g_pending &= ~(1u << (msg - WM_APP_SOUND));
}

std::atomic<bool> g_audioChanged, g_outputChanged;

// O Windows avisa, em outra thread, quando a saída de som muda.
struct AudioWatch : winrt::implements<AudioWatch, IMMNotificationClient> {
    HRESULT __stdcall OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) noexcept override {
        if (flow == eRender && role == eMultimedia)
            g_outputChanged = true;
        return Changed();
    }
    HRESULT __stdcall OnDeviceStateChanged(LPCWSTR, DWORD) noexcept override { return Changed(); }
    HRESULT __stdcall OnDeviceAdded(LPCWSTR) noexcept override { return Changed(); }
    HRESULT __stdcall OnDeviceRemoved(LPCWSTR) noexcept override { return Changed(); }
    HRESULT __stdcall OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) noexcept override { return S_OK; }
    static HRESULT Changed() {
        g_audioChanged = true;
        PostNotice(WM_APP_SOUND);
        return S_OK;
    }
};

// E quando o volume ou o mudo mudam, por quem for.
struct VolumeWatch : winrt::implements<VolumeWatch, IAudioEndpointVolumeCallback> {
    HRESULT __stdcall OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) noexcept override {
        PostNotice(WM_APP_SOUND);
        return S_OK;
    }
};

// Volume da saída padrão. Fica guardado até a saída mudar ou parar de responder. As
// referências nunca são destruídas: no fim do processo, o serviço de som já se foi.
struct Sound {
    com_ptr<IMMDeviceEnumerator> devices;
    com_ptr<IAudioEndpointVolume> volume;
    com_ptr<IMMNotificationClient> deviceWatch;
    com_ptr<IAudioEndpointVolumeCallback> volumeWatch;
};
Sound& g_sound = *new Sound;  // nunca destruído: no fim do processo, o serviço de som já se foi

static void ReleaseVolume() {
    if (g_sound.volume)
        g_sound.volume->UnregisterControlChangeNotify(g_sound.volumeWatch.get());
    g_sound.volume = nullptr;
}

static void ReleaseDevices() {
    if (g_sound.devices)
        g_sound.devices->UnregisterEndpointNotificationCallback(g_sound.deviceWatch.get());
    g_sound.devices = nullptr;
}

static com_ptr<IAudioEndpointVolume> Endpoint() {
    auto& e = g_sound.devices;
    auto& v = g_sound.volume;
    if (!g_sound.deviceWatch) {
        g_sound.deviceWatch = winrt::make<AudioWatch>();
        g_sound.volumeWatch = winrt::make<VolumeWatch>();
    }
    float f;
    if (!g_audioChanged.exchange(false) && v && SUCCEEDED(v->GetMasterVolumeLevelScalar(&f)))
        return v;
    ReleaseVolume();
    com_ptr<IMMDevice> d;
    if (!e || FAILED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put()))) {
        ReleaseDevices();
        d = nullptr;
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(e.put()))))
            return v;
        e->RegisterEndpointNotificationCallback(g_sound.deviceWatch.get());
        if (FAILED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put())))
            return v;
    }
    if (SUCCEEDED(d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, v.put_void())))
        v->RegisterControlChangeNotify(g_sound.volumeWatch.get());
    return v;
}

static int NetworkKind() {
    ULONG cb = 32768;
    std::vector<BYTE> buf(cb);
    auto* a = (IP_ADAPTER_ADDRESSES*)buf.data();
    ULONG flags = GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER;
    ULONG r = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, a, &cb);
    if (r == ERROR_BUFFER_OVERFLOW) {
        buf.resize(cb);
        a = (IP_ADAPTER_ADDRESSES*)buf.data();
        r = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, a, &cb);
    }
    int kind = 0;
    for (; r == NO_ERROR && a; a = a->Next) {
        if (a->OperStatus != IfOperStatusUp || !a->FirstGatewayAddress)
            continue;
        if (a->IfType == IF_TYPE_IEEE80211)
            return 1;
        if (a->IfType == IF_TYPE_ETHERNET_CSMACD)
            kind = 2;
    }
    return kind;
}

std::atomic<int> g_netChecks;  // leituras da rede que faltam depois de uma mudança

static void WINAPI NetChanged(void*, MIB_IPINTERFACE_ROW*, MIB_NOTIFICATION_TYPE) {
    g_netChecks = 5;  // o endereço e o gateway podem chegar alguns segundos depois
    PostNotice(WM_APP_NET);
}

static bool BluetoothOn() {
    BLUETOOTH_FIND_RADIO_PARAMS p{sizeof p};
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND f = BluetoothFindFirstRadio(&p, &radio);
    if (!f)
        return false;
    CloseHandle(radio);
    BluetoothFindRadioClose(f);
    return true;
}

static void PaintWidgets();

// O que mudou no sistema. Todo aviso, venha do Windows ou da verificação de garantia,
// passa por Publish, na thread da interface: é o único lugar em que a ilha vai precisar
// entrar.
enum : unsigned {
    NEWS_CLOCK = 1,
    NEWS_DAY = 2,
    NEWS_VOLUME = 4,  // volume ou mudo
    NEWS_OUTPUT = 8,  // a saída de som padrão é outra
    NEWS_POWER = 16,  // carga ou carregador
    NEWS_NETWORK = 32,
    NEWS_BLUETOOTH = 64,  // rádio ligado ou desligado
    NEWS_ALL = ~0u,
};

static void Publish(unsigned news);
static void IslandNews(unsigned news);

static unsigned ReadSound() {
    int volume = -1;
    BOOL muted = FALSE;
    if (auto v = Endpoint()) {
        float f = 0;
        v->GetMasterVolumeLevelScalar(&f);
        v->GetMute(&muted);
        volume = (int)(f * 100 + .5f);
    }
    unsigned news = volume != B.volume || !!muted != B.muted ? NEWS_VOLUME : 0;
    B.volume = volume;
    B.muted = muted;
    if (g_outputChanged.exchange(false))
        news |= NEWS_OUTPUT;
    return news;
}

static unsigned ReadPower() {
    SYSTEM_POWER_STATUS ps{};
    GetSystemPowerStatus(&ps);
    int battery = (ps.BatteryFlag & 128) || ps.BatteryLifePercent > 100 ? -1 : ps.BatteryLifePercent;
    bool charging = ps.ACLineStatus == 1;
    if (battery == B.battery && charging == B.charging)
        return 0;
    B.battery = battery;
    B.charging = charging;
    return NEWS_POWER;
}

static unsigned ReadNetwork() {
    int net = NetworkKind();
    if (net == B.net)
        return 0;
    B.net = net;
    return NEWS_NETWORK;
}

static unsigned ReadBluetoothState() {
    bool bt = BluetoothOn();
    if (bt == B.bt)
        return 0;
    B.bt = bt;
    return NEWS_BLUETOOTH;
}

static unsigned ReadClock() {
    unsigned news = 0;
    std::wstring clock = ClockText();
    if (clock != B.clock) {
        B.clock = clock;
        news = NEWS_CLOCK;
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    if (t.wDay != B.day) {
        B.day = t.wDay;
        news |= NEWS_DAY;
    }
    return news;
}

static void UpdateStatus(unsigned what = NEWS_ALL) {
    unsigned news = 0;
    if (what & NEWS_VOLUME)
        news |= ReadSound();
    if (what & NEWS_POWER)
        news |= ReadPower();
    if (what & NEWS_NETWORK)
        news |= ReadNetwork();
    if (what & NEWS_BLUETOOTH)
        news |= ReadBluetoothState();
    if (what & NEWS_CLOCK)
        news |= ReadClock();
    Publish(news);
}

// À parte porque o controle de som chama a cada movimento do mouse.
static void UpdateVolume() {
    Publish(ReadSound());
}

// Milissegundos até a virada do minuto, com uma folga porque o temporizador pode adiantar.
static UINT ClockDelay(const SYSTEMTIME& t) {
    return 60000 - (t.wSecond * 1000 + t.wMilliseconds) + 30;
}

static void ArmClock() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    SetTimer(g_ctl, TIMER_CLOCK, ClockDelay(t), nullptr);
}

int g_scheduleDay = -1;  // no modo por horário, se era dia na última verificação

static void CheckSchedule() {
    if (S.appearance != L"schedule") {
        g_scheduleDay = -1;
        return;
    }
    bool day = DayTime();
    if (g_scheduleDay >= 0 && day != !!g_scheduleDay)
        ApplyLook();
    g_scheduleDay = day;
}

// Depois do repouso, de a tela ligar ou de o relógio ser acertado, nada do que estava
// marcado vale mais.
static void Wake() {
    NoticeWake();          // antes das releituras: o que elas acharem não é notícia
    IslandMediaRefresh();  // as sessões podem ser outras
    UpdateStatus();
    ArmClock();
    CheckSchedule();
    g_netChecks = 5;  // a rede leva alguns segundos para voltar
    SetTimer(g_ctl, TIMER_NET, 2000, nullptr);
}

static void PowerChanged() {
    UpdateStatus(NEWS_POWER);
    SetTimer(g_ctl, TIMER_RECHECK, 2000, nullptr);  // a carga informada pode demorar um pouco
}

// Os títulos dos menus do app, na ordem de B_FILE a B_HELP.
static PCWSTR MenuName(int id) {
    const PCWSTR names[] = {Tr(L"Arquivo", L"File"), Tr(L"Editar", L"Edit"), Tr(L"Visualizar", L"View"), Tr(L"Ir", L"Go"), Tr(L"Janela", L"Window"), Tr(L"Ajuda", L"Help")};
    return names[id - B_FILE];
}

// `text` cortado, com reticências, para não passar de `max`.
static std::wstring CutText(std::wstring text, float size, int weight, float max) {
    if (TextWidth(text, size, weight) <= max)
        return text;
    if (!text.empty() && text.back() == L'…')
        text.pop_back();
    while (text.size() > 1 && TextWidth(text + L"…", size, weight) > max) {
        text.pop_back();
        while (!text.empty() && (text.back() == L' ' || IS_HIGH_SURROGATE(text.back())))
            text.pop_back();
    }
    return text + L"…";
}

static void PaintBar(BarWin& v) {
    if (!v.win.hwnd)
        return;
    const float scale = v.at.scale;
    int pw = v.at.mon.right - v.at.mon.left, ph = (int)(S.barHeight * scale);
    // Um menu ou painel aberto realça só a barra da tela onde está.
    const int open = SameScreen(P.at, v.at) ? P.id : -1, panel = ControlOn(v.at) ? ControlFrom() : -1;
    v.win.Paint(pw, ph, [&](Canvas& c) {
        const float W = pw / scale, H = (float)S.barHeight, fs = 14.5f;
        auto slot = [&](int id, float x0, float x1) {
            v.hit[id] = {x0, 0, x1, H};
            if (open == id || panel == id || (v.hot == id && P.id < 0))
                c.Plate({x0, 3.5f, x1, H - 3.5f}, 6, T.hover, true);
            return Rect{x0, 0, x1, H - 1};
        };
        // Logo
        Rect r = slot(B_LOGO, 13, 43);
        if (open != B_LOGO && v.hot != B_LOGO && !g_hc.on)
            c.Fill({13, 3.5f, 43, H - 3.5f}, 6, C(0x1C3A5E, T.dark ? .3f : .08f));
        DrawPanes(c, {20, H / 2 - 8, 36, H / 2 + 8}, 1.4f, 2, .5f, [&](ID2D1Geometry* g, Rect, int) { c.dc->FillGeometry(g, c.Brush(T.text).get()); });

        // Com a ilha, o meio da barra fica para ela: os menus terminam antes e os ícones
        // começam depois. O lugar é o dela compacta, sempre, para a barra não mudar de
        // desenho quando a música começa. A ilha só existe na tela principal.
        const bool isle = IslandOn() && &v == &B;
        const float leftEnd = isle ? W / 2 - kIslandCompact / 2 - 8 : 1e6f, rightStart = isle ? W / 2 + kIslandCompact / 2 + 8 : 0;
        float x = 47;
        auto word = [&](int id, const std::wstring& s, int weight) {
            float w = TextWidth(s, fs, weight) + 20;
            c.Center(s, slot(id, x, x + w), fs, T.text, weight);
            x += w;
        };
        // Primeiro o nome do app é encurtado, até 96; se ainda não couber, os últimos menus
        // vão para "»".
        constexpr int kMenus = B_HELP - B_FILE + 1;
        float widths[kMenus], menus = 0;
        for (int i = 0; i < kMenus; i++)
            menus += widths[i] = TextWidth(MenuName(B_FILE + i), fs) + 20;
        float name = TextWidth(B.app, fs, 700) + 20, least = std::min(name, 96.f), more = 30;
        int shown = kMenus;
        if (47 + name + menus > leftEnd) {
            float room = leftEnd - 47 - menus;
            if (room < least) {
                while (shown && 47 + least + menus + more > leftEnd)
                    menus -= widths[--shown];
                room = leftEnd - 47 - menus - (shown < kMenus ? more : 0);
            }
            name = std::clamp(room, least, name);
        }
        v.menus = shown;
        word(B_APP, CutText(B.app, fs, 700, name - 20), 700);
        for (int i = 0; i < kMenus; i++) {
            v.hit[B_FILE + i] = {};
            if (i < shown)
                word(B_FILE + i, MenuName(B_FILE + i), 400);
        }
        v.hit[B_MORE] = {};
        if (shown < kMenus) {
            Rect m = slot(B_MORE, x, x + more);
            if (open >= B_FILE + shown && open <= B_HELP)  // um dos menus recolhidos está aberto
                c.Plate({x, 3.5f, x + more, H - 3.5f}, 6, T.hover, true);
            c.Center(L"»", m, 17, T.text);
            x += more;
        }

        // Lado direito, da direita para a esquerda
        x = W - 12;
        auto place = [&](int id, float w) {
            x -= w;
            return slot(id, x, x + w);
        };
        // Sem lugar ao lado da ilha, o relógio perde a data e depois saem os ícones cujas
        // funções continuam na Central de Controle (a busca, na tecla Windows).
        std::wstring clock = B.clock;
        float cw = TextWidth(clock, fs) + 16;
        std::wstring pct = std::to_wstring(B.battery) + L"%";
        float pwid = S.batteryPct ? TextWidth(pct, 12.5f) + 6 : 0;
        float need = 12 + 30 + cw + 34 + 34 + 36 + (B.battery >= 0 ? 40 + pwid : 0) + 30 + 34;
        bool hasBt = true, hasNet = true, hasSearch = true, hasVolume = true;
        if (W - need < rightStart) {
            size_t time = clock.rfind(L"    ");
            if (time != clock.npos) {
                clock.erase(0, time + 4);
                need -= cw;
                cw = TextWidth(clock, fs) + 16;
                need += cw;
            }
            for (auto [icon, width] : {std::pair{&hasBt, 30}, std::pair{&hasNet, 34}, std::pair{&hasSearch, 34}, std::pair{&hasVolume, 36}})
                if (W - need < rightStart) {
                    *icon = false;
                    need -= width;
                }
        }
        v.hit[B_SEARCH] = v.hit[B_VOLUME] = v.hit[B_BT] = v.hit[B_NET] = {};
        c.Icon(L"\uEA8F", place(B_BELL, 30), 16, T.text);
        c.Center(clock, place(B_CLOCK, cw), fs, T.text);

        r = place(B_CONTROL, 34);
        float cx = (r.left + r.right) / 2, cy = H / 2;
        c.Fill({cx - 7.5f, cy - 7, cx + 7.5f, cy - .8f}, 3.1f, T.text);
        c.Dot(cx + 4.3f, cy - 3.9f, 1.9f, Ground(T.dark ? C(0x20242C) : C(0xF2F6FB)));
        c.Stroke({cx - 6.9f, cy + 1.6f, cx + 6.9f, cy + 6.6f}, 2.5f, T.text, 1.3f);
        c.Dot(cx - 4.2f, cy + 4.1f, 1.7f, T.text);
        if (hasSearch)
            c.Icon(L"\uE721", place(B_SEARCH, 34), 15, T.text);
        PCWSTR vol = B.volume < 0 || B.muted ? L"\uE74F" : B.volume == 0 ? L"\uE992" : B.volume < 34 ? L"\uE993" : B.volume < 67 ? L"\uE994" : L"\uE995";
        if (hasVolume)
            c.Icon(vol, place(B_VOLUME, 36), 17, T.text);
        v.hit[B_BATTERY] = {};
        if (B.battery >= 0) {
            r = place(B_BATTERY, 40 + pwid);
            if (S.batteryPct)
                c.Text(pct, {r.left + 7, r.top, r.right, r.bottom}, 12.5f, T.text);
            float bx = r.right - 33, by = H / 2 - 6;
            c.Stroke({bx + .5f, by + .5f, bx + 22.5f, by + 11.5f}, 3.4f, T.dim, 1);
            c.Fill({bx + 24, by + 4, bx + 25.6f, by + 8}, .8f, T.dim);
            auto col = Ink(B.battery <= 20 && !B.charging ? C(0xFF3B30) : T.text);
            c.Fill({bx + 2, by + 2, bx + 2 + std::max(2.f, 19.f * B.battery / 100), by + 10}, 2, col);
            if (B.charging)
                c.Icon(L"\uE945", {bx, by, bx + 23, by + 12}, 10, B.battery > 45 ? Ground(T.dark ? C(0x20242C) : C(0xFFFFFF)) : T.text);
        }
        if (hasBt)
            c.Icon(L"\uE702", place(B_BT, 30), 15, B.bt ? T.text : T.gray);
        if (hasNet)
            c.Icon(B.net == 1 ? L"\uE701" : B.net == 2 ? L"\uE839" : L"\uF384", place(B_NET, 34), 16.5f, B.net ? T.text : T.gray);
    }, scale);
}

static void PaintBar() {
    for (BarWin* b : Bars())
        PaintBar(*b);
}

// `wnd` vem à parte: ao destruir a janela, `v.win` já não a tem.
static void SetAppBarSpace(BarWin& v, HWND wnd, bool on) {
    APPBARDATA d{sizeof d};
    d.hWnd = wnd;
    d.uCallbackMessage = WM_APP_APPBAR;
    if (!on) {
        if (v.appbar)
            SHAppBarMessage(ABM_REMOVE, &d);
        v.appbar = false;
        return;
    }
    if (!v.appbar)
        v.appbar = SHAppBarMessage(ABM_NEW, &d);
    const int h = (int)(S.barHeight * v.at.scale);
    d.uEdge = ABE_TOP;
    d.rc = {v.at.mon.left, v.at.mon.top, v.at.mon.right, v.at.mon.top + h};
    SHAppBarMessage(ABM_QUERYPOS, &d);
    d.rc.bottom = d.rc.top + h;
    SHAppBarMessage(ABM_SETPOS, &d);
}

// O espaço reservado sai antes da janela, enquanto o Windows ainda sabe de quem ele é.
static void DestroyBar(BarWin& v) {
    SetAppBarSpace(v, v.win.hwnd, false);
    v.win.Destroy();
}

static bool TargetReady() {
    return g_fg && IsWindow(g_fg) && !IsIconic(g_fg) && !IsDesktop(g_fg);
}

static MenuItem Key(PCWSTR text, PCWSTR accel, std::initializer_list<WORD> keys) {
    std::vector<WORD> k(keys);
    return {text, accel, [k] {
                if (TargetReady() && GetForegroundWindow() != g_fg)
                    SetForegroundWindow(g_fg);
                if (k.size() == 1)
                    SendChord({k[0]});
                else if (k.size() == 2)
                    SendChord({k[0], k[1]});
                else
                    SendChord({k[0], k[1], k[2]});
            },
            TargetReady()};
}

static std::vector<HWND> AppWindows(const std::wstring& key);

static void CloseAll(const std::wstring& key) {
    for (HWND h : AppWindows(key))
        PostMessageW(h, WM_CLOSE, 0, 0);
}

////////////////////////////////////////////////////////////////////////////////
// Aviso de versão nova
//
// Uma vez por dia, pergunta ao GitHub qual é a versão publicada. Da resposta só se aproveita
// o número, depois de conferido: o endereço da página é montado aqui, e nada é baixado nem
// executado.

constexpr PCWSTR kLatestUrl = L"https://api.github.com/repos/skylinedg/MacUI/releases/latest";
constexpr PCWSTR kReleaseUrl = L"https://github.com/skylinedg/MacUI/releases/tag/v";

std::atomic<bool> g_checking;
std::atomic<ULONGLONG> g_retryAt;  // sem resposta: outra tentativa daqui a uma hora

// "2.5", "v2.10" ou "2.4.1": de dois a quatro números. Qualquer outra coisa é recusada.
static bool ParseVersion(const std::wstring& text, std::array<int, 4>& v) {
    v = {};
    size_t i = !text.empty() && text[0] == L'v';
    for (int n = 0;; i++, n++) {
        size_t start = i;
        for (; i < text.size() && i - start < 5 && text[i] >= L'0' && text[i] <= L'9'; i++)
            v[n] = v[n] * 10 + (text[i] - L'0');
        if (i == start)
            return false;
        if (i == text.size())
            return n >= 1;
        if (text[i] != L'.' || n == 3)
            return false;
    }
}

// A versão publicada, se for mais nova que esta. Compara número a número: 2.10 vem depois de 2.9.
static std::wstring NewVersion() {
    if (!S.updateCheck)
        return L"";
    WCHAR v[32]{};
    Wh_GetStringValue(L"updateLatest", v, 32);
    std::array<int, 4> latest, mine;
    return ParseVersion(v, latest) && ParseVersion(WH_MOD_VERSION, mine) && latest > mine ? v : L"";
}

static MenuItem Go(PCWSTR text, PCWSTR target) {
    return {text, L"", [t = std::wstring(target)] { Open(t); }};
}

static void OpenBarMenu(int id);

static Menu BuildMenu(int id) {
    const MenuItem sep{};
    bool has = TargetReady();
    AppPtr app = has ? ResolveWindow(g_fg) : nullptr;
    std::wstring key = app ? app->key : L"";
    switch (id) {
        case B_LOGO: {
            Menu m{{Tr(L"Sobre o Windows", L"About Windows"), L"", OpenAbout},
                    sep,
                    Go(Tr(L"Ajustes do Sistema…", L"System Settings…"), L"ms-settings:"),
                    Go(L"Microsoft Store…", L"ms-windows-store:"),
                    sep,
                    Go(Tr(L"Itens Recentes", L"Recent Items"), L"shell:Recent"),
                    {Tr(L"Mostrar Barra de Tarefas", L"Show Taskbar"), L"", [] {
                         std::lock_guard lock(g_taskbarLock);
                         g_showTaskbar = !g_showTaskbar;
                         SetTaskbarState(g_showTaskbar ? ABS_ALWAYSONTOP : ABS_AUTOHIDE);
                         ShowTaskbars(g_showTaskbar);
                         PostMessageW(g_ctl, WM_APP_REFRESH, 0, 0);
                     }, S.hideTaskbar, g_showTaskbar},
                    {Tr(L"Forçar Encerrar…", L"Force Quit…"), L"Ctrl+Shift+Esc", [] { SendChord({VK_CONTROL, VK_SHIFT, VK_ESCAPE}); }},
                    sep,
                    {Tr(L"Repouso", L"Sleep"), L"", Suspend},
                    {Tr(L"Reiniciar…", L"Restart…"), L"", [] { ConfirmPower(true); }},
                    {Tr(L"Desligar…", L"Shut Down…"), L"", [] { ConfirmPower(false); }},
                    sep,
                    {Tr(L"Tela Bloqueada", L"Lock Screen"), L"Win+L", [] { LockWorkStation(); }},
                    {Tr(L"Encerrar Sessão…", L"Sign Out…"), L"", ConfirmSignOut}};
            if (std::wstring v = NewVersion(); !v.empty())
                m.insert(m.begin(), {{std::wstring(Tr(L"Versão ", L"Version ")) + v + Tr(L" disponível…", L" available…"), L"", [v] { Open(kReleaseUrl + v); }}, sep});
            return m;
        }
        case B_APP:
            if (!has)
                return {{Tr(L"Sobre o Windows", L"About Windows"), L"", OpenAbout}, sep, Go(Tr(L"Ajustes…", L"Settings…"), L"ms-settings:")};
            return {{Tr(L"Ocultar ", L"Hide ") + B.app, L"", [key] { for (HWND h : AppWindows(key)) ShowWindowAsync(h, SW_MINIMIZE); }},
                    {Tr(L"Ocultar Outros", L"Hide Others"), L"Win+Home", [] { SendChord({VK_LWIN, VK_HOME}); }},
                    {Tr(L"Mostrar Área de Trabalho", L"Show Desktop"), L"Win+D", [] { SendChord({VK_LWIN, 'D'}); }},
                    sep,
                    {Tr(L"Encerrar ", L"Quit ") + B.app, L"Alt+F4", [key] { CloseAll(key); }}};
        case B_FILE:
            if (!has)
                return {Go(Tr(L"Nova Janela do Explorador", L"New File Explorer Window"), L"shell:MyComputerFolder"), Go(Tr(L"Abrir Área de Trabalho", L"Open Desktop"), L"shell:Desktop")};
            return {Key(Tr(L"Novo", L"New"), L"Ctrl+N", {VK_CONTROL, 'N'}), Key(Tr(L"Nova Aba", L"New Tab"), L"Ctrl+T", {VK_CONTROL, 'T'}),
                    Key(Tr(L"Abrir…", L"Open…"), L"Ctrl+O", {VK_CONTROL, 'O'}), sep,
                    Key(Tr(L"Salvar", L"Save"), L"Ctrl+S", {VK_CONTROL, 'S'}), Key(Tr(L"Salvar Como…", L"Save As…"), L"Ctrl+Shift+S", {VK_CONTROL, VK_SHIFT, 'S'}),
                    Key(Tr(L"Imprimir…", L"Print…"), L"Ctrl+P", {VK_CONTROL, 'P'}), sep,
                    Key(Tr(L"Fechar Aba", L"Close Tab"), L"Ctrl+W", {VK_CONTROL, 'W'}),
                    {Tr(L"Fechar Janela", L"Close Window"), L"Alt+F4", [h = g_fg] { PostMessageW(h, WM_CLOSE, 0, 0); }}};
        case B_EDIT:
            return {Key(Tr(L"Desfazer", L"Undo"), L"Ctrl+Z", {VK_CONTROL, 'Z'}), Key(Tr(L"Refazer", L"Redo"), L"Ctrl+Y", {VK_CONTROL, 'Y'}), sep,
                    Key(Tr(L"Recortar", L"Cut"), L"Ctrl+X", {VK_CONTROL, 'X'}), Key(Tr(L"Copiar", L"Copy"), L"Ctrl+C", {VK_CONTROL, 'C'}),
                    Key(Tr(L"Colar", L"Paste"), L"Ctrl+V", {VK_CONTROL, 'V'}), Key(Tr(L"Selecionar Tudo", L"Select All"), L"Ctrl+A", {VK_CONTROL, 'A'}), sep,
                    Key(Tr(L"Buscar…", L"Find…"), L"Ctrl+F", {VK_CONTROL, 'F'}),
                    {Tr(L"Emojis e Símbolos", L"Emoji & Symbols"), L"Win+.", [] { SendChord({VK_LWIN, VK_OEM_PERIOD}); }}};
        case B_VIEW:
            return {Key(Tr(L"Recarregar", L"Reload"), L"F5", {VK_F5}), sep, Key(Tr(L"Aumentar Zoom", L"Zoom In"), L"Ctrl++", {VK_CONTROL, VK_OEM_PLUS}),
                    Key(Tr(L"Reduzir Zoom", L"Zoom Out"), L"Ctrl+-", {VK_CONTROL, VK_OEM_MINUS}), Key(Tr(L"Tamanho Real", L"Actual Size"), L"Ctrl+0", {VK_CONTROL, '0'}), sep,
                    Key(Tr(L"Tela Cheia", L"Full Screen"), L"F11", {VK_F11})};
        case B_GO:
            return {Go(Tr(L"Início", L"Home"), L"shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}"), Go(Tr(L"Área de Trabalho", L"Desktop"), L"shell:Desktop"),
                    Go(Tr(L"Documentos", L"Documents"), L"shell:Personal"), Go(Tr(L"Downloads", L"Downloads"), L"shell:Downloads"), Go(Tr(L"Imagens", L"Pictures"), L"shell:My Pictures"),
                    Go(Tr(L"Músicas", L"Music"), L"shell:My Music"), Go(Tr(L"Vídeos", L"Videos"), L"shell:My Video"), sep,
                    Go(Tr(L"Este Computador", L"This PC"), L"shell:MyComputerFolder"), Go(Tr(L"Rede", L"Network"), L"shell:NetworkPlacesFolder"),
                    Go(Tr(L"Aplicativos", L"Applications"), L"shell:AppsFolder"), Go(Tr(L"Lixeira", L"Recycle Bin"), L"shell:RecycleBinFolder")};
        case B_WINDOW: {
            Menu m{{Tr(L"Minimizar", L"Minimize"), L"", [h = g_fg] { ShowWindowAsync(h, SW_MINIMIZE); }, has},
                   {L"Zoom", L"", [h = g_fg] { ShowWindowAsync(h, IsZoomed(h) ? SW_RESTORE : SW_MAXIMIZE); }, has},
                   sep,
                   Key(Tr(L"Mover para a Esquerda", L"Move to Left Side"), L"Win+←", {VK_LWIN, VK_LEFT}), Key(Tr(L"Mover para a Direita", L"Move to Right Side"), L"Win+→", {VK_LWIN, VK_RIGHT}),
                   {Tr(L"Visão de Tarefas", L"Task View"), L"Win+Tab", [] { SendChord({VK_LWIN, VK_TAB}); }}, sep};
            if (app)
                for (HWND h : AppWindows(key))
                    m.push_back({TitleOf(h), L"", [h] { ActivateWindow(h); }, true, h == g_fg});
            return m;
        }
        case B_HELP:
            return {{Tr(L"Buscar", L"Search"), L"Win+S", [] { ToggleStart(true); }}, sep, Key(Tr(L"Ajuda do App", L"App Help"), L"F1", {VK_F1}), Go(Tr(L"Obter Ajuda do Windows", L"Get Windows Help"), L"ms-contact-support:")};
        case B_MORE: {
            Menu m;
            const BarWin* b = BarOn(g_at);
            for (int i = b ? B_FILE + b->menus : B_HELP + 1; i <= B_HELP; i++)
                m.push_back({MenuName(i), L"", [i] { OpenBarMenu(i); }});
            return m;
        }
    }
    return {};
}

// Na barra da tela onde a pessoa está agindo.
static void OpenBarMenu(int id) {
    const BarWin* b = BarOn(g_at);
    if (!b)
        return;
    // Um menu recolhido abre no lugar do "»".
    const Rect& at = b->hit[id].right > b->hit[id].left ? b->hit[id] : b->hit[B_MORE];
    const Screen s = b->at;
    OpenPopup(BuildMenu(id), s.mon.left + (int)(at.left * s.scale), s.mon.top + (int)((S.barHeight + 3) * s.scale), id, false);
}

static int BarHit(const BarWin& v, LPARAM l) {
    float x = GET_X_LPARAM(l) / v.at.scale;
    for (int i = 0; i < B_COUNT; i++)
        if (x >= v.hit[i].left && x < v.hit[i].right)
            return i;
    return -1;
}

static LRESULT BarProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    auto* v = (BarWin*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!v)
        return DefWindowProcW(h, m, w, l);
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            BarCorner(v->at, {GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            int i = BarHit(*v, l);
            if (i != v->hot) {
                v->hot = i;
                // Com um menu aberto, deslizar entre os títulos troca de menu.
                if (P.id >= B_LOGO && P.id <= B_MORE && i >= B_LOGO && i <= B_MORE && (i != P.id || !SameScreen(P.at, v->at))) {
                    g_at = v->at;
                    OpenBarMenu(i);
                } else {
                    PaintBar(*v);
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            CornerLeft();
            v->hot = -1;
            PaintBar(*v);
            return 0;
        case WM_LBUTTONDOWN: {
            CornerClick();
            int i = BarHit(*v, l);
            const bool elsewhere = !SameScreen(P.at, v->at);  // o menu aberto é o de outra tela
            if (i >= B_LOGO && i <= B_MORE && (P.id != i || elsewhere) && (elsewhere || !JustClosed(i)))
                RunLater([i, s = v->at] {
                    g_at = s;
                    OpenBarMenu(i);
                });
            return 0;
        }
        case WM_LBUTTONUP:
            g_at = v->at;
            switch (BarHit(*v, l)) {
                case B_SEARCH:
                    ToggleStart(true);
                    break;
                case B_NET:
                    ToggleControl(PAGE_WIFI, B_NET);
                    break;
                case B_BT:
                    ToggleControl(PAGE_BLUETOOTH, B_BT);
                    break;
                case B_BATTERY:
                    ToggleControl(PAGE_BATTERY, B_BATTERY);
                    break;
                case B_VOLUME:
                    ToggleControl(PAGE_SOUND, B_VOLUME);
                    break;
                case B_CONTROL:
                    ToggleControl(PAGE_MAIN, B_CONTROL);
                    break;
                case B_CLOCK:
                    ToggleControl(PAGE_CALENDAR, B_CLOCK);
                    break;
                case B_BELL:
                    SendChord({VK_LWIN, 'N'});
                    break;
            }
            return 0;
        case WM_MOUSEWHEEL: {
            if (v->hot == B_VOLUME)
                if (auto out = Endpoint()) {
                    float f = 0;
                    out->GetMasterVolumeLevelScalar(&f);
                    out->SetMasterVolumeLevelScalar(std::clamp(f + GET_WHEEL_DELTA_WPARAM(w) / 120.f * .02f, 0.f, 1.f), nullptr);
                    UpdateVolume();
                }
            return 0;
        }
        case WM_APP_APPBAR:
            if (w == ABN_POSCHANGED)
                SetAppBarSpace(*v, h, true);
            return 0;
        case WM_DPICHANGED:
            DpiChanged(v->at, w);
            return 0;
        case WM_DESTROY:
            SetAppBarSpace(*v, h, false);
            break;
    }
    return DefWindowProcW(h, m, w, l);
}

static void CreateBar(BarWin& v, const Screen& s) {
    v.at = s;
    RECT r{s.mon.left, s.mon.top, s.mon.right, s.mon.top + (int)(S.barHeight * s.scale)};
    HWND wnd = MakeWindow(L"MacUI.Bar", SafeProc<BarProc>, kOverlayEx, WS_POPUP, r);
    v.win.Attach(wnd);
    SetWindowLongPtrW(wnd, GWLP_USERDATA, (LONG_PTR)&v);
    v.win.SetTint(T.bar);
    v.win.SetGlass(0, 0, (float)(r.right - r.left), (float)(r.bottom - r.top), 0);
    SetAppBarSpace(v, wnd, true);
    PaintBar(v);
    ShowWindow(wnd, Covered(s) ? SW_HIDE : SW_SHOWNOACTIVATE);
}
