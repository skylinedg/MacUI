////////////////////////////////////////////////////////////////////////////////
// Central de Controle e os painéis dos indicadores da barra

struct Control {
    Panel p;
    int page = PAGE_MAIN, from = -1;
    bool sub = false;  // página aberta a partir da principal
    HHOOK mouse{};
    int closedFrom = -1;
    ULONGLONG closedAt = 0;
    std::wstring closedOn;  // em que tela estava
    int month = 0;  // deslocamento em relação ao mês atual
    float scroll = 0, limit = 0;  // a lista de apps da página de som, quando não cabe
} Q;

Panel g_osd, g_alert;

// O ponto único por onde passam as mudanças do sistema: redesenha o que as mostra.
static void Publish(unsigned news) {
    if (!news)
        return;
    PaintBar();
    IslandNews(news);
    if (news & NEWS_DAY)
        PaintWidgets();
    if (!Q.p.Open())
        return;
    unsigned shown = Q.page == PAGE_CALENDAR || Q.page == PAGE_WEATHER ? NEWS_DAY
                     : Q.page == PAGE_BATTERY ? NEWS_POWER
                     : Q.page == PAGE_MAIN || Q.page == PAGE_SOUND ? NEWS_VOLUME
                                                                   : 0;
    if (news & shown && !Q.p.dragging)  // durante um arraste, o painel já se redesenha
        Q.p.Paint();
    if (news & NEWS_OUTPUT && Q.page == PAGE_SOUND)
        RefreshSystem(false);
    if (news & NEWS_BLUETOOTH)
        RequestParts(PageParts(Q.page) & (1 << PART_BT | 1 << PART_DEVICES));
}

static void RequestParts(unsigned parts) {
    for (int p = 0; p < PART_COUNT; p++)
        if (parts >> p & 1)
            Request(p);
}

static void RefreshSystem(bool scan) {
    if (scan)
        g_scan = true;
    RequestParts(PageParts(Q.page));
}

static void OnCommandDone(unsigned parts) {
    Edited(parts);
    if (!Q.p.Open())
        return;
    if (parts & 1 << PART_MEDIA)  // o app demora um instante para informar o estado novo
        Job(LANE_MEDIA, [] { Sleep(250); });
    RequestParts(parts & PageParts(Q.page));
}

static int ControlFrom() { return Q.p.Open() ? Q.from : -1; }
static bool ControlOn(const Screen& s) { return Q.p.Open() && SameScreen(Q.p.at, s); }

// A rede cuja senha está sendo pedida. Nunca destruído, como os outros estados com texto: a
// senha é apagada quando se sai da página.
struct KeyAsk {
    Network net;
    Secret key;
    enum { TYPING, JOINING, REFUSED, BLOCKED } state = TYPING;
    unsigned id = 0;   // cada pedido tem o seu: uma resposta atrasada não cai no seguinte
    bool sub = false;  // o painel de Wi-Fi tinha a volta para a Central
    bool blink = true;
};
KeyAsk& g_key = *new KeyAsk;

// Sair da página da senha: ela é apagada e o painel deixa de tomar o teclado.
static void LeaveKey() {
    g_key.key.Clear();
    g_key.id++;
    Q.p.key = nullptr;
    Q.p.lost = nullptr;
    if (Q.p.Open()) {
        KillTimer(Q.p.win.hwnd, 1);
        Q.p.TakeKeys(false);
    }
}

static void CloseControl() {
    if (!Q.p.Open())
        return;
    if (Q.page == PAGE_WIFIKEY)
        LeaveKey();
    if (Q.mouse)
        UnhookWindowsHookEx(Q.mouse);
    Q.mouse = nullptr;
    Q.closedFrom = Q.from;
    Q.closedAt = GetTickCount64();
    Q.closedOn = Q.p.at.name;
    KillTimer(g_ctl, TIMER_SYS);
    Q.p.Close();
    Q.from = -1;
    PaintBar();
    UpdateWidgetVisibility();
}

static LRESULT CALLBACK ControlMouseHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && (w == WM_LBUTTONDOWN || w == WM_RBUTTONDOWN || w == WM_MBUTTONDOWN) && Q.p.Open()) {
        POINT pt = ((MSLLHOOKSTRUCT*)l)->pt;
        RECT b = Q.p.Bounds();
        bool icon = false;  // o ícone que abriu o painel cuida do próprio clique
        if (const BarWin* bar = BarOn(Q.p.at); bar && WindowFromPoint(pt) == bar->win.hwnd)
            for (int i : {B_NET, B_BT, B_BATTERY, B_VOLUME, B_CONTROL, B_CLOCK})
                icon |= Inside(bar->hit[i], (pt.x - bar->at.mon.left) / bar->at.scale, 1);
        icon |= Q.from == FROM_WEATHER && W1.hwnd && WindowFromPoint(pt) == W1.hwnd;  // o widget também
        if (!PtInRect(&b, pt) && !icon && !(P.win.hwnd && PtInRect(&P.rc, pt)))
            RunLater(CloseControl);
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static int DaysIn(int y, int m) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return d[m - 1] + (m == 2 && ((y % 4 == 0 && y % 100) || y % 400 == 0));
}

static SIZE_T Rows(size_t n, size_t max) { return std::min(n, max); }

static D2D1_SIZE_F WeatherSize();
static void AppTile(Canvas& c, const AppPtr& a, Rect r);

// A lista de apps da página de som: daí em diante, ela rola.
constexpr float kAppRow = 44;
constexpr size_t kAppRows = 5;

static D2D1_SIZE_F PageSize() {
    switch (Q.page) {
        case PAGE_WIFI: {
            size_t n = Y.wifiOn ? std::max<size_t>(1, Rows(Y.nets.size(), 9)) : 1;
            return {296, 56 + 26 + n * 36.f + 52};
        }
        case PAGE_BLUETOOTH: {
            size_t n = Y.btOn ? std::max<size_t>(1, Y.devices.size()) : 1;
            return {296, 56 + 26 + n * 36.f + 52};
        }
        case PAGE_SOUND: {
            size_t apps = Rows(Y.apps.size(), kAppRows);
            return {296, 56 + 38 + 26 + std::max<size_t>(1, Y.outs.size()) * 36.f + (apps ? 26 + apps * kAppRow : 0) + 52};
        }
        case PAGE_BATTERY:
            return {296, 56 + 92 + 52};
        case PAGE_WIFIKEY:
            return {296, 262};
        case PAGE_CALENDAR:
            return {296, 372};
        case PAGE_WEATHER:
            return WeatherSize();
    }
    return {332, Y.bright >= 0 ? 464.f : 392.f};
}

