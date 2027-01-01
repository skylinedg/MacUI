// As partes do Dock cuja cor depende do modo claro ou escuro.
static void PaintDockFrame() {
    float rad = IconPx() * .46f;
    int bw = (int)(rad * 2 + 8), bh = (int)DockHeight(), dp = (int)ceilf(5 * g_scale);
    D.borderSurf.Draw(bw, bh, 1, [&](Canvas& cv) {
        float o = g_scale * .5f;
        auto g = cv.Gradient({0, 0}, {0, (float)bh}, {{0, C(0xFFFFFF, T.dark ? .35f : .65f)}, {.5f, C(0xFFFFFF, .2f)}, {1, C(0xFFFFFF, .35f)}});
        cv.dc->DrawRoundedRectangle({{o, o, bw - o, bh - o}, rad - o, rad - o}, g.get(), g_scale);
    });
    D.dotSurf.Draw(dp, dp, 1, [&](Canvas& cv) { cv.Dot(dp / 2.f, dp / 2.f, 2.1f * g_scale, T.dark ? C(0xFFFFFF, .85f) : C(0x0B1B33, .75f)); });
    float m = 40 * g_scale, H = DockHeight();
    D.shadowSurf.Draw((int)(bw + m * 2), (int)(H + m * 2), 1, [&](Canvas& cv) {
        for (int i = 14; i >= 0; i--) {
            float e = i * 2.f * g_scale;
            cv.Fill({m - e, m - e + 6 * g_scale, m + bw + e, m + H + e + 4 * g_scale}, rad + e, C(0x04142E, .011f));
        }
    });
}

// Onde a borda e a sombra podem ser esticadas depende do tamanho dos cantos.
static void SetDockInsets() {
    float rad = IconPx() * .46f, m = 40 * g_scale;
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
    float full = S.iconSize * g_scale, n = icons + seps;
    float units = icons + .35f * std::max(n - 1, 0.f) + .6f + (S.magnification / 100.f - 1) * 2.2f;
    float room = D.W - 2 * DockMargin() - seps * 2 * g_scale;
    return full > 0 && units > 0 ? std::clamp(room / (units * full), std::min(1.f, 16 * g_scale / full), 1.f) : 1.f;
}

static void CreateDock() {
    D.W = g_mon.right - g_mon.left;
    D.fit = 1;
    D.H = (int)(DockHeight() + IconPx() * (S.magnification / 100.f - 1) + DockMargin() + 90 * g_scale);
    RECT r{g_mon.left, g_mon.bottom - D.H, g_mon.right, g_mon.bottom};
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
    RefreshDock();
    ShowWindow(vis, SW_SHOWNOACTIVATE);
    ShowWindow(D.hit, SW_SHOWNOACTIVATE);
    UpdateDockVisibility();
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
    D.items.clear();
    D.win.Destroy();
    D = Dock();
    if (hit)
        DestroyWindow(hit);
}
