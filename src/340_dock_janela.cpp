// As partes do Dock cuja cor depende do modo claro ou escuro.
static void PaintDockFrame() {
    float rad = IconPx() * .46f;
    int bw = (int)(rad * 2 + 8), bh = (int)DockHeight(), dp = (int)ceilf(5 * D.at.scale);
    D.borderSurf.Draw(bw, bh, 1, [&](Canvas& cv) {
        float o = D.at.scale * .5f;
        const D2D1_ROUNDED_RECT edge{{o, o, bw - o, bh - o}, rad - o, rad - o};
        if (g_hc.on)
            return cv.dc->DrawRoundedRectangle(edge, cv.Brush(T.edge).get(), D.at.scale);
        auto g = cv.Gradient({0, 0}, {0, (float)bh}, {{0, C(0xFFFFFF, T.dark ? .35f : .65f)}, {.5f, C(0xFFFFFF, .2f)}, {1, C(0xFFFFFF, .35f)}});
        cv.dc->DrawRoundedRectangle(edge, g.get(), D.at.scale);
    });
    D.dotSurf.Draw(dp, dp, 1, [&](Canvas& cv) { cv.Dot(dp / 2.f, dp / 2.f, 2.1f * D.at.scale, Ink(T.dark ? C(0xFFFFFF, .85f) : C(0x0B1B33, .75f))); });
    float m = 40 * D.at.scale, H = DockHeight();
    D.shadowSurf.Draw((int)(bw + m * 2), (int)(H + m * 2), 1, [&](Canvas& cv) {
        for (int i = 14; i >= 0 && !g_hc.on; i--) {
            float e = i * 2.f * D.at.scale;
            cv.Fill({m - e, m - e + 6 * D.at.scale, m + bw + e, m + H + e + 4 * D.at.scale}, rad + e, C(0x04142E, .011f));
        }
    });
}

// Onde a borda e a sombra podem ser esticadas depende do tamanho dos cantos.
static void SetDockInsets() {
    float rad = IconPx() * .46f, m = 40 * D.at.scale;
    auto set = [](const wuc::SpriteVisual& v, float side, float top) {
        if (auto n = v.Brush().try_as<wuc::CompositionNineGridBrush>()) {
            n.LeftInset(side + 2);
            n.RightInset(side + 2);
            n.TopInset(top);
            n.BottomInset(top);
        }
    };
    set(D.border, rad, rad);
    set(D.shadow, m + rad, m + rad);
}

// Com muitos apps, os ícones diminuem até o Dock caber, sobrando lugar para a ampliação.
static float DockFit() {
    float icons = 0, seps = 0;
    for (auto& i : D.items)
        (i->kind == Kind::Sep ? seps : icons)++;
    float full = S.iconSize * D.at.scale, n = icons + seps;
    float units = icons + .35f * std::max(n - 1, 0.f) + .6f + (S.magnification / 100.f - 1) * 2.2f;
    float room = D.W - 2 * DockMargin() - seps * 2 * D.at.scale;
    return full > 0 && units > 0 ? std::clamp(room / (units * full), std::min(1.f, 16 * D.at.scale / full), 1.f) : 1.f;
}

// Com mais de um monitor, o Dock vai para a tela em cuja borda de baixo o mouse parar. As
// outras telas têm uma beirada sensível, da largura dele.
struct DockEdge {
    HWND hwnd;
    Screen at;
    RECT rc;
};
std::vector<DockEdge> g_edges;
std::wstring g_dockScreen;  // a tela escolhida com o mouse; vazio: a principal
HWND g_edge;                // a beirada com o mouse, à espera
constexpr UINT kEdgeMs = 250;

static void DestroyDock();
static void CreateDock(bool called = false);

// A tela escolhida continua valendo se for desligada e voltar.
static Screen DockScreen() {
    if (S.dockFollows)
        for (auto& s : g_screens)
            if (s.name == g_dockScreen)
                return s;
    return g_screens[0];
}