static void PlaceControl() {
    auto s = PageSize();
    const Screen at = Q.p.Open() ? Q.p.at : g_at;
    const BarWin* bar = BarOn(at);
    const float monW = (at.mon.right - at.mon.left) / at.scale;
    float x = Q.from >= 0 && bar ? (bar->hit[Q.from].left + bar->hit[Q.from].right) / 2 : monW;
    x = std::min(x - s.width / 2, monW - s.width - 10);
    int px = at.mon.left + (int)(x * at.scale), py = at.mon.top + (int)(((bar ? S.barHeight : 0) + 8) * at.scale);
    if (Q.from == FROM_WEATHER) {  // ao lado do widget, alinhado ao topo dele
        px = at.mon.right - (int)((kWidget + 18) * at.scale) - (int)((s.width + 10) * at.scale);
        py = at.mon.top + (int)((S.barHeight + 20) * at.scale);
    }
    if (Q.p.Open() && (Q.p.w != s.width || Q.p.h != s.height || Q.p.x != px))
        Q.p.Place(s.width, s.height, px, py);
    else if (!Q.p.Open())
        Q.p.Show(s.width, s.height, px, py, false);
    UpdateWidgetVisibility();
}

// Enquanto o painel está aberto, relê o que a página mostra. A de bateria só se redesenha.
static void ArmPanelTimer() {
    if (PageParts(Q.page) || Q.page == PAGE_BATTERY)
        SetTimer(g_ctl, TIMER_SYS, 2500, nullptr);
    else
        KillTimer(g_ctl, TIMER_SYS);
}

static void GoPage(int page) {
    if (Q.page == PAGE_WIFIKEY && page != PAGE_WIFIKEY)
        LeaveKey();
    Q.sub = page != PAGE_MAIN;
    Q.page = page;
    Q.scroll = Q.limit = 0;
    PlaceControl();
    Q.p.Paint();
    ArmPanelTimer();
    RefreshSystem(page == PAGE_WIFI);
}

// Leva para `to` só os campos de um assunto.
static void CopyPart(int part, SysState& from, SysState& to) {
    switch (part) {
        case PART_WIFI:
            to.wifi = from.wifi;
            to.wifiOn = from.wifiOn;
            to.ssid = std::move(from.ssid);
            break;
        case PART_NETWORKS:
            to.nets = std::move(from.nets);
            to.wifiDenied = from.wifiDenied;
            break;
        case PART_BT:
            to.bt = from.bt;
            to.btOn = from.btOn;
            break;
        case PART_DEVICES:
            to.devices = std::move(from.devices);
            break;
        case PART_AIR:
            to.air = from.air;
            break;
        case PART_QUIET:
            to.quietOk = from.quietOk;
            to.quiet = from.quiet;
            break;
        case PART_BRIGHT:
            to.bright = from.bright;
            break;
        case PART_SOUND:
            to.outs = std::move(from.outs);
            to.apps = std::move(from.apps);
            break;
        case PART_MEDIA:
            to.media = from.media;
            to.playing = from.playing;
            to.session = from.session;
            to.source = std::move(from.source);
            to.title = std::move(from.title);
            to.artist = std::move(from.artist);
            to.art = std::move(from.art);
            break;
    }
    to.read |= 1u << part;
}

static void OnSystemState() {
    std::vector<Reading> ready;
    {
        std::lock_guard l(g_sysLock);
        ready.swap(g_readings);
    }
    bool changed = false;  // vários recados podem chegar para um mesmo lote de leituras
    for (auto& r : ready) {
        if (r.seen != g_edits[r.part] + 1)
            continue;  // pedida antes da última mudança: não pode desfazê-la
        // Durante um arraste, o brilho mostrado é o do cursor; depois, o Windows ainda
        // demora um pouco a informar o valor novo.
        if (r.part == PART_BRIGHT && (Q.p.dragging || r.at < g_brightAt + 1500))
            continue;
        CopyPart(r.part, r.state, Y);
        changed = true;
    }
    if (changed && Q.p.Open()) {
        PlaceControl();
        Q.p.Paint();
    }
}

static void Tile(Canvas& c, Rect r, bool hot = false, float rad = 15) {
    if (!g_hc.on)
        c.Fill({r.left, r.top + 1, r.right, r.bottom + 1}, rad, C(0x000000, T.dark ? .10f : .05f));
    c.Plate(r, rad, hot ? T.tileHot : T.tile, hot);
}

static void RoundIcon(Canvas& c, float cx, float cy, float rad, PCWSTR glyph, bool on, UINT32 color = AccentColor()) {
    c.Disc(cx, cy, rad, on ? C(color) : T.off, on);
    c.Icon(glyph, {cx - rad, cy - rad, cx + rad, cy + rad}, rad * 1.02f, on ? OnAccent() : T.text);
}

static void Switch(Canvas& c, Rect r, bool on) {
    float h = r.bottom - r.top, rad = h / 2;
    float x = on ? r.right - rad : r.left + rad;
    if (g_hc.on) {
        if (on)
            c.Fill(r, rad, C(AccentColor()));
        else
            c.Plate(r, rad, {});
        c.Dot(x, r.top + rad, rad - 3, on ? OnAccent() : T.text);
        return;
    }
    c.Fill(r, rad, on ? C(AccentColor()) : T.dark ? C(0xFFFFFF, .22f) : C(0x10131A, .16f));
    c.Dot(x, r.top + rad + .7f, rad - 1.6f, C(0x000000, .14f));
    c.Dot(x, r.top + rad, rad - 2, C(0xFFFFFF));
}

static void Slider(Canvas& c, Panel& p, Rect r, float v, PCWSTR glyph, std::function<void(float)> set) {
    float h = r.bottom - r.top, rad = h / 2, knob = r.left + rad + (r.right - r.left - h) * std::clamp(v, 0.f, 1.f);
    if (g_hc.on) {
        c.Plate(r, rad, {});
        c.Fill({r.left, r.top, knob + rad, r.bottom}, rad, C(AccentColor()));
        c.Dot(knob, r.top + rad, rad - .5f, T.text);
    } else {
        c.Fill(r, rad, T.dark ? C(0xFFFFFF, .13f) : C(0x10131A, .10f));
        c.Fill({r.left, r.top, knob + rad, r.bottom}, rad, C(0xFFFFFF, T.dark ? .92f : 1));
        c.Dot(knob, r.top + rad + .8f, rad, C(0x000000, .10f));
        c.Dot(knob, r.top + rad, rad - .5f, C(0xFFFFFF));
        c.Stroke({knob - rad + .5f, r.top + .5f, knob + rad - .5f, r.bottom - .5f}, rad, C(0x000000, .10f), .8f);
    }
    // Com contraste, o ícone fica sobre o botão ou sobre o trecho preenchido.
    const auto mark = !g_hc.on ? C(0x3A3F48) : knob - r.left < rad * 1.6f ? C(g_hc.window) : OnAccent();
    c.Icon(glyph, {r.left + 3, r.top, r.left + 23, r.bottom}, 12.5f, mark);
    // A área útil desconta as metades do botão, para o cursor ficar sobre ele.
    p.Add({r.left + rad, r.top - 5, r.right - rad, r.bottom + 5}, nullptr, set);
    p.Add({r.left, r.top - 5, r.left + rad, r.bottom + 5}, [set] { set(0); Q.p.Paint(); });
    p.Add({r.right - rad, r.top - 5, r.right, r.bottom + 5}, [set] { set(1); Q.p.Paint(); });
}

