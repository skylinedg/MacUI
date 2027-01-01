////////////////////////////////////////////////////////////////////////////////
// Teclado: tecla Windows, Win+S, Win+A e volume

enum { KEY_START, KEY_SEARCH, KEY_CONTROL, KEY_MUTE, KEY_VOLUP, KEY_VOLDOWN };
constexpr ULONG_PTR kKeyTag = 0x4D414355;
DWORD g_keyThread;

static void OnHotkey(int k) {
    // Pelo teclado, o Iniciar, a busca e a Central abrem na tela do mouse.
    if (k == KEY_START || k == KEY_SEARCH || k == KEY_CONTROL)
        g_at = MouseScreen();
    switch (k) {
        case KEY_START:
            ToggleStart(false);
            break;
        case KEY_SEARCH:
            ToggleStart(true);
            break;
        case KEY_CONTROL:
            ToggleControl(PAGE_MAIN, B_CONTROL);
            break;
        case KEY_MUTE:
            VolumeKey(0);
            break;
        case KEY_VOLUP:
            VolumeKey(1);
            break;
        case KEY_VOLDOWN:
            VolumeKey(-1);
            break;
    }
}

// Ao bloquear a tela, a tecla Windows é solta fora do alcance do gancho.
std::atomic<bool> g_desktopSwitched;

static void CALLBACK DesktopSwitched(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    g_desktopSwitched = true;
}

static LRESULT CALLBACK KeyHook(int code, WPARAM w, LPARAM l) {
    static bool win, combo, swallowed;
    auto* k = (KBDLLHOOKSTRUCT*)l;
    if (code != HC_ACTION || k->dwExtraInfo == kKeyTag)
        return CallNextHookEx(nullptr, code, w, l);
    DWORD vk = k->vkCode;
    bool down = w == WM_KEYDOWN || w == WM_SYSKEYDOWN;
    auto held = [](int v) { return GetAsyncKeyState(v) < 0; };
    auto post = [](int what) { PostMessageW(g_ctl, WM_APP_HOTKEY, (WPARAM)what, 0); };
    bool isWin = vk == VK_LWIN || vk == VK_RWIN;
    // Uma soltura perdida deixaria a tecla Windows "presa" até o próximo toque.
    if (g_desktopSwitched.exchange(false) || (win && (down || !isWin) && !held(VK_LWIN) && !held(VK_RWIN)))
        win = combo = swallowed = false;
    if (isWin) {
        if (down && !win) {
            win = true;
            swallowed = false;
            combo = held(VK_CONTROL) || held(VK_MENU) || held(VK_SHIFT);
        } else if (!down && win) {
            win = false;
            bool solo = !combo && !swallowed && S.startMenu && !g_focusFull;
            if (solo || swallowed) {
                // Uma tecla neutra antes de soltar impede o Iniciar original.
                INPUT in[3]{};
                for (auto& i : in) {
                    i.type = INPUT_KEYBOARD;
                    i.ki.wVk = 0xE8;
                    i.ki.dwExtraInfo = kKeyTag;
                }
                in[1].ki.dwFlags = KEYEVENTF_KEYUP;
                in[2].ki.wVk = (WORD)vk;
                in[2].ki.dwFlags = KEYEVENTF_KEYUP | KEYEVENTF_EXTENDEDKEY;
                SendInput(3, in, sizeof(INPUT));
                if (solo)
                    post(KEY_START);
                return 1;
            }
        }
    } else if (down && win) {
        bool plain = !combo && !held(VK_CONTROL) && !held(VK_MENU) && !held(VK_SHIFT);
        if (plain && ((vk == 'S' && S.startMenu) || vk == 'A')) {
            swallowed = true;
            post(vk == 'S' ? KEY_SEARCH : KEY_CONTROL);
            return 1;
        }
        combo = true;
    } else if (down && vk == VK_ESCAPE && S.startMenu && held(VK_CONTROL) && !held(VK_SHIFT) && !held(VK_MENU)) {
        post(KEY_START);
        return 1;
    } else if (S.osd && !g_fullscreen && !g_focusFull && (vk == VK_VOLUME_MUTE || vk == VK_VOLUME_UP || vk == VK_VOLUME_DOWN)) {
        if (down)
            post(vk == VK_VOLUME_MUTE ? KEY_MUTE : vk == VK_VOLUME_UP ? KEY_VOLUP : KEY_VOLDOWN);
        return 1;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static DWORD WINAPI KeyThread(void*) {
    HHOOK h = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, g_inst, 0);
    HWINEVENTHOOK desk = SetWinEventHook(EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH, nullptr, DesktopSwitched, 0, 0, WINEVENT_OUTOFCONTEXT);
    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0)
        DispatchMessageW(&m);
    if (desk)
        UnhookWinEvent(desk);
    UnhookWindowsHookEx(h);
    return 0;
}

static void StartKeyboardHook() {
    // Em uma thread só para isso, para nunca atrasar a digitação.
    CloseHandle(CreateThread(nullptr, 0, KeyThread, nullptr, 0, &g_keyThread));
}

static void StopKeyboardHook() {
    PostThreadMessageW(g_keyThread, WM_QUIT, 0, 0);
}
