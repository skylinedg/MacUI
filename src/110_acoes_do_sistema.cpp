////////////////////////////////////////////////////////////////////////////////
// Ações do sistema

static void SendChord(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    auto add = [&](WORD k, bool up) {
        INPUT i{INPUT_KEYBOARD};
        i.ki.wVk = k;
        i.ki.wScan = (WORD)MapVirtualKeyW(k, MAPVK_VK_TO_VSC);
        bool ext = k == VK_LWIN || k == VK_LEFT || k == VK_RIGHT || k == VK_UP || k == VK_DOWN || k == VK_DELETE;
        i.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (ext ? KEYEVENTF_EXTENDEDKEY : 0);
        in.push_back(i);
    };
    for (WORD k : keys)
        add(k, false);
    for (auto it = keys.end(); it != keys.begin();)
        add(*--it, true);
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

// O windhawk.exe, onde a interface roda, é de 32 bits. Dali, um atalho com %ProgramFiles%
// (o do Office, por exemplo) aponta para "Program Files (x86)" e não abre. Em um Windows de
// 64 bits, quem abre é o Explorador, como no Iniciar do próprio Windows.
static bool g_wow64 = [] {
    BOOL w = FALSE;
    return IsWow64Process(GetCurrentProcess(), &w) && w;
}();

static bool ExplorerOpen(const std::wstring& what, const std::wstring& args, const std::wstring& verb) {
    com_ptr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(windows.put()))))
        return false;
    VARIANT where{}, none{};
    where.vt = VT_I4;
    where.lVal = CSIDL_DESKTOP;
    long hwnd = 0;
    com_ptr<IDispatch> desktop, background, application;
    if (windows->FindWindowSW(&where, &none, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, desktop.put()) != S_OK || !desktop)
        return false;
    com_ptr<IServiceProvider> services;
    com_ptr<IShellBrowser> browser;
    com_ptr<IShellView> view;
    com_ptr<IShellFolderViewDual> folder;
    com_ptr<IShellDispatch2> shell;
    if (FAILED(desktop->QueryInterface(IID_PPV_ARGS(services.put()))) ||
        FAILED(services->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(browser.put()))) ||
        FAILED(browser->QueryActiveShellView(view.put())) ||
        FAILED(view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(background.put()))) ||
        FAILED(background->QueryInterface(IID_PPV_ARGS(folder.put()))) || FAILED(folder->get_Application(application.put())) ||
        !application || FAILED(application->QueryInterface(IID_PPV_ARGS(shell.put()))))
        return false;
    CoAllowSetForegroundWindow(shell.get(), nullptr);  // o app aberto vem para a frente
    auto text = [](const std::wstring& s) {
        VARIANT v{};
        if (!s.empty()) {
            v.vt = VT_BSTR;
            v.bstrVal = SysAllocString(s.c_str());
        }
        return v;
    };
    VARIANT a = text(args), dir{}, operation = text(verb), show{};
    show.vt = VT_I4;
    show.lVal = SW_SHOWNORMAL;
    BSTR file = SysAllocString(what.c_str());
    const HRESULT hr = shell->ShellExecute(file, a, dir, operation, show);
    SysFreeString(file);
    VariantClear(&a);
    VariantClear(&operation);
    return hr == S_OK;
}

static bool (*g_explorerOpen)(const std::wstring&, const std::wstring&, const std::wstring&) = ExplorerOpen;

static void Open(const std::wstring& what, PCWSTR args = nullptr, PCWSTR verb = nullptr) {
    // Em uma thread própria, porque o shell pode demorar ou exibir diálogos.
    std::thread([what, a = std::wstring(args ? args : L""), v = std::wstring(verb ? verb : L"")] {
        ComThread com;
        if (g_wow64 && g_explorerOpen(what, a, v))
            return;
        // Sem o Explorador (reiniciando, por exemplo), ou em um Windows de 32 bits.
        SHELLEXECUTEINFOW x{sizeof x};
        x.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
        x.lpFile = what.c_str();
        x.lpParameters = a.empty() ? nullptr : a.c_str();
        x.lpVerb = v.empty() ? nullptr : v.c_str();
        x.nShow = SW_SHOWNORMAL;
        if (!ShellExecuteExW(&x))
            Wh_Log(L"ShellExecuteEx falhou (%u): %s", GetLastError(), what.c_str());
    }).detach();
}

static bool EnablePrivilege(PCWSTR name) {
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok))
        return false;
    TOKEN_PRIVILEGES tp{1};
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    bool ok = LookupPrivilegeValueW(nullptr, name, &tp.Privileges[0].Luid) &&
              AdjustTokenPrivileges(tok, FALSE, &tp, 0, nullptr, nullptr) && GetLastError() == ERROR_SUCCESS;
    CloseHandle(tok);
    return ok;
}

