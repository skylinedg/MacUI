////////////////////////////////////////////////////////////////////////////////
// Parte 2: interface, no processo dedicado

namespace Ui {

struct Settings {
    std::wstring appearance, wallpaper, font, dockMode, city;
    std::wstring corner[4];  // a ação de cada canto ativo; vazio, nenhuma
    std::wstring aboutModel, aboutVersion, aboutTagline;
    bool hideTaskbar, menuBar, batteryPct, updateCheck, dock, indicators, startMenu, osd, island, islandAlways;
    bool islandBluetooth, islandPower, islandConnections, brightnessIndicator, hideContent, hideToast;
    std::wstring notes;  // "invite", "on" ou "off"
    int invite;          // o que a pessoa fez com o convite (não é uma opção)
    bool runningApps, taskbarPins, previews, badges, weather, calendar;
    bool buttonsLeft;                 // fechar, minimizar e maximizar à esquerda
    bool barAllScreens, dockFollows;  // com mais de um monitor
    int barHeight, iconSize, magnification;
    std::vector<std::wstring> dockApps;
} S;

struct Theme {
    bool dark = false;    // o vidro é escuro (com contraste: o fundo do tema é escuro)
    bool system = false;  // o modo do Windows
    winrt::Windows::UI::Color bar, dock, menu, about, panel, widget;
    D2D1_COLOR_F text, dim, hover, line;
    D2D1_COLOR_F gray;  // o que está desligado ou não pode ser clicado
    D2D1_COLOR_F tile, tileHot, off, edge;  // blocos e bordas dos painéis
} T;

enum { WM_APP_STOP = WM_APP + 1, WM_APP_REBUILD, WM_APP_APPBAR, WM_APP_RUN, WM_APP_WEATHER, WM_APP_REFRESH, WM_APP_TRASH, WM_APP_SYS, WM_APP_HOTKEY, WM_APP_ICONS, WM_APP_DONE, WM_APP_BIN, WM_APP_BINS,
       WM_APP_ISLAND, WM_APP_SOUND, WM_APP_NET, WM_APP_BLUETOOTH, WM_APP_RADIO, WM_APP_MEDIA,  // os cinco últimos: avisos do Windows
       WM_APP_NEWS,     // o que outra thread descobriu para a ilha
       WM_APP_FRAME };  // um quadro novo, enquanto o Dock se amplia ou o Iniciar rola
enum { TIMER_STATUS = 1, TIMER_WINDOWS, TIMER_SLIDE, TIMER_GUARD, TIMER_REBUILD, TIMER_OSD, TIMER_SYS, TIMER_CLOCK, TIMER_NET, TIMER_RECHECK,
       TIMER_ISLAND, TIMER_ISLAND_HOVER, TIMER_ISLAND_SHAPE, TIMER_NOTICE,
       TIMER_NOTE, TIMER_NOTE_AGAIN, TIMER_NOTE_WIPE, TIMER_INVITE, TIMER_APPS, TIMER_BIN,
       TIMER_PEEK, TIMER_PEEK_CLOSE, TIMER_PEEK_ASK, TIMER_BADGE, TIMER_EDGE, TIMER_CORNER, TIMER_FLIGHT };

// O temporizador lento só garante o que os avisos e os ganchos não cobrem: um aviso
// perdido, a barra de tarefas que volta sem avisar, a Lixeira e o modo por horário. A 5 s,
// ele acorda o processo 12 vezes por minuto, contra 30 antes, e o pior caso para consertar
// um aviso perdido passa de 2 s para 5 s. A Lixeira continua a cada 15 s.
constexpr UINT kGuardMs = 5000;

HANDLE g_thread;
HWND g_ctl;              // janela de controle, oculta
HWND g_fg;               // última janela em primeiro plano que não é nossa
RECT g_mon;              // monitor principal, em pixels (os outros: veja g_screens)
float g_scale = 1;       // DPI do monitor principal / 96
UINT g_msgTaskbarCreated;
bool g_showTaskbar;      // o usuário pediu para ver a barra de tarefas
bool g_fullscreen;
bool g_locked;     // a sessão está bloqueada
bool g_screenOff;  // a tela apagou
std::atomic<bool> g_stopping;
std::mutex g_taskbarLock;  // impede ocultar a barra depois de já tê-la restaurado
bool g_flyoutOpen;         // o Iniciar ou outro painel do Windows ocuparia o lugar do Dock
bool g_refreshPending;     // já há uma atualização do Dock agendada
bool g_appsPending;        // a primeira leitura da lista de apps ainda não chegou

static void LoadSettings() {
    S.appearance = StrSetting(L"appearance");
    S.wallpaper = StrSetting(L"wallpaper");
    S.font = StrSetting(L"font");
    S.dockMode = StrSetting(L"dockBehavior");
    S.city = StrSetting(L"weatherLocation");
    if (S.city.empty()) {
        // Quem já tinha escolhido outra cidade na versão anterior continua com ela.
        std::wstring old = StrSetting(L"weatherCity");
        if (old != L"Rio de Janeiro")
            S.city = old;
    }
    S.aboutModel = StrSetting(L"aboutModel");
    S.aboutVersion = StrSetting(L"aboutVersion");
    S.aboutTagline = StrSetting(L"aboutTagline");
    if (S.aboutTagline.empty())
        S.aboutTagline = Tr(L"Windows 11 no estilo macOS", L"Windows 11, macOS style");
    static const PCWSTR corners[] = {L"cornerTopLeft", L"cornerTopRight", L"cornerBottomLeft", L"cornerBottomRight"};
    for (int i = 0; i < 4; i++) {
        S.corner[i] = StrSetting(corners[i]);
        bool known = false;
        for (PCWSTR a : {L"start", L"search", L"control", L"notifications", L"desktop", L"taskview", L"lock"})
            known |= S.corner[i] == a;
        if (!known)
            S.corner[i].clear();
    }
    ReadAccentOption();
    S.startMenu = Wh_GetIntSetting(L"startMenu");
    S.osd = Wh_GetIntSetting(L"volumeIndicator");
    S.island = Wh_GetIntSetting(L"island");
    S.islandAlways = Wh_GetIntSetting(L"islandAlways");
    S.islandBluetooth = Wh_GetIntSetting(L"islandBluetooth");
    S.islandPower = Wh_GetIntSetting(L"islandPower");
    S.islandConnections = Wh_GetIntSetting(L"islandConnections");
    S.notes = StrSetting(L"islandNotifications");
    if (S.notes != L"on" && S.notes != L"off")
        S.notes = L"invite";
    S.invite = Wh_GetIntValue(L"noteInvite", 0);
    S.hideContent = Wh_GetIntSetting(L"islandHideContent");
    S.hideToast = Wh_GetIntSetting(L"islandHideWindowsToast");
    S.brightnessIndicator = Wh_GetIntSetting(L"brightnessIndicator");
    S.hideTaskbar = Wh_GetIntSetting(L"hideTaskbar");
    S.menuBar = Wh_GetIntSetting(L"menuBar");
    S.barAllScreens = Wh_GetIntSetting(L"menuBarAllScreens");
    S.batteryPct = Wh_GetIntSetting(L"batteryPercentage");
    S.updateCheck = Wh_GetIntSetting(L"updateCheck");
    S.dock = Wh_GetIntSetting(L"dock");
    S.dockFollows = Wh_GetIntSetting(L"dockFollowsMouse");
    S.indicators = Wh_GetIntSetting(L"dockIndicators");
    S.runningApps = Wh_GetIntSetting(L"dockRunningApps");
    S.taskbarPins = Wh_GetIntSetting(L"dockTaskbarPins");
    S.previews = Wh_GetIntSetting(L"dockPreviews");
    S.buttonsLeft = StrSetting(L"buttonsSide") == L"left";
    S.badges = Wh_GetIntSetting(L"dockBadges");
    S.weather = Wh_GetIntSetting(L"widgetWeather");
    S.calendar = Wh_GetIntSetting(L"widgetCalendar");
    S.barHeight = std::clamp(Wh_GetIntSetting(L"menuBarHeight"), 24, 60);
    S.iconSize = std::clamp(Wh_GetIntSetting(L"dockSize"), 24, 128);
    S.magnification = std::clamp(Wh_GetIntSetting(L"dockMagnification"), 100, 250);
    S.dockApps.clear();
    for (int i = 0; i < 100; i++) {
        PCWSTR p = Wh_GetStringSetting(L"dockExtraApps[%d]", i);
        std::wstring s = p ? p : L"";
        Wh_FreeStringSetting(p);
        if (s.empty())
            break;
        S.dockApps.push_back(s);
    }
}

static std::wstring RegStringLM(PCWSTR key, PCWSTR name) {
    WCHAR b[512]{};
    DWORD cb = sizeof b;
    RegGetValueW(HKEY_LOCAL_MACHINE, key, name, RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, nullptr, b, &cb);
    return b;
}

static winrt::Windows::UI::Color Opaque(UINT32 rgb) {
    return {255, (uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
}

static void LoadTheme() {
    T.system = SystemDark();
    LoadAccent();
    LoadContrast();
    if (g_hc.on) {
        // Um fundo opaco no lugar do vidro. Não há tons: o texto secundário é o texto, e o que
        // seria um bloco mais claro vira contorno (veja Canvas::Plate).
        const UINT32 back = g_hc.window;
        T.dark = Luminance(back) < .18f;
        T.bar = T.dock = T.menu = T.about = T.panel = T.widget = Opaque(back);
        T.text = T.dim = T.line = T.edge = C(g_hc.text);
        T.gray = C(g_hc.gray);
        T.hover = T.tile = T.tileHot = T.off = C(back, 0);
        return;
    }
    T.dark = T.system;
    if (T.dark) {
        T.bar = {150, 20, 22, 28};
        T.dock = {120, 38, 42, 52};
        T.menu = {205, 38, 40, 47};
        T.about = {225, 34, 36, 43};
        T.panel = {188, 30, 32, 39};
        T.widget = {120, 28, 34, 46};
        T.text = C(0xFFFFFF, .95f);
        T.dim = C(0xFFFFFF, .55f);
        T.hover = C(0xFFFFFF, .14f);
        T.line = C(0xFFFFFF, .13f);
        T.tile = C(0xFFFFFF, .08f);
        T.tileHot = C(0xFFFFFF, .15f);
        T.off = C(0xFFFFFF, .17f);
        T.edge = C(0xFFFFFF, .20f);
    } else {
        T.bar = {165, 240, 246, 252};
        T.dock = {72, 218, 230, 250};
        T.menu = {200, 246, 248, 252};
        T.about = {215, 240, 241, 248};
        T.panel = {178, 236, 240, 247};
        T.widget = {95, 84, 122, 154};
        T.text = C(0x10131A, .95f);
        T.dim = C(0x10131A, .55f);
        T.hover = C(0x1C3A5E, .12f);
        T.line = C(0x000000, .10f);
        T.tile = C(0xFFFFFF, .58f);
        T.tileHot = C(0xFFFFFF, .85f);
        T.off = C(0x10131A, .11f);
        T.edge = C(0xFFFFFF, .75f);
    }
    T.gray = T.dim;
}

////////////////////////////////////////////////////////////////////////////////
// Gráficos

struct Surface {
    wuc::CompositionDrawingSurface s{nullptr};
    int w = 0, h = 0;

    void Draw(int pw, int ph, float scale, const std::function<void(Canvas&)>& f) {
        pw = std::max(pw, 1);
        ph = std::max(ph, 1);
        if (!s) {
            s = G->gd.CreateDrawingSurface({(float)pw, (float)ph}, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                                           winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
        } else if (pw != w || ph != h) {
            winrt::check_hresult(s.as<ICompSurfaceInterop>()->Resize({pw, ph}));
        }
        w = pw;
        h = ph;
        auto in = s.as<ICompSurfaceInterop>();
        com_ptr<ID2D1DeviceContext> dc;
        POINT off{};
        winrt::check_hresult(in->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &off));
        dc->SetDpi(96, 96);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) * D2D1::Matrix3x2F::Translation((float)off.x, (float)off.y));
        dc->Clear(D2D1::ColorF(0, 0));
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        Canvas c{dc.get()};
        f(c);
        winrt::check_hresult(in->EndDraw());
    }
};

// Janela cujo conteúdo é composto por vidro (desfoque + cor) e uma superfície.
struct GlassWin {
    HWND hwnd{};
    int w = 0, h = 0;
    wucd::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr}, glass{nullptr};
    wuc::SpriteVisual back{nullptr}, tint{nullptr}, content{nullptr};
    wuc::CompositionRoundedRectangleGeometry geo{nullptr};
    Surface surf;