static PCWSTR VolumeGlyph() {
    return B.volume < 0 || B.muted ? L"\uE74F" : B.volume == 0 ? L"\uE992" : B.volume < 34 ? L"\uE993" : B.volume < 67 ? L"\uE994" : L"\uE995";
}

static void DragBrightness(float v) {
    int to = std::max(1, (int)(v * 100 + .5f));
    g_brightAt = GetTickCount64();
    if (to == Y.bright)
        return;
    Y.bright = to;
    {
        std::lock_guard l(g_brightLock);
        g_brightTarget = to;
    }
    g_brightReady.notify_one();
}

static void ToggleWifi() {
    Y.wifiOn = !Y.wifiOn;
    Command(LANE_WIFI, 1 << PART_WIFI | 1 << PART_NETWORKS, [on = Y.wifiOn] {
        g_calls.setWifi(on);
        Sleep(on ? 1200 : 200);
    });
    OnToggle();
}

static void ToggleBluetooth() {
    Y.btOn = !Y.btOn;
    Command(LANE_BT, 1 << PART_BT | 1 << PART_DEVICES, [on = Y.btOn] { g_calls.setBluetooth(on); });
    OnToggle();
}

static void ToggleAirplane() {
    Y.air = !Y.air;
    constexpr unsigned parts = 1 << PART_AIR | 1 << PART_WIFI | 1 << PART_NETWORKS | 1 << PART_BT | 1 << PART_DEVICES;
    Command(LANE_RADIO, parts, [air = Y.air] {
        com_ptr<IRadioManager_> m;
        if (SUCCEEDED(CoCreateInstance(kRadioManager, nullptr, CLSCTX_ALL, __uuidof(IRadioManager_), m.put_void())))
            m->SetSystemRadioState(!air);
        Sleep(700);
    });
    OnToggle();
}

static void MediaCommand(int what) {
    Command(LANE_COMMAND, 1 << PART_MEDIA, [what] { g_calls.media(what); });
}

// Mostra na hora o que a pessoa pediu; a confirmação vem com a leitura seguinte.
static void OnToggle() {
    PlaceControl();
    Q.p.Paint();
}