static void PowerOff(UINT how) {
    std::thread([how] {
        // Sem EWX_FORCE: os apps ainda podem pedir para salvar documentos.
        if (EnablePrivilege(SE_SHUTDOWN_NAME))
            ExitWindowsEx(how, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
    }).detach();
}

static void Suspend() {
    std::thread([] {
        EnablePrivilege(SE_SHUTDOWN_NAME);
        SetSuspendState(FALSE, FALSE, FALSE);
    }).detach();
}

static void ConfirmPower(bool restart);
static void ConfirmSignOut();

static HWND TaskbarWindow() {
    return FindWindowW(L"Shell_TrayWnd", nullptr);
}

static void ShowTaskbars(bool show) {
    if (HWND t = TaskbarWindow())
        ShowWindowAsync(t, show ? SW_SHOWNA : SW_HIDE);
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"Shell_SecondaryTrayWnd", nullptr));)
        ShowWindowAsync(h, show ? SW_SHOWNA : SW_HIDE);
}

static UINT TaskbarState() {
    APPBARDATA d{sizeof d};
    return (UINT)SHAppBarMessage(ABM_GETSTATE, &d);
}

static void SetTaskbarState(UINT st) {
    APPBARDATA d{sizeof d};
    d.hWnd = TaskbarWindow();
    d.lParam = st;
    SHAppBarMessage(ABM_SETSTATE, &d);
}

static bool TaskbarHiddenByUs() {
    return S.hideTaskbar && !g_showTaskbar;
}

// O Explorer reexibe a barra algumas vezes logo após entrar no modo de ocultação
// automática. Esta thread evita que ela pisque enquanto a interface é criada.
static void GuardTaskbar() {
    std::thread([] {
        for (int i = 0; i < 500; i++) {
            {
                std::lock_guard lock(g_taskbarLock);
                if (g_stopping || !TaskbarHiddenByUs())
                    return;
                if (HWND t = TaskbarWindow(); t && IsWindowVisible(t))
                    ShowTaskbars(false);
            }
            Sleep(5);
        }
    }).detach();
}

int g_taskbarState = -1;

// Os valores originais ficam no armazenamento do mod. Se o processo morrer sem
// restaurar, a próxima execução ainda sabe para onde voltar.
static void ApplySystemChanges() {
    if (S.hideTaskbar && !g_appsPending) {  // na partida, só quando o Dock puder entrar
        if (!Wh_GetIntValue(L"savedTaskbar", 0)) {
            Wh_SetIntValue(L"taskbarState", (int)TaskbarState());
            Wh_SetIntValue(L"savedTaskbar", 1);
        }
        g_taskbarState = Wh_GetIntValue(L"taskbarState", 0);
        SetTaskbarState(g_showTaskbar ? ABS_ALWAYSONTOP : ABS_AUTOHIDE);
        ShowTaskbars(g_showTaskbar);
        GuardTaskbar();
    }
}

static void BroadcastTheme() {
    // Espera a resposta de cada janela, então pode demorar.
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG | SMTO_NOTIMEOUTIFNOTHUNG, 200, nullptr);
}

static void SetThemeValues(DWORD apps, DWORD sys) {
    RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, L"AppsUseLightTheme", REG_DWORD, &apps, 4);
    RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, L"SystemUsesLightTheme", REG_DWORD, &sys, 4);
}

std::mutex g_lookLock;

// Além do armazenamento do mod, que o Windhawk pode apagar ao remover o mod.
struct {
    int theme = -1;  // apps | sistema << 1
    std::wstring wallpaper;
    bool hasWallpaper = false;
} g_saved;

static std::wstring BloomPath(bool dark) {
    WCHAR win[MAX_PATH];
    GetWindowsDirectoryW(win, MAX_PATH);
    return std::wstring(win) + (dark ? L"\\Web\\Wallpaper\\Windows\\img19.jpg" : L"\\Web\\Wallpaper\\Windows\\img0.jpg");
}

static int DayKey(const SYSTEMTIME& t) { return t.wYear * 10000 + t.wMonth * 100 + t.wDay; }

// Nascer e pôr do sol de hoje, em minutos do dia, como o serviço de clima informou por último
// para a cidade das opções: "data nascer pôr;…=cidade". Só com o widget de clima ligado.
static bool SunToday(const SYSTEMTIME& t, int& rise, int& set) {
    if (!S.weather)
        return false;
    WCHAR b[512]{};
    Wh_GetStringValue(L"sunTimes", b, 512);
    std::wstring s = b;
    size_t eq = s.find(L'=');
    if (eq == s.npos || s.substr(eq + 1) != S.city)
        return false;
    for (size_t i = 0; i < eq; i = std::min(s.find(L';', i), eq) + 1) {
        int day = 0, from = 0, to = 0;
        if (swscanf(s.c_str() + i, L"%d %d %d", &day, &from, &to) == 3 && day == DayKey(t) && from >= 0 && from < 1440 && to > from && to <= 2880) {
            rise = from;
            set = to;
            return true;
        }
    }
    return false;
}

