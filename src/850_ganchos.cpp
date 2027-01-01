////////////////////////////////////////////////////////////////////////////////
// Ganchos

// Em x64, todos os parâmetros têm o tamanho de um ponteiro, e os excedentes cobrem
// variações entre versões do Windows. Em x86, a quantidade exata sai do próprio código
// da função ("ret n"); se ela não for reconhecida, usa a API pública, que não alcança as
// caixas de diálogo.
#ifdef _WIN64
using A = ULONG_PTR;
using NtUserCreateWindowEx_t = HWND(WINAPI*)(A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A);
NtUserCreateWindowEx_t NtUserCreateWindowEx_Original;
HWND WINAPI NtUserCreateWindowEx_Hook(A a, A b, A c, A d, A e, A f, A g, A h, A i, A j, A k, A l, A m, A n, A o, A p, A q, A r, A s, A t) {
    HWND wnd = NtUserCreateWindowEx_Original(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t);
    if (wnd) {
        DWORD err = GetLastError();
        Attach(wnd);
        SetLastError(err);
    }
    return wnd;
}
#else
template <class T>
struct NtCreate;
template <size_t... I>
struct NtCreate<std::index_sequence<I...>> {
    template <size_t>
    using A = ULONG_PTR;
    static inline HWND(WINAPI* original)(A<I>...);
    static HWND WINAPI Hook(A<I>... a) {
        HWND wnd = original(a...);
        if (wnd) {
            DWORD err = GetLastError();
            Attach(wnd);
            SetLastError(err);
        }
        return wnd;
    }
};
template <size_t N>
static bool HookNtCreate(void* f, size_t n) {
    if constexpr (N < 14) {
        return false;
    } else {
        using T = NtCreate<std::make_index_sequence<N>>;
        return n == N ? WindhawkUtils::SetFunctionHook((decltype(T::original))f, T::Hook, &T::original) : HookNtCreate<N - 1>(f, n);
    }
}
// mov eax, n; mov edx, chamada; call edx; ret n
static bool HookNtCreate() {
    HMODULE win32u = GetModuleHandleW(L"win32u.dll");
    auto* p = win32u ? (const BYTE*)GetProcAddress(win32u, "NtUserCreateWindowEx") : nullptr;
    if (!p || p[0] != 0xB8 || p[5] != 0xBA || p[10] != 0xFF || p[11] != 0xD2 || p[12] != 0xC2)
        return false;
    return HookNtCreate<22>((void*)p, (size_t)(p[13] | p[14] << 8) / 4);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
using CreateWindowExA_t = decltype(&CreateWindowExA);
CreateWindowExW_t CreateWindowExW_Original;
CreateWindowExA_t CreateWindowExA_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR c, LPCWSTR n, DWORD st, int x, int y, int w, int h, HWND p, HMENU m, HINSTANCE i, LPVOID l) {
    HWND wnd = CreateWindowExW_Original(ex, c, n, st, x, y, w, h, p, m, i, l);
    if (wnd) {
        DWORD err = GetLastError();
        Attach(wnd);
        SetLastError(err);
    }
    return wnd;
}
HWND WINAPI CreateWindowExA_Hook(DWORD ex, LPCSTR c, LPCSTR n, DWORD st, int x, int y, int w, int h, HWND p, HMENU m, HINSTANCE i, LPVOID l) {
    HWND wnd = CreateWindowExA_Original(ex, c, n, st, x, y, w, h, p, m, i, l);
    if (wnd) {
        DWORD err = GetLastError();
        Attach(wnd);
        SetLastError(err);
    }
    return wnd;
}
#endif

static BOOL CALLBACK EnumExisting(HWND h, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId())
        Attach(h);
    return TRUE;
}

static BOOL Init() {
    HMODULE user = GetModuleHandleW(L"user32.dll");
    if (!user)  // processo sem interface gráfica
        return FALSE;
    LoadSettings();
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (PCWSTR)&EnumExisting, &g_inst);
    g_msgDetach = RegisterWindowMessageW(L"MacUI.Windows.Detach");
    g_msgUpdate = RegisterWindowMessageW(L"MacUI.Windows.Update");
    if (!g_msgDetach || !g_msgUpdate)
        return FALSE;
    WNDCLASSW wc{};
    wc.lpfnWndProc = OverlayProc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = g_inst;
    wc.lpszClassName = kOverlayClass;
    RegisterClassW(&wc);
#ifdef _WIN64
    if (HMODULE win32u = GetModuleHandleW(L"win32u.dll"))
        if (auto f = (NtUserCreateWindowEx_t)GetProcAddress(win32u, "NtUserCreateWindowEx"))
            WindhawkUtils::SetFunctionHook(f, NtUserCreateWindowEx_Hook, &NtUserCreateWindowEx_Original);
#else
    if (!HookNtCreate()) {
        WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
        WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &CreateWindowExA_Original);
    }
#endif
    WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook, &TrackPopupMenuEx_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenu_Hook, &TrackPopupMenu_Original);
    FinderInit();
    return TRUE;
}

static std::vector<HWND> Windows() {
    std::lock_guard g(g_lock);
    std::vector<HWND> v;
    for (auto* f : g_frames)
        v.push_back(f->hwnd);
    return v;
}

static void AfterInit() {
    EnumWindows(EnumExisting, 0);
    for (HWND h : Windows())
        PostMessageW(h, g_msgUpdate, 0, 0);
}

static void SettingsChanged() {
    LoadSettings();
    for (HWND h : Windows())
        PostMessageW(h, g_msgUpdate, 0, 0);
}

static void Uninit() {
    {
        // Um menu aberto depende deste módulo para ser desenhado: fecha antes.
        std::lock_guard l(g_menuLock);
        for (auto* p : g_popups)
            PostMessageW(p->window, 0x1E6 /*MN_CANCELMENUS*/, 0, 0);
    }
    g_unloading = true;
    for (HWND h : Windows()) {
        PostMessageW(h, WM_CANCELMODE, 0, 0);
        // A sobreposição só pode ser destruída pela thread que a criou.
        DWORD_PTR r;
        SendMessageTimeoutW(h, g_msgDetach, 0, 0, SMTO_ABORTIFHUNG, 3000, &r);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, FrameProc);
    }
    if (g_isExplorer)
        LookShutdown();
    for (int i = 0; i < 40 && g_depth; i++)
        Sleep(25);
    if (g_depth) {
        // Uma janela modal ainda está dentro de uma chamada que passou por aqui.
        // Mantém o código na memória até o app fechar, em vez de derrubá-lo.
        HMODULE m;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (PCWSTR)&EnumExisting, &m);
        return;
    }
    {
        std::lock_guard g(g_lock);
        for (auto* f : g_frames) {
            delete f->finder;
            delete f;
        }
        g_frames.clear();
    }
    UnregisterClassW(kOverlayClass, g_inst);
    if (g_isExplorer) {
        UnregisterClassW(kFinderClass, g_inst);
        std::lock_guard l(g_drawLock);
        G.reset();
    }
}

}  // namespace Win

#define Wh_ModInit ToolMod_ModInit
#define Wh_ModAfterInit ToolMod_ModAfterInit
#define Wh_ModSettingsChanged ToolMod_ModSettingsChanged
#define Wh_ModUninit ToolMod_ModUninit