    void Attach(HWND wnd, bool topmost = true) {
        hwnd = wnd;
        BOOL on = TRUE;
        DwmSetWindowAttribute(hwnd, 17 /*DWMWA_USE_HOSTBACKDROPBRUSH*/, &on, sizeof on);
        auto& c = G->comp;
        winrt::check_hresult(c.as<ICompDesktopInterop>()->CreateDesktopWindowTarget(hwnd, topmost, winrt::put_abi(target)));
        root = c.CreateContainerVisual();
        glass = c.CreateContainerVisual();
        back = c.CreateSpriteVisual();
        tint = c.CreateSpriteVisual();
        content = c.CreateSpriteVisual();
        geo = c.CreateRoundedRectangleGeometry();
        back.Brush(c.CreateHostBackdropBrush());
        glass.Clip(c.CreateGeometricClip(geo));
        glass.Children().InsertAtTop(back);
        glass.Children().InsertAtTop(tint);
        root.Children().InsertAtTop(glass);
        root.Children().InsertAtTop(content);
        target.Root(root);
    }
    void SetTint(winrt::Windows::UI::Color c) { tint.Brush(G->comp.CreateColorBrush(c)); }
    void SetGlass(float x, float y, float gw, float gh, float r) {
        glass.Offset({x, y, 0});
        glass.Size({gw, gh});
        back.Size({gw, gh});
        tint.Size({gw, gh});
        geo.Size({gw, gh});
        geo.CornerRadius({r, r});
    }
    void Paint(int pw, int ph, const std::function<void(Canvas&)>& f, float scale = 0) {
        w = pw;
        h = ph;
        surf.Draw(pw, ph, scale > 0 ? scale : g_scale, f);
        content.Size({(float)pw, (float)ph});
        if (!content.Brush())  // a superfície é sempre a mesma: só o desenho muda
            content.Brush(G->comp.CreateSurfaceBrush(surf.s));
    }
    void Destroy() {
        if (target)
            target.Close();
        HWND h2 = hwnd;
        *this = GlassWin();
        if (h2)
            DestroyWindow(h2);
    }
};