static void PaintMain(Canvas& c) {
    Panel& p = Q.p;
    const float W = p.w, pad = 13, gap = 10, half = (W - pad * 2 - gap) / 2;
    float y = pad;
    // Conexões
    Rect net{pad, y, pad + half, y + 150};
    Tile(c, net);
    struct {
        PCWSTR name, glyph;
        std::wstring sub;
        bool on;
        std::function<void()> toggle, open;
    } rows[] = {
        {L"Wi-Fi", L"\uE701", !Y.wifi ? Tr(L"Indisponível", L"Unavailable") : !Y.wifiOn ? Tr(L"Desativado", L"Off") : Y.ssid.empty() ? Tr(L"Não conectado", L"Not Connected") : Y.ssid, Y.wifiOn, ToggleWifi, [] { GoPage(PAGE_WIFI); }},
        {L"Bluetooth", L"\uE702", !Y.bt ? Tr(L"Indisponível", L"Unavailable") : Y.btOn ? Tr(L"Ativado", L"On") : Tr(L"Desativado", L"Off"), Y.btOn, ToggleBluetooth, [] { GoPage(PAGE_BLUETOOTH); }},
        {Tr(L"Modo Avião", L"Airplane Mode"), L"\uE709", Y.air ? Tr(L"Ativado", L"On") : Tr(L"Desativado", L"Off"), Y.air, ToggleAirplane, ToggleAirplane},
    };
    for (int i = 0; i < 3; i++) {
        auto& r = rows[i];
        float cy = net.top + 28 + i * 47.f;
        Rect text{net.left + 46, cy - 20, net.right - 4, cy + 20};
        if (p.Hover(text))
            c.Plate({text.left - 3, text.top + 2, text.right, text.bottom - 2}, 9, T.hover, true);
        RoundIcon(c, net.left + 27, cy, 15, r.glyph, r.on, i == 2 ? 0xFF9F0A : AccentColor());
        c.Text(r.name, {text.left + 2, cy - 17, text.right - 4, cy}, 13, T.text, 600);
        c.Text(r.sub, {text.left + 2, cy - 1, text.right - 4, cy + 15}, 11, T.dim);
        p.Add(text, r.open);
        p.Add({net.left + 10, cy - 17, net.left + 44, cy + 17}, r.toggle);
    }
    // Não perturbe, modo escuro e captura
    float x2 = net.right + gap;
    Rect dnd{x2, y, W - pad, y + 70};
    Tile(c, dnd, p.Hover(dnd));
    RoundIcon(c, dnd.left + 28, dnd.top + 35, 15, L"\uE708", Y.quiet, 0x5E5CE6);
    c.Wrap(Tr(L"Não Perturbe", L"Do Not Disturb"), {dnd.left + 52, dnd.top + (Y.quietOk ? 19.f : 19.f), dnd.right - 6, dnd.bottom}, 13, T.text, 600, false);
    c.Text(Y.quiet ? Tr(L"Ativado", L"On") : Tr(L"Desativado", L"Off"), {dnd.left + 52, dnd.top + 36, dnd.right - 6, dnd.top + 53}, 11, T.dim);
    p.Add(dnd, [] {
        if (!Y.quietOk) {
            Open(L"ms-settings:quiethours");
            return;
        }
        Y.quiet = !Y.quiet;
        Command(LANE_RADIO, 1 << PART_QUIET, [on = Y.quiet] { SetQuiet(on); });
        OnToggle();
    });
    float sq = (half - gap) / 2;
    auto small = [&](Rect r, PCWSTR glyph, PCWSTR a, PCWSTR b, bool on, std::function<void()> f) {
        Tile(c, r, p.Hover(r));
        float cx = (r.left + r.right) / 2;
        if (on)
            c.Dot(cx, r.top + 22, 14, C(AccentColor()));
        c.Icon(glyph, {r.left, r.top + 8, r.right, r.top + 36}, 17, on ? OnAccent() : T.text);
        c.Center(a, {r.left, r.top + (b ? 38.f : 43.f), r.right, r.top + (b ? 52.f : 57.f)}, 10.5f, T.text, 500);
        if (b)
            c.Center(b, {r.left, r.top + 50, r.right, r.top + 64}, 10.5f, T.text, 500);
        p.Add(r, f);
    };
    small({x2, y + 80, x2 + sq, y + 150}, L"\uE793", Tr(L"Modo", L"Dark"), Tr(L"Escuro", L"Mode"), T.system, [] {
        ToggleDark();
    });
    small({x2 + sq + gap, y + 80, W - pad, y + 150}, L"\uE722", Tr(L"Captura", L"Screen"), Tr(L"de Tela", L"Capture"), false, [] {
        CloseControl();
        std::thread([] { Sleep(200); SendChord({VK_LWIN, VK_SHIFT, 'S'}); }).detach();
    });
    y += 150 + gap;
    // Brilho e som
    if (Y.bright >= 0) {
        Rect r{pad, y, W - pad, y + 62};
        Tile(c, r);
        c.Text(Tr(L"Tela", L"Display"), {r.left + 14, r.top + 7, r.right, r.top + 25}, 13, T.text, 600);
        Slider(c, p, {r.left + 12, r.top + 29, r.right - 12, r.top + 51}, Y.bright / 100.f, L"\uE706", DragBrightness);
        y += 62 + gap;
    }
    Rect snd{pad, y, W - pad, y + 62};
    Tile(c, snd);
    c.Text(Tr(L"Som", L"Sound"), {snd.left + 14, snd.top + 7, snd.right, snd.top + 25}, 13, T.text, 600);
    Slider(c, p, {snd.left + 12, snd.top + 29, snd.right - 46, snd.top + 51}, B.muted ? 0 : std::max(0, B.volume) / 100.f, VolumeGlyph(), SetVolume);
    Rect out{snd.right - 38, snd.top + 27, snd.right - 12, snd.top + 53};
    const bool overOut = p.Hover(out);
    c.Disc((out.left + out.right) / 2, (out.top + out.bottom) / 2, 13, overOut ? T.hover : T.off, overOut);
    c.Icon(L"\uE7F5", out, 13, overOut && g_hc.on ? OnAccent() : T.text);
    p.Add(out, [] { GoPage(PAGE_SOUND); });
    y += 62 + gap;
    // Mídia
    Rect med{pad, y, W - pad, y + 66};
    Tile(c, med);
    Rect art{med.left + 11, med.top + 11, med.left + 55, med.top + 55};
    if (Y.media && Y.art)
        c.Clip(art, 7, [&] { DrawBitmap(c, *Y.art, art, true); });
    else {
        c.Plate(art, 7, T.off);
        c.Icon(L"\uE8D6", art, 20, T.dim);
    }
    if (Y.media) {
        c.Text(Y.title, {art.right + 11, med.top + 15, med.right - 100, med.top + 33}, 13, T.text, 600);
        c.Text(Y.artist, {art.right + 11, med.top + 32, med.right - 100, med.top + 50}, 11.5f, T.dim);
        const PCWSTR g[] = {L"\uEB9E", Y.playing ? L"\uE769" : L"\uE768", L"\uEB9D"};
        for (int i = 0; i < 3; i++) {
            Rect b{med.right - 98 + i * 30.f, med.top + 18, med.right - 68 + i * 30.f, med.top + 48};
            if (p.Hover(b))
                c.Plate(b, 8, T.hover, true);
            c.Icon(g[i], b, i == 1 ? 18.f : 15.f, T.text);
            p.Add(b, [i] { MediaCommand(i); });
        }
    } else {
        c.Text(Tr(L"Nada em Reprodução", L"Nothing Playing"), {art.right + 11, med.top, med.right - 10, med.bottom}, 13, T.dim, 500);
    }
    y += 66 + gap;
    // Atalhos
    float w4 = (W - pad * 2 - gap * 3) / 4;
    const struct {
        PCWSTR glyph, name;
        void (*act)();
    } links[] = {
        {L"\uEBC6", Tr(L"Projetar", L"Project"), [] { SendChord({VK_LWIN, 'P'}); }},
        {L"\uEC15", Tr(L"Transmitir", L"Cast"), [] { SendChord({VK_LWIN, 'K'}); }},
        {L"\uE776", Tr(L"Acesso", L"Access"), [] { Open(L"ms-settings:easeofaccess"); }},
        {L"\uE713", Tr(L"Ajustes", L"Settings"), [] { Open(L"ms-settings:"); }},
    };
    for (int i = 0; i < 4; i++) {
        Rect r{pad + i * (w4 + gap), y, pad + i * (w4 + gap) + w4, y + 58};
        Tile(c, r, p.Hover(r));
        c.Icon(links[i].glyph, {r.left, r.top + 8, r.right, r.top + 34}, 17, T.text);
        c.Center(links[i].name, {r.left, r.top + 35, r.right, r.top + 51}, 10.5f, T.text, 500);
        p.Add(r, [f = links[i].act] {
            CloseControl();
            f();
        });
    }
}

// Cabeçalho das páginas internas. Devolve a altura ocupada.
static void PageHead(Canvas& c, const std::wstring& title, int state, std::function<void()> toggle, std::function<void()> back = {}) {
    Panel& p = Q.p;
    float x = 16;
    if (Q.sub) {
        Rect b{10, 14, 38, 42};
        if (p.Hover(b))
            c.Plate(b, 8, T.hover, true);
        c.Icon(L"\uE76B", b, 13, T.text);
        p.Add(b, back ? back : [] { GoPage(PAGE_MAIN); });
        x = 44;
    }
    c.Text(title, {x, 14, p.w - 70, 42}, 15, T.text, 700);
    if (state >= 0) {
        Rect s{p.w - 54, 17, p.w - 14, 40};
        Switch(c, s, state);
        p.Add(s, toggle);
    }
    c.HLine(14, p.w - 14, 53, T.line);
}

static void PageLink(Canvas& c, PCWSTR text, PCWSTR target) {
    Panel& p = Q.p;
    c.HLine(14, p.w - 14, p.h - 45, T.line);
    Rect r{8, p.h - 39, p.w - 8, p.h - 8};
    if (p.Hover(r))
        c.Fill(r, 9, C(AccentColor()));
    c.Text(text, {18, r.top, r.right - 8, r.bottom}, 13, p.Hover(r) ? OnAccent() : T.text);
    p.Add(r, [t = std::wstring(target)] {
        CloseControl();
        Open(t);
    });
}

static Rect PageRow(Canvas& c, float y, PCWSTR glyph, bool on, const std::wstring& name, std::function<void()> act, float right = 54) {
    Panel& p = Q.p;
    Rect r{8, y, p.w - 8, y + 34};
    if (act && p.Hover(r))
        c.Plate(r, 9, T.hover, true);
    RoundIcon(c, 28, y + 17, 12.5f, glyph, on);
    c.Text(name, {49, y, p.w - 8 - right, y + 34}, 13, T.text, on ? 600 : 400);
    if (act)
        p.Add(r, act);
    return r;
}