// Sem a informação do sol, o dia vai das 6h às 18h.
static bool DayTime() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    int now = t.wHour * 60 + t.wMinute, rise = 6 * 60, set = 18 * 60;
    SunToday(t, rise, set);
    return now >= rise && now < set;
}

// -1 quando o mod deve apenas acompanhar o Windows.
static int WantedDark() {
    if (S.appearance == L"dark")
        return 1;
    if (S.appearance == L"light")
        return 0;
    return S.appearance == L"schedule" ? !DayTime() : -1;
}

static void ApplyLookWorker(int dark, std::wstring wp) {
    std::lock_guard lock(g_lookLock);
    // Com um tema de contraste, o modo e o papel de parede são os dele: nada é trocado.
    if (g_stopping || ContrastOn())
        return;
    bool changed = false;
    if (dark >= 0) {
        DWORD a = !AppsDark(), s = !SystemDark();
        if (!Wh_GetIntValue(L"savedTheme", 0)) {
            Wh_SetIntValue(L"themeApps", (int)a);
            Wh_SetIntValue(L"themeSystem", (int)s);
            Wh_SetIntValue(L"savedTheme", 1);
        }
        g_saved.theme = Wh_GetIntValue(L"themeApps", (int)a) | Wh_GetIntValue(L"themeSystem", (int)s) << 1;
        if ((int)a == dark || (int)s == dark) {
            SetThemeValues(!dark, !dark);
            changed = true;
        }
    }
    if (wp == L"bloom")
        wp = BloomPath(SystemDark());
    // Apresentação de slides, cor sólida e Spotlight (tipo != 0) não são tocados.
    bool picture = RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Wallpapers", L"BackgroundType", 0) == 0;
    if (!wp.empty() && picture && PathFileExistsW(wp.c_str())) {
        WCHAR cur[MAX_PATH]{};
        SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, cur, 0);
        if (!Wh_GetIntValue(L"savedWallpaper", 0)) {
            Wh_SetStringValue(L"wallpaper", cur);
            Wh_SetIntValue(L"savedWallpaper", 1);
        }
        if (!g_saved.hasWallpaper) {
            WCHAR old[MAX_PATH]{};
            Wh_GetStringValue(L"wallpaper", old, MAX_PATH);
            g_saved.wallpaper = old;
            g_saved.hasWallpaper = true;
        }
        if (_wcsicmp(cur, wp.c_str()))
            // Sem SPIF_SENDCHANGE: o aviso faria todos os apps se redesenharem outra vez.
            SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, (void*)wp.c_str(), SPIF_UPDATEINIFILE);
    }
    if (changed)
        BroadcastTheme();
}

static void ApplyLook() {
    std::thread(ApplyLookWorker, WantedDark(), S.wallpaper).detach();
}

static void ApplyTheme();

// Alterna o tema do Windows inteiro, a pedido do usuário.
static void ToggleDark() {
    bool dark = !SystemDark();
    SetThemeValues(!dark, !dark);
    ApplyTheme();  // a nossa interface muda na hora; os apps e o papel de parede, em seguida
    std::thread([wp = S.wallpaper] {
        BroadcastTheme();
        ApplyLookWorker(-1, wp);
    }).detach();
}

static void RestoreTaskbar() {
    if (g_taskbarState >= 0 || Wh_GetIntValue(L"savedTaskbar", 0)) {
        SetTaskbarState((UINT)(g_taskbarState >= 0 ? g_taskbarState : Wh_GetIntValue(L"taskbarState", 0)));
        g_taskbarState = -1;
        ShowTaskbars(true);
        Wh_SetIntValue(L"savedTaskbar", 0);
    }
}

static void RestoreLook() {
    std::lock_guard lock(g_lookLock);
    bool theme = g_saved.theme >= 0 || Wh_GetIntValue(L"savedTheme", 0);
    if (theme) {
        int v = g_saved.theme >= 0 ? g_saved.theme : Wh_GetIntValue(L"themeApps", 1) | Wh_GetIntValue(L"themeSystem", 1) << 1;
        SetThemeValues(v & 1, v >> 1 & 1);
        Wh_SetIntValue(L"savedTheme", 0);
        g_saved.theme = -1;
    }
    if (g_saved.hasWallpaper || Wh_GetIntValue(L"savedWallpaper", 0)) {
        WCHAR old[MAX_PATH]{};
        if (g_saved.hasWallpaper)
            wcscpy_s(old, g_saved.wallpaper.c_str());
        else
            Wh_GetStringValue(L"wallpaper", old, MAX_PATH);
        SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, old, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
        Wh_SetIntValue(L"savedWallpaper", 0);
        g_saved.hasWallpaper = false;
    }
    // Por último: neste ponto, tudo já foi gravado.
    if (theme)
        BroadcastTheme();
}

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS*) {
    RestoreTaskbar();
    return EXCEPTION_CONTINUE_SEARCH;
}