static void OnGraphicsError(PCWSTR where, HRESULT hr) {
    Wh_Log(L"%s: %08X", where, hr);
    // Dispositivo de vídeo perdido (atualização de driver, troca de GPU etc.).
    if (g_ctl)
        SetTimer(g_ctl, TIMER_REBUILD, 1500, nullptr);
}

template <LRESULT (*Proc)(HWND, UINT, WPARAM, LPARAM)>
static LRESULT CALLBACK SafeProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    try {
        return Proc(h, m, w, l);
    } catch (const winrt::hresult_error& e) {
        OnGraphicsError(L"WndProc", e.code());
    } catch (...) {
        Wh_Log(L"Exceção na mensagem %u", m);
    }
    return DefWindowProcW(h, m, w, l);
}

static HWND MakeWindow(PCWSTR cls, WNDPROC proc, DWORD ex, DWORD style, RECT r, HWND owner = nullptr) {
    WNDCLASSEXW wc{sizeof wc};
    wc.lpfnWndProc = proc;
    wc.hInstance = g_inst;
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.style = CS_DBLCLKS;
    RegisterClassExW(&wc);
    return CreateWindowExW(ex, cls, L"", style, r.left, r.top, r.right - r.left, r.bottom - r.top, owner, nullptr, g_inst, nullptr);
}

constexpr DWORD kOverlayEx = WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;
