////////////////////////////////////////////////////////////////////////////////
// Prévias das janelas
//
// As miniaturas são do próprio Windows (DWM), ao vivo, desenhadas por ele por cima da
// janela da prévia: por isso nada nosso fica sobre elas. Sem miniatura, o ícone do app.

constexpr float kPeekW = 200, kPeekH = 124, kPeekHead = 30, kPeekPad = 6, kPeekGap = 6, kPeekEdge = 8, kPeekMore = 24;
constexpr UINT kPeekWait = 500, kPeekSwitch = 120, kPeekGrace = 350, kPeekAsk = 700;

static void PeekPaint() {
    const int pw = g_peek.rc.right - g_peek.rc.left, ph = g_peek.rc.bottom - g_peek.rc.top;
    AppPtr app;
    for (auto& i : D.items)
        if (i->key == g_peek.key)
            app = i->app;
    g_peek.win.Paint(pw, ph, [&](Canvas& c) {
        for (int i = 0; i < (int)g_peek.cards.size(); i++) {
            auto& k = g_peek.cards[i];
            const bool hot = i == g_peek.hot;
            if (hot)
                c.Plate(k.card, 8, T.hover, true);
            const float cx = (k.close.left + k.close.right) / 2, cy = (k.close.top + k.close.bottom) / 2;
            const bool red = hot && g_peek.onClose;
            c.Disc(cx, cy, 7.5f, red ? C(0xFF5F57) : T.off, red);
            const auto x = !red ? T.text : g_hc.on ? OnAccent() : C(0x000000, .65f);
            c.Line(cx - 2.7f, cy - 2.7f, cx + 2.7f, cy + 2.7f, x, 1.4f);
            c.Line(cx - 2.7f, cy + 2.7f, cx + 2.7f, cy - 2.7f, x, 1.4f);
            const float t0 = S.buttonsLeft ? k.close.right + 6 : k.card.left + 9, t1 = S.buttonsLeft ? k.card.right - 8 : k.close.left - 6;
            c.Text(k.title, {t0, k.card.top, t1, k.card.top + kPeekHead - 1}, 12.5f, T.text);
            if (!k.live) {
                c.Plate(k.picture, 6, T.off);
                const float mx = (k.picture.left + k.picture.right) / 2, my = (k.picture.top + k.picture.bottom) / 2 - (k.minimized ? 8 : 0);
                const float s = std::min(56.f, (k.picture.bottom - k.picture.top) * .55f);
                D2D1_MATRIX_3X2_F old;
                c.dc->GetTransform(&old);
                c.dc->SetTransform(D2D1::Matrix3x2F::Scale(s / 100, s / 100) * D2D1::Matrix3x2F::Translation(mx - s / 2, my - s / 2) *
                                   *D2D1::Matrix3x2F::ReinterpretBaseType(&old));
                if (!app || !DrawKnownApp(c, app->key))
                    DrawAppTile(c, app ? app->icon.get() : nullptr);
                c.dc->SetTransform(old);
                if (k.minimized)
                    c.Center(Tr(L"Minimizada", L"Minimized"), {k.picture.left, my + s / 2, k.picture.right, my + s / 2 + 18}, 12, T.dim);
            }
        }
        if (g_peek.more > 0) {
            const std::wstring t = FillIn(Tr(L"Mais {0} no menu do ícone (botão direito)", L"{0} more in the icon menu (right-click)"),
                                          std::to_wstring(g_peek.more));
            c.Center(t, {0, g_peek.h - kPeekEdge - kPeekMore, g_peek.w, g_peek.h - kPeekEdge}, 12, T.dim);
        }
        c.Edge(g_peek.w, g_peek.h);
    }, D.at.scale);
}

// Desfaz a janela e as miniaturas, sem mexer no Dock.
static void PeekDrop() {
    for (auto& k : g_peek.cards)
        if (k.thumb)
            DwmUnregisterThumbnail(k.thumb);
    g_peek.cards.clear();
    if (g_peek.esc)
        UnhookWindowsHookEx(g_peek.esc);
    g_peek.esc = nullptr;
    g_peek.win.Destroy();
    g_peek.key.clear();
    g_peek.hot = -1;
    g_peek.onClose = false;
    g_peek.more = 0;
}