static void BackToNetworks() {
    const bool sub = g_key.sub;
    GoPage(PAGE_WIFI);
    Q.sub = sub;
    Q.p.Paint();
}

static void JoinDone(unsigned id, Joined how) {
    if (!Q.p.Open() || Q.page != PAGE_WIFIKEY || id != g_key.id)
        return;
    if (how == JOINED || how == JOINED_UNSAVED)
        return BackToNetworks();
    g_key.state = how == JOIN_BLOCKED ? KeyAsk::BLOCKED : KeyAsk::REFUSED;
    Q.p.Paint();
}

static void SendKey() {
    if (g_key.state == KeyAsk::JOINING || !g_key.key.Valid())
        return;
    auto profile = std::make_shared<ProfileText>();
    WifiProfile(*profile, g_key.net, g_key.key);
    g_key.key.Clear();
    g_key.state = KeyAsk::JOINING;
    Command(LANE_JOIN, 1 << PART_WIFI | 1 << PART_NETWORKS, [profile, n = g_key.net, id = g_key.id] {
        const Joined how = JoinNetwork(n, *profile);
        NewsLater([how, id] { JoinDone(id, how); });
    });
    Q.p.Paint();
}

static void KeyPageKey(UINT m, WPARAM w) {
    if (m == WM_TIMER) {  // só a camada do cursor
        g_key.blink = !g_key.blink;
        Q.p.Blink(g_key.blink);
        return;
    }
    if (m == WM_KEYDOWN && w == VK_ESCAPE)
        return BackToNetworks();
    if (g_key.state == KeyAsk::JOINING)
        return;
    const bool ctrl = GetKeyState(VK_CONTROL) < 0 && GetKeyState(VK_MENU) >= 0;  // AltGr é Ctrl+Alt
    if (m == WM_KEYDOWN) {
        if (w == VK_RETURN)
            return SendKey();
        if (w == VK_BACK && ctrl)
            g_key.key.Clear();
        else if (w == VK_BACK)
            g_key.key.Back();
        else if ((w == 'V' && ctrl) || (w == VK_INSERT && GetKeyState(VK_SHIFT) < 0))
            g_key.key.Paste();
        else
            return;
    } else if (m == WM_CHAR && w >= 32 && w != 127) {
        g_key.key.Add((wchar_t)w);
    } else {
        return;
    }
    g_key.state = KeyAsk::TYPING;
    g_key.blink = true;
    Q.p.Paint();
}

// Pede a senha de uma rede que o Windows ainda não conhece.
static void AskKey(const Network& n) {
    g_key.net = n;
    g_key.key.Clear();
    g_key.state = KeyAsk::TYPING;
    g_key.blink = true;
    g_key.id++;
    g_key.sub = Q.sub;
    GoPage(PAGE_WIFIKEY);
    Q.p.key = KeyPageKey;
    Q.p.lost = [] {  // outra janela tomou o teclado: a senha pela metade não fica na tela
        if (Q.p.Open() && GetForegroundWindow() != Q.p.win.hwnd)
            CloseControl();
    };
    Q.p.TakeKeys(true);
    SetTimer(Q.p.win.hwnd, 1, GetCaretBlinkTime() == INFINITE ? 530 : GetCaretBlinkTime(), nullptr);
}

static void PaintWifiKey(Canvas& c) {
    Panel& p = Q.p;
    PageHead(c, g_key.net.ssid, -1, {}, BackToNetworks);
    c.Text(Tr(L"Digite a senha da rede", L"Enter the network password"), {16, 62, p.w - 16, 82}, 12, T.dim, 600);

    // Só pontos: a senha nunca é desenhada.
    const Rect f{16, 88, p.w - 16, 122}, in{f.left + 11, f.top, f.right - 11, f.bottom};
    c.Plate(f, 8, T.dark ? C(0xFFFFFF, .08f) : C(0x000000, .05f));
    c.Stroke({f.left + .75f, f.top + .75f, f.right - .75f, f.bottom - .75f}, 7.25f, C(AccentColor(), .8f), 1.5f);
    const float cy = (f.top + f.bottom) / 2, step = 9;
    const float x0 = in.left - std::max(0.f, g_key.key.n * step + 3 - (in.right - in.left));  // o fim fica à vista
    c.dc->PushAxisAlignedClip(in, D2D1_ANTIALIAS_MODE_ALIASED);
    for (size_t i = 0; i < g_key.key.n; i++)
        c.Dot(x0 + i * step + step / 2, cy, 3, T.text);
    c.dc->PopAxisAlignedClip();
    const float x = x0 + g_key.key.n * step + 1;
    if (g_key.state != KeyAsk::JOINING)
        p.caretAt = {{x, cy - 9, x + 1.6f, cy + 9}, in, g_key.blink};
    p.Add(f, [] {});  // um clique no campo traz o teclado de volta

    const bool valid = g_key.key.Valid(), joining = g_key.state == KeyAsk::JOINING;
    PCWSTR status = joining ? Tr(L"Conectando…", L"Connecting…")
                    : g_key.state == KeyAsk::REFUSED ? Tr(L"Não conectou. Confira a senha.", L"Couldn't connect. Check the password.")
                    : g_key.state == KeyAsk::BLOCKED ? Tr(L"O Windows não aceitou a conexão.", L"Windows didn't accept the connection.")
                    : valid ? L"" : Tr(L"Pelo menos 8 caracteres", L"At least 8 characters");
    c.Text(status, {16, 128, p.w - 16, 148}, 11.5f,
           g_key.state == KeyAsk::REFUSED || g_key.state == KeyAsk::BLOCKED ? Ink(T.dark ? C(0xFF6B61) : C(0xC9251B)) : T.dim);

    const float mid = p.w / 2;
    const Rect cancel{16, 154, mid - 4, 184}, join{mid + 4, 154, p.w - 16, 184};
    c.Plate(cancel, 8, p.Hover(cancel) ? T.tileHot : T.off, p.Hover(cancel));
    c.Center(Tr(L"Cancelar", L"Cancel"), cancel, 13, T.text, 600);
    p.Add(cancel, BackToNetworks);
    const bool ready = valid && !joining;
    if (ready)
        c.Fill(join, 8, C(p.Hover(join) && !g_hc.on ? Blend(AccentColor(), 0xFFFFFF, .13f) : AccentColor()));
    else
        c.Plate(join, 8, T.off);
    if (g_hc.on && ready && p.Hover(join))
        c.Plate(join, 8, {});
    c.Center(Tr(L"Conectar", L"Connect"), join, 13, ready ? OnAccent() : T.gray, 600);
    if (ready)
        p.Add(join, SendKey);

    c.Text(Tr(L"O Windows guarda a senha para reconectar.", L"Windows keeps the password to reconnect."), {16, 192, p.w - 16, 210}, 11, T.dim);
    PageLink(c, Tr(L"Ajustes de Rede…", L"Network Settings…"), L"ms-settings:network-wifi");
}