static void PlaceEdges() {
    for (auto& e : g_edges) {
        const float dip = std::max(D.width / D.at.scale, 200.f);
        const int w = std::min((int)(dip * e.at.scale), (int)(e.at.mon.right - e.at.mon.left));
        const int h = (int)ceilf(2 * e.at.scale), x = (e.at.mon.left + e.at.mon.right - w) / 2;
        const RECT r{x, e.at.mon.bottom - h, x + w, e.at.mon.bottom};
        if (!EqualRect(&r, &e.rc)) {
            e.rc = r;
            SetWindowPos(e.hwnd, nullptr, r.left, r.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
}

// Sobre um app em tela cheia não há beirada.
static void ShowEdges() {
    for (auto& e : g_edges)
        ShowWindow(e.hwnd, Covered(e.at) ? SW_HIDE : SW_SHOWNOACTIVATE);
}

static LRESULT EdgeProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (g_edge != h) {
                g_edge = h;
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                SetTimer(g_ctl, TIMER_EDGE, kEdgeMs, nullptr);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (g_edge == h) {
                g_edge = nullptr;
                KillTimer(g_ctl, TIMER_EDGE);
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void MoveDock(const Screen& s) {
    g_dockScreen = s.name;
    DestroyDock();
    CreateDock(true);
    CheckTrash(true);
}

// O mouse ficou parado na beirada de outra tela.
static void EdgeTimer() {
    KillTimer(g_ctl, TIMER_EDGE);
    const HWND waiting = g_edge;
    g_edge = nullptr;
    // Com um botão apertado, a pessoa está arrastando ou redimensionando outra coisa.
    if (g_drag.on || P.win.hwnd || GetAsyncKeyState(VK_LBUTTON) < 0 || GetAsyncKeyState(VK_RBUTTON) < 0)
        return;
    POINT p{};
    for (auto& e : g_edges)
        if (e.hwnd == waiting && GetCursorPos(&p) && PtInRect(&e.rc, p)) {
            const Screen s = e.at;
            return MoveDock(s);
        }
}

// `called`: o mouse está esperando nesta tela, e o Dock sobe até ele.
static void CreateDock(bool called) {
    D.at = DockScreen();
    D.W = D.at.mon.right - D.at.mon.left;
    D.fit = 1;
    D.H = (int)(DockHeight() + IconPx() * (S.magnification / 100.f - 1) + DockMargin() + 90 * D.at.scale);
    RECT r{D.at.mon.left, D.at.mon.bottom - D.H, D.at.mon.right, D.at.mon.bottom};
    HWND vis = MakeWindow(L"MacUI.Dock", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, r);
    D.win.Attach(vis);
    D.win.SetTint(T.dock);
    auto& c = G->comp;
    // Reorganiza a árvore: tudo o que desliza junto fica em `body`.
    D.body = c.CreateContainerVisual();
    D.win.root.Children().RemoveAll();
    D.win.root.Children().InsertAtTop(D.body);
    D.shadow = c.CreateSpriteVisual();
    D.border = c.CreateSpriteVisual();
    D.tip = c.CreateSpriteVisual();
    D.body.Children().InsertAtTop(D.shadow);
    D.body.Children().InsertAtTop(D.win.glass);
    D.body.Children().InsertAtTop(D.border);
    D.body.Children().InsertAtTop(D.tip);

    // Borda e sombra são imagens em nove partes, que se esticam com o Dock.
    auto stretched = [&](const Surface& s) {
        auto b = c.CreateSurfaceBrush(s.s);
        b.Stretch(wuc::CompositionStretch::Fill);  // exigido pelo NineGridBrush
        return b;
    };
    PaintDockFrame();
    auto nine = c.CreateNineGridBrush();
    nine.Source(stretched(D.borderSurf));
    D.border.Brush(nine);
    auto ns = c.CreateNineGridBrush();
    ns.Source(stretched(D.shadowSurf));
    D.shadow.Brush(ns);
    SetDockInsets();

    // Alfa 1: invisível, mas ainda recebe o mouse.
    D.hit = MakeWindow(L"MacUI.DockInput", SafeProc<DockProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, {0, 0, 1, 1});
    SetLayeredWindowAttributes(D.hit, 0, 1, LWA_ALPHA);
    if (S.dockMode == L"always") {
        APPBARDATA d{sizeof d};
        d.hWnd = D.hit;
        d.uCallbackMessage = WM_APP_APPBAR;
        D.appbar = SHAppBarMessage(ABM_NEW, &d);
        SetDockSpace();
    }
    if (S.dockFollows)
        for (auto& s : g_screens)
            if (!SameScreen(s, D.at)) {
                // Alfa 1: invisível, mas ainda recebe o mouse.
                HWND e = MakeWindow(L"MacUI.DockEdge", SafeProc<EdgeProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, {0, 0, 1, 1});
                SetLayeredWindowAttributes(e, 0, 1, LWA_ALPHA);
                g_edges.push_back({e, s, {}});
            }
    RefreshDock();
    ShowWindow(vis, SW_SHOWNOACTIVATE);
    ShowWindow(D.hit, SW_SHOWNOACTIVATE);
    if (called) {
        POINT p{};
        GetCursorPos(&p);
        D.mouseX = (float)(p.x - D.at.mon.left);
        D.inside = true;
        D.slide = D.slideTo = 1;
        D.body.Offset({0, SlideDistance(), 0});
    }
    UpdateDockVisibility();
    if (called) {
        TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, D.hit, 0};
        TrackMouseEvent(&t);
    }
    // O registro guarda a referência; revogar a devolve.
    if (HRESULT hr = RegisterDragDrop(D.hit, winrt::make<DockDropTarget>().get()); FAILED(hr))
        Wh_Log(L"RegisterDragDrop: %08X", (int)hr);
}

static void DestroyDock() {
    DockDragEnd(false);
    PeekDrop();
    if (g_ctl)
        for (UINT id : {TIMER_PEEK, TIMER_PEEK_CLOSE, TIMER_PEEK_ASK, TIMER_BADGE})
            KillTimer(g_ctl, id);
    g_peek.wanted.clear();
    g_closing.clear();
    g_drop = {};
    if (D.hit)
        RevokeDragDrop(D.hit);
    WatchTrash({});
    if (D.appbar) {
        APPBARDATA d{sizeof d};
        d.hWnd = D.hit;
        SHAppBarMessage(ABM_REMOVE, &d);
    }
    HWND hit = D.hit;
    StopFrames();
    KillTimer(g_ctl, TIMER_SLIDE);
    KillTimer(g_ctl, TIMER_EDGE);
    g_edge = nullptr;
    for (auto& e : g_edges)
        DestroyWindow(e.hwnd);
    g_edges.clear();
    D.items.clear();
    D.win.Destroy();
    const Screen at = D.at;
    D = Dock();
    D.at = at;
    if (hit)
        DestroyWindow(hit);
}