static void PeekClose() {
    g_peek.wanted.clear();
    if (g_ctl) {
        KillTimer(g_ctl, TIMER_PEEK);
        KillTimer(g_ctl, TIMER_PEEK_CLOSE);
    }
    if (!PeekShowing())
        return;
    PeekDrop();
    D.tipFor = -1;
    UpdateDockVisibility();
    DockLayout();
}

static LRESULT CALLBACK PeekKeyHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && PeekShowing() && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) && ((KBDLLHOOKSTRUCT*)l)->vkCode == VK_ESCAPE) {
        RunLater(PeekClose);
        return 1;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static int PeekHit(LPARAM l, bool& close) {
    const float x = GET_X_LPARAM(l) / D.at.scale, y = GET_Y_LPARAM(l) / D.at.scale;
    auto in = [&](const Rect& r) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; };
    for (int i = 0; i < (int)g_peek.cards.size(); i++)
        if (in(g_peek.cards[i].card)) {
            // A área do × é um pouco maior que o desenho.
            const Rect& b = g_peek.cards[i].close;
            close = in({b.left - 4, b.top - 4, b.right + 4, b.bottom + 4});
            return i;
        }
    close = false;
    return -1;
}

// Pede para fechar, como o × da própria janela: o app pode perguntar se quer salvar.
static void PeekCloseWindow(HWND h) {
    if (!PostMessageW(h, WM_SYSCOMMAND, SC_CLOSE, 0)) {  // de administrador: só a pessoa fecha
        PeekClose();
        ActivateWindow(h);
        return;
    }
    g_closing.push_back(h);
    SetTimer(g_ctl, TIMER_PEEK_ASK, kPeekAsk, nullptr);
}

// Uma janela que não fechou deve estar perguntando algo: vem para a frente, para a pergunta
// não ficar escondida.
static void PeekAsked() {
    KillTimer(g_ctl, TIMER_PEEK_ASK);
    std::vector<HWND> v = std::move(g_closing);
    g_closing.clear();
    for (HWND h : v)
        if (IsWindow(h) && IsWindowVisible(h) && !IsCloaked(h)) {
            PeekClose();
            ActivateWindow(h);
            if (HWND top = GetLastActivePopup(h); top != h && IsWindowVisible(top))
                SetForegroundWindow(top);
            break;
        }
}