static void PaintWifi(Canvas& c) {
    PageHead(c, L"Wi-Fi", Y.wifi ? Y.wifiOn : -1, ToggleWifi);
    float y = 60;
    c.Text(Tr(L"Redes", L"Networks"), {16, y, 200, y + 20}, 11.5f, T.dim, 600);
    y += 23;
    if (!Y.wifiOn || Y.nets.empty()) {
        c.Text(!Y.wifi ? Tr(L"Nenhum adaptador Wi-Fi", L"No Wi-Fi adapter") : !Y.wifiOn ? Tr(L"O Wi-Fi está desativado", L"Wi-Fi is off") : Y.wifiDenied ? Tr(L"Ative a localização para ver as redes", L"Turn on location to see networks") : Tr(L"Buscando redes…", L"Looking for networks…"), {16, y, Q.p.w - 16, y + 34}, 13, T.dim);
    } else {
        const PCWSTR g[] = {L"\uE872", L"\uE872", L"\uE873", L"\uE874", L"\uE701"};
        auto faint = T.text;
        faint.a = .28f;
        for (size_t i = 0; i < Rows(Y.nets.size(), 9); i++, y += 36) {
            auto& n = Y.nets[i];
            Rect r = PageRow(c, y, g[n.bars], n.connected, n.ssid, [n] {
                if (!n.connected && n.profile.empty() && n.auth != AUTH_OTHER)
                    return AskKey(n);
                if (!n.connected)
                    Join(n);
                CloseControl();
            });
            if (n.bars < 4 && !g_hc.on)  // o sinal que falta aparece apagado
                c.Icon(L"\uE701", {15.5f, r.top + 4.5f, 40.5f, r.top + 29.5f}, 12.75f, n.connected ? C(0xFFFFFF, .4f) : faint);
            if (n.secure)
                c.Icon(L"\uE72E", {r.right - 34, r.top, r.right - 10, r.bottom}, 11.5f, T.dim);
        }
    }
    PageLink(c, Tr(L"Ajustes de Rede…", L"Network Settings…"), L"ms-settings:network-wifi");
}

// Anel com a carga: verde, ou vermelho quando está acabando.
static void BatteryRing(Canvas& c, float x, float y, int level) {
    auto col = Ink(level <= 20 ? C(0xFF3B30) : T.dark ? C(0x30D158) : C(0x34C759)), track = col;
    track.a = .24f;
    if (g_hc.on)
        track = T.gray;
    c.Arc(x, y, 9.5f, 1, track, 3.4f);
    c.Arc(x, y, 9.5f, std::max(level, 2) / 100.f, col, 3.4f);
}

static void PaintBluetooth(Canvas& c) {
    PageHead(c, L"Bluetooth", Y.bt ? Y.btOn : -1, ToggleBluetooth);
    float y = 60;
    c.Text(Tr(L"Dispositivos", L"Devices"), {16, y, 200, y + 20}, 11.5f, T.dim, 600);
    y += 23;
    if (!Y.btOn || Y.devices.empty())
        c.Text(Y.bt && Y.btOn ? Y.read & 1 << PART_DEVICES ? Tr(L"Nenhum dispositivo emparelhado", L"No paired devices") : Tr(L"Buscando dispositivos…", L"Looking for devices…")
               : Y.bt ? Tr(L"O Bluetooth está desativado", L"Bluetooth is off") : Tr(L"Nenhum adaptador Bluetooth", L"No Bluetooth adapter"),
               {16, y, Q.p.w - 16, y + 34}, 13, T.dim);
    else
        for (auto& d : Y.devices) {
            float right = d.battery >= 0 ? 74.f : d.on ? 76.f : 14.f;
            Rect r = PageRow(c, y, d.glyph, d.on, d.name, [] {
                CloseControl();
                Open(L"ms-settings:bluetooth");
            }, right);
            if (d.battery >= 0) {
                BatteryRing(c, r.right - 20, (r.top + r.bottom) / 2, d.battery);
                c.Right(std::to_wstring(d.battery) + L"%", {r.left, r.top, r.right - 38, r.bottom}, 12, d.battery <= 20 ? Ink(C(0xFF3B30)) : T.dim, 600);
            } else if (d.on) {
                c.Right(Tr(L"Conectado", L"Connected"), {r.left, r.top, r.right - 10, r.bottom}, 11, T.dim);
            }
            y += 36;
        }
    PageLink(c, Tr(L"Ajustes de Bluetooth…", L"Bluetooth Settings…"), L"ms-settings:bluetooth");
}

// O app de uma sessão de som, na lista de apps instalados ou pelo programa.
static AppPtr AudioAppOf(const AudioApp& a) {
    if (!a.aumid.empty())
        if (auto app = FindAumid(a.aumid))
            return app;
    return a.path.empty() ? nullptr : AppFromExe(a.path);
}

// Uma linha por app com som: o ícone liga e desliga o mudo, e o controle muda só o volume dele.
// Os sons do sistema ficam por último, os outros em ordem de nome.
static void PaintAudioApps(Canvas& c, float top) {
    struct Row {
        std::wstring name;
        AudioApp a;
        AppPtr app;
        bool system;
    };
    std::vector<Row> rows;
    for (auto& a : Y.apps) {
        Row r{L"", a, nullptr, a.path.empty() && a.aumid.empty()};
        r.app = AudioAppOf(a);
        if (r.app) {
            r.name = r.app->name;
        } else if (r.system) {
            r.name = Tr(L"Sons do Sistema", L"System Sounds");
        } else {
            r.name = PathFindFileNameW((a.path.empty() ? a.aumid : a.path).c_str());
            if (r.name.size() > 4 && Lower(r.name).ends_with(L".exe"))
                r.name.resize(r.name.size() - 4);
        }
        rows.push_back(std::move(r));
    }
    std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
        if (a.system != b.system)
            return b.system;
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT, LINGUISTIC_IGNORECASE, a.name.c_str(), -1, b.name.c_str(), -1, nullptr, nullptr, 0) == CSTR_LESS_THAN;
    });
    auto draw = [](Canvas& c, const std::vector<Row>& rows, float y) {
        Panel& p = Q.p;
        for (auto& r : rows) {
            const std::wstring key = AudioKey(r.a);
            Rect hit{12, y + 4, 48, y + 40}, icon{16, y + 8, 44, y + 36};
            p.Light(hit, 9, true);
            if (r.app) {
                AppTile(c, r.app, icon);
            } else {
                c.Plate(icon, 7, T.off);
                c.Icon(r.system ? L"\uE770" : L"\uECAA", icon, 15, T.text);
            }
            if (r.a.muted) {  // o selo de mudo, no canto do ícone
                c.Disc(42, y + 34, 8.5f, T.dark ? C(0x3A3F4A) : C(0xFFFFFF));
                c.Icon(L"\uE74F", {34, y + 26, 50, y + 42}, 10, T.text);
            }
            p.Add(hit, [key, mute = !r.a.muted] {
                SetAppSound(key, -1, mute);
                Q.p.Paint();
            });
            c.Text(r.name, {55, y + 2, p.w - 16, y + 22}, 12.5f, r.a.muted ? T.dim : T.text);
            Slider(c, p, {55, y + 23, p.w - 16, y + 39}, r.a.muted ? 0 : r.a.volume, L"", [key](float v) { SetAppSound(key, v, v > 0 ? 0 : -1); });
            y += kAppRow;
        }
    };
    if (rows.size() <= kAppRows) {
        draw(c, rows, top);
        return;
    }
    Q.p.Roll({0, top, Q.p.w, top + kAppRows * kAppRow}, Q.scroll, Q.limit, [rows = std::move(rows), top, draw](Canvas& c, float, float) {
        draw(c, rows, top - Q.scroll);
        return rows.size() * kAppRow;
    });
}

