////////////////////////////////////////////////////////////////////////////////
// Arrastar os ícones do Dock
//
// Arrastar muda a ordem; solto longe do Dock, o app sai dele (a barra de tarefas do Windows
// não muda). A partir do primeiro arraste a ordem é do MacUI e fica guardada em `dockOrder`.
// Esc, o outro botão ou perder o mouse devolvem tudo ao lugar.

// A ordem do que está fixado agora. O que está guardado e não apareceu desta vez (a lista de
// apps ainda chegando, um app sendo atualizado) continua onde estava.
static void SaveDockOrder() {
    std::vector<std::wstring> order, old = StoredList(L"dockOrder"), removed = StoredList(L"dockRemoved");
    for (auto& i : D.items)
        if (i->pinned && (i->kind == Kind::App || i->kind == Kind::Start))
            order.push_back(i->key);
    for (size_t k = 0; k < old.size(); k++) {
        if (Contains(order, old[k]) || Contains(removed, old[k]))
            continue;
        size_t at = 0;  // logo depois do vizinho anterior que continua lá
        for (size_t j = k; j-- > 0;)
            if (auto i = std::find(order.begin(), order.end(), old[j]); i != order.end()) {
                at = (size_t)(i - order.begin()) + 1;
                break;
            }
        order.insert(order.begin() + at, old[k]);
    }
    StoreList(L"dockOrder", order);
}

// O ícone que acompanha o mouse, com "Remover" por cima quando soltar vai tirá-lo do Dock.
static void PaintGhost(POINT p) {
    auto& g = g_drag.ghost;
    const bool say = g_drag.out && g_drag.removable;
    const std::wstring label = Tr(L"Remover", L"Remove");
    const float icon = IconPx() * 1.15f / D.at.scale, lw = TextWidth(label, 13.5f) + 24, lh = 28;
    const float w = std::max(icon, lw), h = lh + 6 + icon;
    const int pw = (int)ceilf(w * D.at.scale), ph = (int)ceilf(h * D.at.scale);
    g.Paint(pw, ph, [&](Canvas& c) {
        if (say) {
            Rect r{(w - lw) / 2 + .5f, .5f, (w + lw) / 2 - .5f, lh - .5f};
            c.Fill(r, 7, Ground(T.dark ? C(0x2E323A, .96f) : C(0xF7F9FC, .96f)));
            c.Stroke(r, 7, Ink(C(0x000000, .12f)));
            c.Center(label, {0, 0, w, lh - 1}, 13.5f, T.text);
        }
        D2D1_MATRIX_3X2_F old;
        c.dc->GetTransform(&old);
        c.dc->SetTransform(D2D1::Matrix3x2F::Scale(icon / 100, icon / 100) * D2D1::Matrix3x2F::Translation((w - icon) / 2, lh + 6) *
                           *D2D1::Matrix3x2F::ReinterpretBaseType(&old));
        PaintDockIcon(c, *g_drag.item);
        c.dc->SetTransform(old);
    }, D.at.scale);
    SetWindowPos(g.hwnd, HWND_TOPMOST, p.x - pw / 2, p.y - (int)((lh + 6 + icon / 2) * D.at.scale), pw, ph, SWP_NOACTIVATE);
}

