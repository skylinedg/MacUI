////////////////////////////////////////////////////////////////////////////////
// Vários monitores
//
// Há uma barra em cada tela e um Dock só, que vai para a tela em cuja borda de baixo o mouse
// parar. Menus, painéis e alertas abrem na tela onde a pessoa está agindo. Os widgets, a ilha
// e o indicador de volume ficam na principal: `g_mon` e `g_scale` são as medidas dela.

struct Screen {
    RECT mon{};
    float scale = 1;
    std::wstring name;  // o do Windows, para reconhecer a tela depois de remontar a interface
};

std::vector<Screen> g_screens(1);  // a primeira é a principal
Screen g_at;                       // onde a pessoa está agindo
std::map<std::wstring, HWND> g_covering;  // pelo nome da tela: o app em tela cheia nela
bool g_focusFull;                  // o app em foco está em tela cheia

static bool SameScreen(const Screen& a, const Screen& b) { return a.name == b.name; }

// A tela do ponto ou, fora de todas, a mais próxima.
static size_t ScreenIndexAt(POINT p) {
    size_t best = 0;
    long long nearest = -1;
    for (size_t i = 0; i < g_screens.size(); i++) {
        const RECT& r = g_screens[i].mon;
        const long long dx = p.x < r.left ? r.left - p.x : p.x >= r.right ? p.x - r.right + 1 : 0;
        const long long dy = p.y < r.top ? r.top - p.y : p.y >= r.bottom ? p.y - r.bottom + 1 : 0;
        if (nearest < 0 || dx * dx + dy * dy < nearest) {
            nearest = dx * dx + dy * dy;
            best = i;
        }
    }
    return best;
}

static const Screen& ScreenAt(POINT p) { return g_screens[ScreenIndexAt(p)]; }

static const Screen& MouseScreen() {
    POINT p{};
    return GetCursorPos(&p) ? ScreenAt(p) : g_screens[0];
}

static bool Covered(const Screen& s) { return g_covering.count(s.name) != 0; }

// Nada do que o MacUI desenha está à vista: dá para parar de ler o que só se mostra.
static bool AllCovered() {
    for (auto& s : g_screens)
        if (!Covered(s))
            return false;
    return true;
}

static BOOL CALLBACK AddScreen(HMONITOR m, HDC, LPRECT, LPARAM list) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    if (GetMonitorInfoW(m, &mi) && !(mi.dwFlags & MONITORINFOF_PRIMARY)) {
        UINT dpi = 96, dpiY = 96;
        if (FAILED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dpi, &dpiY)) || !dpi)
            dpi = 96;
        ((std::vector<Screen>*)list)->push_back({mi.rcMonitor, dpi / 96.f, mi.szDevice});
    }
    return TRUE;
}

// As telas ligadas agora, com a principal primeiro. `taskbar`: a barra de tarefas, que fica nela.
static std::vector<Screen> ListScreens(HWND taskbar) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    // O DPI do sistema não muda até o próximo logon: o da barra de tarefas é o de agora.
    const UINT dpi = taskbar ? GetDpiForWindow(taskbar) : GetDpiForSystem();
    std::vector<Screen> out{{mi.rcMonitor, dpi / 96.f, mi.szDevice}};
    EnumDisplayMonitors(nullptr, nullptr, AddScreen, (LPARAM)&out);
    return out;
}

// O Windows mudou a escala de uma tela sem mudar a resolução: a interface é refeita.
static void DpiChanged(const Screen& s, WPARAM w) {
    if (HIWORD(w) != (UINT)(s.scale * 96 + .5f))
        SetTimer(g_ctl, TIMER_REBUILD, 800, nullptr);
}