static void PaintSound(Canvas& c) {
    Q.limit = 0;
    PageHead(c, Tr(L"Som", L"Sound"), -1, nullptr);
    Slider(c, Q.p, {16, 66, Q.p.w - 16, 88}, B.muted ? 0 : std::max(0, B.volume) / 100.f, VolumeGlyph(), SetVolume);
    float y = 98;
    c.Text(Tr(L"Saída", L"Output"), {16, y, 200, y + 20}, 11.5f, T.dim, 600);
    y += 23;
    if (Y.outs.empty())
        c.Text(Tr(L"Nenhuma saída de áudio", L"No audio output"), {16, y, Q.p.w - 16, y + 34}, 13, T.dim);
    for (auto& o : Y.outs) {
        PageRow(c, y, L"\uE7F5", o.current, o.name, [id = o.id] {
            for (auto& i : Y.outs)
                i.current = i.id == id;
            Command(LANE_SOUND, 1 << PART_SOUND, [id] {
                com_ptr<IPolicyConfig_> pc;
                if (SUCCEEDED(CoCreateInstance(kPolicyConfig, nullptr, CLSCTX_ALL, __uuidof(IPolicyConfig_), pc.put_void())))
                    for (ERole r : {eConsole, eMultimedia, eCommunications})
                        pc->SetDefaultEndpoint(id.c_str(), r);
            });
            OnToggle();
        });
        y += 36;
    }
    if (!Y.apps.empty()) {
        if (Y.outs.empty())
            y += 36;  // a linha do aviso de que não há saída
        c.Text(Tr(L"Apps", L"Apps"), {16, y + 1, 200, y + 21}, 11.5f, T.dim, 600);
        PaintAudioApps(c, y + 23);
    }
    PageLink(c, Tr(L"Ajustes de Som…", L"Sound Settings…"), L"ms-settings:sound");
}

static void PaintBattery(Canvas& c) {
    SYSTEM_POWER_STATUS ps{};
    GetSystemPowerStatus(&ps);
    PageHead(c, Tr(L"Bateria", L"Battery"), -1, nullptr);
    c.Right(B.battery >= 0 ? std::to_wstring(B.battery) + L"%" : L"—", {0, 14, Q.p.w - 16, 42}, 14, T.dim, 600);
    Rect bar{16, 68, Q.p.w - 16, 78};
    c.Plate(bar, 5, T.off);
    float w = (bar.right - bar.left) * std::max(0, B.battery) / 100;
    c.Fill({bar.left, bar.top, bar.left + std::max(10.f, w), bar.bottom}, 5, Ink(B.battery <= 20 && !B.charging ? C(0xFF3B30) : C(0x34C759)));
    c.Text(std::wstring(Tr(L"Fonte de alimentação: ", L"Power source: ")) + (B.charging ? Tr(L"Adaptador", L"Power Adapter") : Tr(L"Bateria", L"Battery")), {16, 86, Q.p.w - 12, 108}, 13, T.text);
    std::wstring t = B.charging ? (B.battery >= 99 ? Tr(L"Totalmente carregada", L"Fully charged") : ps.BatteryFlag & 8 ? Tr(L"Carregando", L"Charging") : Tr(L"Conectada, sem carregar", L"Plugged in, not charging")) : Tr(L"Calculando o tempo restante…", L"Calculating time remaining…");
    if (!B.charging && ps.BatteryLifeTime != (DWORD)-1)
        t = FillIn(Tr(L"Restam {0} h {1} min", L"{0} h {1} min remaining"), std::to_wstring(ps.BatteryLifeTime / 3600), std::to_wstring(ps.BatteryLifeTime / 60 % 60));
    c.Text(t, {16, 107, Q.p.w - 12, 128}, 12, T.dim);
    PageLink(c, Tr(L"Ajustes de Bateria…", L"Battery Settings…"), L"ms-settings:batterysaver");
}



static D2D1_SIZE_F WeatherSize() {
    Weather v;
    {
        std::lock_guard l(g_weatherLock);
        v = g_weather;
    }
    size_t n = NextDays(v).size();
    return {332, !v.ok ? 134.f : 152 + n * 32.f};
}

static void PaintWeather(Canvas& c) {
    Panel& p = Q.p;
    Weather v;
    {
        std::lock_guard l(g_weatherLock);
        v = g_weather;
    }
    std::wstring name = !v.city.empty() ? v.city : !S.city.empty() ? S.city : Tr(L"Clima", L"Weather");
    c.Text(name, {18, 12, p.w - 18, 36}, 15, T.text, 700);
    if (!v.ok) {
        c.Text(Tr(L"Sem previsão no momento", L"No forecast right now"), {18, 44, p.w - 18, 68}, 13, T.dim);
    } else {
        const auto days = NextDays(v);
        SYSTEMTIME now;
        GetLocalTime(&now);
        c.Text(Degrees(v.temp), {17, 38, 120, 90}, 40, T.text, 300);
        DrawWeatherIcon(c, p.w - 40, 42, v.code, v.day, !T.dark);
        c.Right(WeatherText(v.code, v.day), {110, 44, p.w - 48, 64}, 13, T.text, 600);
        if (!days.empty() && DayKey(days[0].date) == DayKey(now))
            c.Right(std::wstring(Tr(L"Máx ", L"H ")) + Degrees(days[0].max) + Tr(L"  Mín ", L"  L ") + Degrees(days[0].min),
                    {110, 66, p.w - 18, 86}, 12, T.dim);
        c.HLine(14, p.w - 14, 96, T.line);
        float y = 102;
        for (auto& d : days) {
            std::wstring label = DayKey(d.date) == DayKey(now) ? std::wstring(Tr(L"Hoje", L"Today")) : Replace(DateText(d.date, L"ddd", L"ddd", L"ddd"), L".", L"");
            c.Text(label, {18, y, 68, y + 32}, 13, T.text, 500);
            DrawWeatherIcon(c, 70, y + 5, d.code, true, !T.dark);
            c.Text(WeatherText(d.code, true), {100, y, p.w - 94, y + 32}, 12, T.dim);
            c.Right(Degrees(d.min), {p.w - 94, y, p.w - 56, y + 32}, 13, T.dim);
            c.Right(Degrees(d.max), {p.w - 56, y, p.w - 18, y + 32}, 13, T.text, 600);
            y += 32;
        }
    }
    PageLink(c, Tr(L"Abrir o app Clima…", L"Open the Weather app…"), L"msnweather:");
}