static LRESULT CALLBACK DragKeyHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && g_drag.on && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) && ((KBDLLHOOKSTRUCT*)l)->vkCode == VK_ESCAPE) {
        RunLater(DockDragCancel);
        return 1;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static void DockDragStart() {
    g_drag.on = true;
    g_drag.before = D.items;
    g_drag.removable = g_drag.item->kind == Kind::App && g_drag.item->pinned;
    KillTimer(g_ctl, TIMER_PEEK);
    PeekClose();
    ClosePopup();
    if (g_drag.item->box)
        g_drag.item->box.IsVisible(false);
    HWND wnd = MakeWindow(L"MacUI.DockDrag", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, {g_drag.from.x, g_drag.from.y, g_drag.from.x + 1, g_drag.from.y + 1});
    g_drag.ghost.Attach(wnd);
    PaintGhost(g_drag.from);
    ShowWindow(wnd, SW_SHOWNOACTIVATE);
    g_drag.key = SetWindowsHookExW(WH_KEYBOARD_LL, DragKeyHook, g_inst, 0);
    D.tipFor = -1;
    Magnify();
}

// Enquanto o botão está apertado: só depois da distância de arraste do sistema.
static void DockDragMove(POINT p) {
    if (!g_drag.item || (g_drag.item->kind != Kind::App && g_drag.item->kind != Kind::Start))
        return;
    if (!g_drag.on) {
        UINT dpi = (UINT)(96 * D.at.scale + .5f);
        if (abs(p.x - g_drag.from.x) <= GetSystemMetricsForDpi(SM_CXDRAG, dpi) && abs(p.y - g_drag.from.y) <= GetSystemMetricsForDpi(SM_CYDRAG, dpi))
            return;
        DockDragStart();
    }
    const bool out = p.y < D.at.mon.bottom - (int)(DockMargin() + DockHeight() + IconPx() * 1.2f);
    const bool changed = out != g_drag.out;
    g_drag.out = out;
    if (!out) {
        std::vector<ItemPtr> next, rest;  // antes do separador; o separador e a Lixeira
        int pinned = 0;
        for (auto& i : D.items)
            if (i != g_drag.item) {
                (i->kind == Kind::Sep || !rest.empty() ? rest : next).push_back(i);
                pinned += rest.empty() && i->pinned;
            }
        // As casas têm todas o mesmo tamanho, então a conta não muda enquanto os ícones andam.
        const float icon = IconPx(), cell = icon * 1.35f, n = (float)next.size() + 1 + rest.size();
        const float total = (n - 1) * icon + 2 * D.at.scale + (n - 1) * icon * .35f;
        const float x = (float)(p.x - D.at.mon.left) - (D.W - total) / 2 + icon * .175f;
        // Um fixado não passa para o meio dos apps abertos.
        const int last = g_drag.item->pinned ? pinned : (int)next.size();
        next.insert(next.begin() + std::clamp((int)floorf(x / cell), 0, last), g_drag.item);
        next.insert(next.end(), rest.begin(), rest.end());
        D.items = std::move(next);
    }
    PaintGhost(p);
    if (changed)
        D.tipFor = -1;
    DockLayout();
}

// Termina o arraste (ou só o toque). `restore`: a ordem volta a ser a de antes.
static void DockDragEnd(bool restore) {
    if (!g_drag.item)
        return;
    DockDrag d = g_drag;
    g_drag = {};
    if (GetCapture() == D.hit)
        ReleaseCapture();
    if (!d.on)
        return;
    if (d.key)
        UnhookWindowsHookEx(d.key);
    d.ghost.Destroy();
    if (d.item->box)
        d.item->box.IsVisible(true);
    if (restore)
        D.items = d.before;
}

// Depois do arraste: o mouse pode ter saído do Dock sem o Windows avisar.
static void DockAfterDrag() {
    POINT p;
    D.inside = GetCursorPos(&p) && WindowFromPoint(p) == D.hit;
    D.tipFor = -1;
    DockLayout();
    UpdateDockVisibility();
}

static void DockDragCancel() {
    if (!g_drag.item)
        return;
    const bool was = g_drag.on, stale = g_drag.stale;
    DockDragEnd(true);
    if (!was)
        return;
    if (stale)
        RefreshDock();
    DockAfterDrag();
}

static void DockDropItem() {
    ItemPtr it = g_drag.item;
    const bool out = g_drag.out, removable = g_drag.removable;
    const std::vector<ItemPtr> before = g_drag.before;
    DockDragEnd(out);  // longe do Dock, a ordem não muda
    if (out) {
        if (removable) {
            PinToDock(it->key, false);
            DockAfterDrag();
            return;
        }
    } else if (D.items != before) {
        // Um app aberto que foi parar entre os fixados passa a ser fixado.
        auto next = std::find(D.items.begin(), D.items.end(), it) + 1;
        if (!it->pinned && next < D.items.end() && (*next)->kind != Kind::Sep && (*next)->pinned) {
            auto a = StoredList(L"dockPinned"), r = StoredList(L"dockRemoved");
            std::erase(a, it->key);
            std::erase(r, it->key);
            a.push_back(it->key);
            StoreList(L"dockPinned", a);
            StoreList(L"dockRemoved", r);
            it->pinned = true;
        }
        if (it->pinned)
            SaveDockOrder();
    }
    RefreshDock();
    DockAfterDrag();
}
