////////////////////////////////////////////////////////////////////////////////
// Cantos ativos: levar o mouse a um canto de uma tela faz uma ação. Vêm desligados.
//
// Nos cantos de cima quem percebe o mouse é a barra, que já está lá; nos de baixo, e onde não
// há barra, uma janela invisível de poucos pixels. Com o mouse longe dos cantos, nada roda.

constexpr UINT kCornerMs = 200;      // quanto o mouse espera no canto, para não agir de passagem
constexpr UINT kCornerOutMs = 500;  // depois de agir, de quanto em quanto se vê se ele saiu

struct CornerWin {
    HWND hwnd;
    Screen at;
    int corner;
};
std::vector<CornerWin> g_cornerWins;

// O canto em que o mouse está. Depois de agir, ele só volta a valer quando o mouse sair dali:
// senão, o que a ação abre ou o desbloqueio da tela disparariam de novo.
struct {
    bool waiting = false, done = false;
    int corner = 0;
    Screen at;
} g_corner;

static int CornerSide(const Screen& s) { return (int)(2 * s.scale + .5f); }

static RECT CornerRect(const Screen& s, int corner) {
    const int n = CornerSide(s);
    const LONG x = corner & 1 ? s.mon.right - n : s.mon.left, y = corner & 2 ? s.mon.bottom - n : s.mon.top;
    return {x, y, x + n, y + n};
}

static bool InCorner(const Screen& s, int corner) {
    POINT p{};
    const RECT r = CornerRect(s, corner);
    return GetCursorPos(&p) && PtInRect(&r, p);
}

// Há quanto tempo olhar de novo. Na tela bloqueada o Windows não diz onde o mouse está, e o
// canto continua valendo até ele dizer.
static void CornerTimerArm(UINT ms) { SetTimer(g_ctl, TIMER_CORNER, ms, nullptr); }

static void CornerLeft() {
    if (g_corner.waiting) {
        g_corner.waiting = false;
        KillTimer(g_ctl, TIMER_CORNER);
    } else if (g_corner.done && !InCorner(g_corner.at, g_corner.corner)) {
        g_corner.done = false;
        KillTimer(g_ctl, TIMER_CORNER);
    }
}

static void CornerEnter(const Screen& s, int corner) {
    if (S.corner[corner].empty())
        return;
    if (g_corner.done) {
        if (InCorner(g_corner.at, g_corner.corner))
            return;  // ainda não saiu de onde agiu
        g_corner.done = false;
    } else if (g_corner.waiting && g_corner.corner == corner && SameScreen(g_corner.at, s)) {
        return;
    }
    g_corner = {true, false, corner, s};
    CornerTimerArm(kCornerMs);
}

static void RunCorner() {
    g_corner.waiting = false;
    g_corner.done = true;
    CornerTimerArm(kCornerOutMs);
    const std::wstring what = S.corner[g_corner.corner];
    g_at = g_corner.at;
    ClosePopup();
    if (what == L"start" || what == L"search") {
        ToggleStart(what == L"search");
    } else if (what == L"control") {
        ToggleControl(PAGE_MAIN, B_CONTROL);
    } else if (what == L"notifications") {
        SendChord({VK_LWIN, 'N'});
    } else if (what == L"desktop") {
        SendChord({VK_LWIN, 'D'});
    } else if (what == L"taskview") {
        SendChord({VK_LWIN, VK_TAB});
    } else if (what == L"lock") {
        CloseControl();
        CloseStart();
        LockWorkStation();
    }
}

static void CornerTimer() {
    if (g_corner.done) {
        POINT p{};
        const RECT r = CornerRect(g_corner.at, g_corner.corner);
        if (GetCursorPos(&p) && !PtInRect(&r, p)) {
            g_corner.done = false;
            KillTimer(g_ctl, TIMER_CORNER);
        }
        return;
    }
    KillTimer(g_ctl, TIMER_CORNER);
    if (!g_corner.waiting)
        return;
    g_corner.waiting = false;
    // Com um botão apertado, a pessoa está arrastando outra coisa para lá.
    if (!g_locked && !g_drag.on && !Covered(g_corner.at) && GetAsyncKeyState(VK_LBUTTON) >= 0 && GetAsyncKeyState(VK_RBUTTON) >= 0 &&
        InCorner(g_corner.at, g_corner.corner))
        RunCorner();
}

// A barra avisa onde o mouse está, em pixels dela, que começa no canto da tela.
static void BarCorner(const Screen& s, POINT p) {
    const int n = CornerSide(s), w = s.mon.right - s.mon.left;
    if (p.y < n && (p.x < n || p.x >= w - n))
        CornerEnter(s, p.x < n ? 0 : 1);
    else
        CornerLeft();
}

// Um clique na barra é para o que está ali: o canto não age.
static void CornerClick() {
    if (g_corner.waiting) {
        g_corner.waiting = false;
        g_corner.done = true;
        CornerTimerArm(kCornerOutMs);
    }
}

static LRESULT CornerProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    const CornerWin* c = nullptr;
    for (auto& i : g_cornerWins)
        if (i.hwnd == h)
            c = &i;
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (c) {
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                CornerEnter(c->at, c->corner);
            }
            return 0;
        case WM_MOUSELEAVE:
            CornerLeft();
            return 0;
        case WM_LBUTTONUP:  // um clique no canto não espera
            if (c && !S.corner[c->corner].empty() && !(g_corner.done && InCorner(g_corner.at, g_corner.corner))) {
                g_corner = {false, false, c->corner, c->at};
                RunCorner();
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// Somem sob um app em tela cheia, e voltam para cima do que o Windows trouxe para a frente.
static void ShowCorners() {
    for (auto& c : g_cornerWins) {
        ShowWindow(c.hwnd, Covered(c.at) ? SW_HIDE : SW_SHOWNOACTIVATE);
        SetWindowPos(c.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

// Depois das barras: onde há uma, os cantos de cima são dela.
static void CreateCorners() {
    for (auto& s : g_screens)
        for (int i = 0; i < 4; i++) {
            if (S.corner[i].empty() || (i < 2 && BarOn(s)))
                continue;
            HWND h = MakeWindow(L"MacUI.Corner", SafeProc<CornerProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, CornerRect(s, i));
            SetLayeredWindowAttributes(h, 0, 1, LWA_ALPHA);  // invisível, mas ainda recebe o mouse
            g_cornerWins.push_back({h, s, i});
        }
    ShowCorners();
}

static void DestroyCorners() {
    if (g_ctl)
        KillTimer(g_ctl, TIMER_CORNER);
    for (auto& c : g_cornerWins)
        DestroyWindow(c.hwnd);
    g_cornerWins.clear();
    g_corner.waiting = false;  // o que já agiu continua esperando o mouse sair
}