static void PaintCalendar(Canvas& c) {
    Panel& p = Q.p;
    SYSTEMTIME now;
    GetLocalTime(&now);
    int m0 = now.wYear * 12 + now.wMonth - 1 + Q.month;
    SYSTEMTIME first{(WORD)(m0 / 12), (WORD)(m0 % 12 + 1), 0, 1, 12};
    FILETIME ft;
    SystemTimeToFileTime(&first, &ft);
    FileTimeToSystemTime(&ft, &first);
    c.Text(DateText(now, L"dddd", L"dddd", L"dddd"), {18, 13, p.w, 33}, 13, Ink(C(AccentColor())), 600);
    c.Text(DateText(now, L"d 'de' MMMM", L"MMMM d", L"d MMMM"), {18, 31, p.w, 58}, 20, T.text, 700);
    c.HLine(14, p.w - 14, 67, T.line);
    c.Text(DateText(first, L"MMMM 'de' yyyy", L"MMMM yyyy", L"MMMM yyyy"), {18, 75, p.w - 96, 99}, 13.5f, T.text, 600);
    const PCWSTR nav[] = {L"\uE76B", nullptr, L"\uE76C"};
    for (int i = 0; i < 3; i++) {
        Rect r{p.w - 92 + i * 27.f, 75, p.w - 66 + i * 27.f, 99};
        if (p.Hover(r))
            c.Plate(r, 7, T.hover, true);
        if (nav[i])
            c.Icon(nav[i], r, 11, T.text);
        else
            c.Dot((r.left + r.right) / 2, 87, 3.2f, T.text);
        p.Add(r, [i] {
            Q.month = i == 1 ? 0 : Q.month + i - 1;
            Q.p.Paint();
        });
    }
    const float x0 = 14, cw = (p.w - 28) / 7, y0 = 126, rh = 31;
    const int week = FirstWeekday();
    for (int i = 0; i < 7; i++)
        c.Center(WeekdayLetter((i + week) % 7), {x0 + i * cw, 104, x0 + (i + 1) * cw, 124}, 11, T.dim, 600);
    int off = (first.wDayOfWeek - week + 7) % 7, n = DaysIn(first.wYear, first.wMonth), prev = DaysIn(first.wMonth == 1 ? first.wYear - 1 : first.wYear, (first.wMonth + 10) % 12 + 1);
    for (int i = 0; i < 42; i++) {
        int d = i - off + 1;
        bool in = d >= 1 && d <= n, today = in && !Q.month && d == now.wDay;
        int column = i % 7, row = i / 7;
        Rect r{x0 + column * cw, y0 + row * rh, x0 + (column + 1) * cw, y0 + (row + 1) * rh};
        if (today)
            c.Dot((r.left + r.right) / 2, (r.top + r.bottom) / 2, 13.5f, g_hc.on ? C(AccentColor()) : C(0xFF3B30));
        int weekday = (i + week) % 7;
        auto col = today ? OnAccent() : !in ? (g_hc.on ? T.gray : D2D1_COLOR_F{T.text.r, T.text.g, T.text.b, .25f}) : weekday == 0 || weekday == 6 ? T.dim : T.text;
        c.Center(std::to_wstring(in ? d : d < 1 ? prev + d : d - n), {r.left, r.top - 1, r.right, r.bottom}, 13, col, today ? 700 : 400);
    }
    c.HLine(14, p.w - 14, p.h - 45, T.line);
    Rect r{8, p.h - 39, p.w - 8, p.h - 8};
    if (p.Hover(r))
        c.Fill(r, 9, C(AccentColor()));
    c.Text(Tr(L"Mostrar Notificações…", L"Show Notifications…"), {18, r.top, r.right - 8, r.bottom}, 13, p.Hover(r) ? OnAccent() : T.text);
    p.Add(r, [] {
        CloseControl();
        SendChord({VK_LWIN, 'N'});
    });
}

static void ToggleControl(int page, int from) {
    if (Q.p.Open() && !SameScreen(Q.p.at, g_at))  // aberto em outra tela: vem para esta
        CloseControl();
    else if (Q.p.Open() ? Q.from == from : Q.closedFrom == from && Q.closedOn == g_at.name && GetTickCount64() - Q.closedAt < 300) {
        CloseControl();
        return;
    }
    ClosePopup();
    CloseStart();
    IslandYield(true);
    if (Q.p.Open() && Q.page == PAGE_WIFIKEY)
        LeaveKey();
    bool open = Q.p.Open();
    Q.page = page;
    Q.from = from;
    Q.sub = false;
    Q.month = 0;
    Q.scroll = Q.limit = 0;
    Q.p.paint = [](Canvas& c) {
        switch (Q.page) {
            case PAGE_WIFI:
                return PaintWifi(c);
            case PAGE_WIFIKEY:
                return PaintWifiKey(c);
            case PAGE_BLUETOOTH:
                return PaintBluetooth(c);
            case PAGE_SOUND:
                return PaintSound(c);
            case PAGE_BATTERY:
                return PaintBattery(c);
            case PAGE_CALENDAR:
                return PaintCalendar(c);
            case PAGE_WEATHER:
                return PaintWeather(c);
        }
        PaintMain(c);
    };
    Q.p.wheel = [](float d) {
        // Rodas de alta resolução e touchpads mandam frações de passo.
        static float turn = 0;
        if (Q.page == PAGE_CALENDAR) {
            if (turn += d; fabsf(turn) >= 1) {
                Q.month -= turn > 0 ? 1 : -1;
                turn = 0;
            }
        } else if (Q.page == PAGE_SOUND && Q.limit > 0 && Inside(Q.p.roll.view, Q.p.mx, Q.p.my)) {
            Q.scroll = std::clamp(Q.scroll - d * kAppRow, 0.f, Q.limit);
            Q.p.Scrolled();
        } else if (Q.page == PAGE_MAIN || Q.page == PAGE_SOUND)
            SetVolume(std::max(0, B.volume) / 100.f + d * .02f);
    };
    PlaceControl();
    if (open)
        Q.p.Paint();
    else
        Q.mouse = SetWindowsHookExW(WH_MOUSE_LL, ControlMouseHook, g_inst, 0);
    PaintBar();
    ArmPanelTimer();
    RefreshSystem(page == PAGE_WIFI);
}
