////////////////////////////////////////////////////////////////////////////////
// Botões desenhados de fora, nos apps em que o mod não é carregado

enum { WM_HOST_STOP = WM_APP + 1, WM_HOST_SETTINGS };
enum { HOST_SCAN = 1, HOST_SOON, HOST_SETTLE };

HANDLE g_hostThread;
std::atomic<HWND> g_hostWnd;

static Frame* HostFrame(HWND h) {
    for (auto* f : g_frames)
        if (f->hwnd == h)
            return f;
    return nullptr;
}

static bool HostWants(HWND h) {
    if (!g_set.buttons || !g_set.appButtons || !IsWindow(h) || GetPropW(h, kFrameProp) || !IsCandidate(h))
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    return pid != GetCurrentProcessId() && !KeepsButtons(pid);
}

static void CALLBACK HostEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD);

std::map<DWORD, HWINEVENTHOOK> g_hostMoves;  // por thread dona de janelas atendidas

// Escuta o movimento só das janelas atendidas, pelo mesmo motivo de Ui::WatchMoves.
static void WatchHostMoves() {
    std::map<DWORD, DWORD> want;
    for (auto* f : g_frames) {
        DWORD pid = 0;
        if (DWORD tid = GetWindowThreadProcessId(f->hwnd, &pid))
            want[tid] = pid;
    }
    std::erase_if(g_hostMoves, [&](auto& i) { return !want.contains(i.first) && (UnhookWinEvent(i.second), true); });
    for (auto [tid, pid] : want)
        if (!g_hostMoves.contains(tid))
            if (auto k = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, HostEvent, pid, tid, WINEVENT_OUTOFCONTEXT))
                g_hostMoves[tid] = k;
}

static BOOL CALLBACK HostFound(HWND h, LPARAM) {
    if (IsWindowVisible(h) && !Ui::IsCloaked(h) && !HostFrame(h) && HostWants(h)) {
        auto* f = new Frame;
        f->hwnd = h;
        g_frames.push_back(f);
    }
    return TRUE;
}

static void HostScan() {
    for (size_t i = 0; i < g_frames.size();) {
        Frame* f = g_frames[i];
        if (HostWants(f->hwnd)) {
            i++;
            continue;
        }
        RemoveOverlay(*f);
        g_frames.erase(g_frames.begin() + (ptrdiff_t)i);
        delete f;
    }
    EnumWindows(HostFound, 0);
    WatchHostMoves();  // antes de Update: um movimento entre os dois não se perde
    for (auto* f : g_frames)
        Update(*f, false);
}

static void CALLBACK HostEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    HWND host = g_hostWnd;
    if (obj != OBJID_WINDOW || child != CHILDID_SELF || !h || !host)
        return;
    if (ev == EVENT_SYSTEM_FOREGROUND) {
        for (auto* f : g_frames)
            Update(*f, false);
        // A ordem das janelas pode terminar de mudar só depois do aviso.
        SetTimer(host, HOST_SETTLE, 40, nullptr);
    } else if (Frame* f = HostFrame(h)) {
        if (ev != EVENT_OBJECT_DESTROY) {
            Update(*f, false);
            return;
        }
    } else if (ev == EVENT_OBJECT_LOCATIONCHANGE || GetAncestor(h, GA_ROOT) != h || !IsCandidate(h)) {
        return;
    }
    SetTimer(host, HOST_SOON, 120, nullptr);
}

static LRESULT CALLBACK HostProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w == HOST_SETTLE) {
                KillTimer(h, w);
                for (auto* f : g_frames)
                    Update(*f, false);
                return 0;
            }
            if (w == HOST_SOON)
                KillTimer(h, w);
            HostScan();
            return 0;
        case WM_HOST_SETTINGS:
            LoadSettings();
            HostScan();
            return 0;
        case WM_HOST_STOP:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI HostThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    LoadSettings();
    WNDCLASSW wc{};
    wc.lpfnWndProc = OverlayProc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = g_inst;
    wc.lpszClassName = kOverlayClass;
    RegisterClassW(&wc);
    wc.lpfnWndProc = HostProc;
    wc.lpszClassName = L"MacUI.Host";
    RegisterClassW(&wc);
    HWND host = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, g_inst, nullptr);
    if (!host)
        return 1;
    g_hostWnd = host;
    const UINT fl = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, HostEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, HostEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, HostEvent, 0, 0, fl),

        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, HostEvent, 0, 0, fl),
    };
    SetTimer(host, HOST_SCAN, 1000, nullptr);
    HostScan();
    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0)
        DispatchMessageW(&m);
    g_hostWnd = nullptr;
    for (auto k : hooks)
        if (k)
            UnhookWinEvent(k);
    for (auto* f : g_frames) {
        RemoveOverlay(*f);
        delete f;
    }
    g_frames.clear();
    WatchHostMoves();  // sem janelas, solta todos
    return 0;
}

void StartHost() {
    g_host = true;
    g_hostThread = CreateThread(nullptr, 0, HostThread, nullptr, 0, nullptr);
}

void HostSettings() {
    if (HWND h = g_hostWnd)
        PostMessageW(h, WM_HOST_SETTINGS, 0, 0);
}

void StopHost() {
    if (!g_hostThread)
        return;
    for (int i = 0; i < 20 && !g_hostWnd && WaitForSingleObject(g_hostThread, 0) == WAIT_TIMEOUT; i++)
        Sleep(50);
    if (HWND h = g_hostWnd)
        PostMessageW(h, WM_HOST_STOP, 0, 0);
    WaitForSingleObject(g_hostThread, 3000);
    CloseHandle(g_hostThread);
    g_hostThread = nullptr;
}