static LRESULT PeekProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            KillTimer(g_ctl, TIMER_PEEK_CLOSE);
            KillTimer(g_ctl, TIMER_PEEK);
            g_peek.wanted.clear();
            bool close;
            int i = PeekHit(l, close);
            if (i != g_peek.hot || close != g_peek.onClose) {
                g_peek.hot = i;
                g_peek.onClose = close;
                PeekPaint();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_peek.hot = -1;
            g_peek.onClose = false;
            PeekPaint();
            SetTimer(g_ctl, TIMER_PEEK_CLOSE, kPeekGrace, nullptr);
            return 0;
        case WM_LBUTTONUP:
        case WM_MBUTTONUP: {  // o botão do meio fecha, como na barra de tarefas
            bool close;
            int i = PeekHit(l, close);
            if (i < 0)
                return 0;
            HWND target = g_peek.cards[i].window;
            RunLater([target, shut = close || m == WM_MBUTTONUP] {
                if (shut)
                    return PeekCloseWindow(target);
                PeekClose();
                ActivateWindow(target);
            });
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

// Monta a prévia do app: um cartão por janela, acima do Dock, sem passar da barra de menus.
static void PeekShow(const std::wstring& key, float anchor) {
    std::vector<HWND> wins = AppWindows(key);
    // As que já estavam na prévia ficam no lugar; as novas vão para o fim.
    if (g_peek.key == key) {
        std::vector<HWND> kept;
        for (auto& k : g_peek.cards)
            if (std::find(wins.begin(), wins.end(), k.window) != wins.end())
                kept.push_back(k.window);
        for (HWND h : wins)
            if (std::find(kept.begin(), kept.end(), h) == kept.end())
                kept.push_back(h);
        wins = std::move(kept);
    }
    PeekDrop();
    if (wins.empty() || !D.win.hwnd)
        return PeekClose();
    const int n = (int)wins.size();
    const float monW = (D.at.mon.right - D.at.mon.left) / D.at.scale, barH = BarOn(D.at) ? (float)S.barHeight : 0;
    // O fundo da prévia fica acima do ícone mais ampliado, em qualquer ponto do Dock.
    const float bottom = (D.at.mon.bottom - D.at.mon.top - DockMargin() - DockPadY() - IconPx() * S.magnification / 100) / D.at.scale - 10;
    const float roomW = monW - 16, roomH = bottom - barH - 8;
    float k = 1, cardW, cardH;
    int cols, rows;
    for (;;) {
        cardW = kPeekW * k + 2 * kPeekPad;
        cardH = kPeekHead + kPeekH * k + kPeekPad;
        cols = std::clamp((int)((roomW - 2 * kPeekEdge + kPeekGap) / (cardW + kPeekGap)), 1, n);
        rows = (n + cols - 1) / cols;
        if (rows * (cardH + kPeekGap) - kPeekGap + 2 * kPeekEdge <= roomH || k <= .61f)
            break;
        k -= .1f;
    }
    int shown = n;
    if (rows * (cardH + kPeekGap) - kPeekGap + 2 * kPeekEdge > roomH) {
        rows = std::max(1, (int)((roomH - 2 * kPeekEdge - kPeekMore + kPeekGap) / (cardH + kPeekGap)));
        shown = std::min(n, cols * rows);
    }
    g_peek.key = key;
    g_peek.anchor = anchor;
    g_peek.more = n - shown;
    g_peek.w = cols * (cardW + kPeekGap) - kPeekGap + 2 * kPeekEdge;
    g_peek.h = rows * (cardH + kPeekGap) - kPeekGap + 2 * kPeekEdge + (g_peek.more ? kPeekMore : 0);
    const int pw = (int)ceilf(g_peek.w * D.at.scale), ph = (int)ceilf(g_peek.h * D.at.scale), edge = (int)(8 * D.at.scale);
    const int left = (int)D.at.mon.left + edge, top = (int)D.at.mon.top + (int)(barH * D.at.scale);
    const int x = std::clamp((int)D.at.mon.left + (int)anchor - pw / 2, left, std::max(left, (int)D.at.mon.right - pw - edge));
    const int y = std::max(top, (int)D.at.mon.top + (int)(bottom * D.at.scale) - ph);
    g_peek.rc = {x, y, x + pw, y + ph};
    HWND wnd = MakeWindow(L"MacUI.Preview", SafeProc<PeekProc>, kOverlayEx, WS_POPUP, g_peek.rc);
    DWORD round = 2 /*DWMWCP_ROUND*/;
    DwmSetWindowAttribute(wnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    g_peek.win.Attach(wnd, false);  // abaixo do conteúdo da janela, onde vão as miniaturas
    g_peek.win.SetTint(T.menu);
    g_peek.win.SetGlass(0, 0, (float)pw, (float)ph, 0);
    for (int i = 0; i < shown; i++) {
        PeekCard c;
        c.window = wins[i];
        c.title = TitleOf(c.window);
        c.minimized = IsIconic(c.window);
        const float cx = kPeekEdge + (i % cols) * (cardW + kPeekGap), cy = kPeekEdge + (i / cols) * (cardH + kPeekGap);
        c.card = {cx, cy, cx + cardW, cy + cardH};
        const float bx = S.buttonsLeft ? cx + 9 : cx + cardW - 24;
        c.close = {bx, cy + kPeekHead / 2 - 7.5f, bx + 15, cy + kPeekHead / 2 + 7.5f};
        const Rect area{cx + kPeekPad, cy + kPeekHead, cx + kPeekPad + kPeekW * k, cy + kPeekHead + kPeekH * k};
        c.picture = area;
        SIZE src{};
        if (SUCCEEDED(DwmRegisterThumbnail(wnd, c.window, &c.thumb)) && SUCCEEDED(DwmQueryThumbnailSourceSize(c.thumb, &src)) &&
            src.cx > 0 && src.cy > 0 && !(c.minimized && src.cy < 60 * D.at.scale)) {  // minimizada, sem nada guardado
            const float aw = area.right - area.left, ah = area.bottom - area.top;
            const float z = std::min(aw / src.cx, ah / src.cy), tw = src.cx * z, th = src.cy * z;
            c.picture = {area.left + (aw - tw) / 2, area.top + (ah - th) / 2, area.left + (aw + tw) / 2, area.top + (ah + th) / 2};
            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
            props.rcDestination = {(LONG)lroundf(c.picture.left * D.at.scale), (LONG)lroundf(c.picture.top * D.at.scale),
                                   (LONG)lroundf(c.picture.right * D.at.scale), (LONG)lroundf(c.picture.bottom * D.at.scale)};
            props.opacity = 255;
            props.fVisible = TRUE;
            props.fSourceClientAreaOnly = FALSE;
            c.live = SUCCEEDED(DwmUpdateThumbnailProperties(c.thumb, &props));
        }
        if (!c.live && c.thumb) {
            DwmUnregisterThumbnail(c.thumb);
            c.thumb = nullptr;
        }
        g_peek.cards.push_back(std::move(c));
    }
    PeekPaint();
    SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_peek.esc = SetWindowsHookExW(WH_KEYBOARD_LL, PeekKeyHook, g_inst, 0);
    D.tipFor = -1;
    DockLayout();  // o nome do ícone dá lugar à prévia
}

// O mouse andou sobre o Dock: espera ele parar sobre um app aberto.
static void PeekHover() {
    if (!S.previews || g_drag.item)
        return;
    KillTimer(g_ctl, TIMER_PEEK_CLOSE);
    if (D.hot < 0 || D.hot >= (int)D.items.size())
        return;  // entre dois ícones
    const DockItem& it = *D.items[D.hot];
    const std::wstring key = it.kind == Kind::App && !it.windows.empty() && !P.win.hwnd && !PanelsOpen() ? it.key : L"";
    if (PeekShowing()) {
        if (key == g_peek.key) {
            g_peek.wanted.clear();
            KillTimer(g_ctl, TIMER_PEEK);
            return;
        }
        if (key.empty())  // um ícone sem janelas mostra o nome dele
            return PeekClose();
    }
    if (key == g_peek.wanted)
        return;
    g_peek.wanted = key;
    if (key.empty())
        KillTimer(g_ctl, TIMER_PEEK);
    else
        SetTimer(g_ctl, TIMER_PEEK, PeekShowing() ? kPeekSwitch : kPeekWait, nullptr);
}

static void PeekTimer() {
    KillTimer(g_ctl, TIMER_PEEK);
    if (!D.inside || D.hot < 0 || D.hot >= (int)D.items.size() || D.items[D.hot]->key != g_peek.wanted || P.win.hwnd || PanelsOpen())
        return;
    const DockItem& it = *D.items[D.hot];
    PeekShow(it.key, it.x + it.w / 2);
}

// O mouse saiu do Dock: a prévia espera ele chegar nela.
static void PeekLeave() {
    g_peek.wanted.clear();
    KillTimer(g_ctl, TIMER_PEEK);
    if (PeekShowing())
        SetTimer(g_ctl, TIMER_PEEK_CLOSE, kPeekGrace, nullptr);
}

static void PeekCloseTimer() {
    KillTimer(g_ctl, TIMER_PEEK_CLOSE);
    POINT p;
    if (GetCursorPos(&p)) {
        HWND under = WindowFromPoint(p);
        if (under && (under == g_peek.win.hwnd || under == D.hit))
            return;
    }
    PeekClose();
}

// As janelas mudaram: a prévia acompanha.
static void PeekRefresh() {
    if (!PeekShowing())
        return;
    const std::vector<HWND> wins = AppWindows(g_peek.key);
    if (wins.empty())
        return PeekClose();
    bool rebuild = wins.size() != g_peek.cards.size() + g_peek.more, repaint = false;
    for (auto& k : g_peek.cards) {
        rebuild |= std::find(wins.begin(), wins.end(), k.window) == wins.end() || k.minimized != !!IsIconic(k.window);
        if (std::wstring t = TitleOf(k.window); t != k.title) {
            k.title = t;
            repaint = true;
        }
    }
    if (rebuild)
        PeekShow(std::wstring(g_peek.key), g_peek.anchor);
    else if (repaint)
        PeekPaint();
}
