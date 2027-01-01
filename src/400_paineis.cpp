////////////////////////////////////////////////////////////////////////////////
// Painéis de vidro: Iniciar, Central de Controle, indicador de volume e alertas

constexpr float kMargin = 44;  // área em volta do painel, onde fica a sombra

struct Region {
    Rect r;
    std::function<void()> click;
    std::function<void(float)> drag;  // recebe a posição horizontal, de 0 a 1
    std::function<void()> menu;
    bool rolls = false;  // está na lista que rola
};

static void FadeOut(GlassWin& win);

// Interface em modo imediato: `paint` desenha tudo e registra as áreas clicáveis.
// Camada pequena de um painel: um retângulo, em unidades do painel, desenhado em uma superfície
// própria, do mesmo jeito que sairia no conteúdo. Mudá-la não redesenha o painel.
struct PanelLayer {
    wuc::SpriteVisual vis{nullptr};
    Surface surf;

    void Show(GlassWin& win, float s, bool above, const Rect& r, const Rect& clip, float radius, D2D1_COLOR_F color, float line = 0) {
        int x0 = (int)floorf(r.left * s), y0 = (int)floorf(r.top * s), x1 = (int)ceilf(r.right * s), y1 = (int)ceilf(r.bottom * s);
        surf.Draw(x1 - x0, y1 - y0, s, [&](Canvas& c) {
            D2D1_MATRIX_3X2_F t;
            c.dc->GetTransform(&t);
            c.dc->SetTransform(D2D1::Matrix3x2F::Translation(-x0 / s, -y0 / s) * *(D2D1::Matrix3x2F*)&t);
            c.dc->PushAxisAlignedClip(clip, D2D1_ANTIALIAS_MODE_ALIASED);
            if (line > 0)
                c.Stroke({r.left + line / 2, r.top + line / 2, r.right - line / 2, r.bottom - line / 2}, std::max(0.f, radius - line / 2), color, line);
            else if (radius > 0)
                c.Fill(r, radius, color);
            else
                c.dc->FillRectangle(r, c.Brush(color).get());
            c.dc->PopAxisAlignedClip();
        });
        if (!vis) {
            vis = G->comp.CreateSpriteVisual();
            vis.Brush(G->comp.CreateSurfaceBrush(surf.s));
            if (above)
                win.root.Children().InsertAtTop(vis);
            else
                win.root.Children().InsertBelow(vis, win.content);
        }
        auto at = win.content.Offset();
        vis.Size({(float)(x1 - x0), (float)(y1 - y0)});
        vis.Offset({at.x + x0, at.y + y0, 0});
        vis.IsVisible(true);
    }
    void Hide() {
        if (vis)
            vis.IsVisible(false);
    }
};

// A parte de um painel que rola: um recorte com uma folha maior do que ele, desenhada uma vez
// e movida pelo compositor. Rolar dentro da folha não redesenha nada.
struct PanelRoll {
    wuc::ContainerVisual port{nullptr};
    wuc::SpriteVisual sheet{nullptr};
    wuc::CompositionRoundedRectangleGeometry cut{nullptr};
    Surface surf;
    PanelLayer thumb;
    // Pedido por quem desenha o painel: `draw` põe na folha a lista como estaria na tela
    // agora, o que cruzar a faixa pedida, e devolve a altura total dela.
    std::function<float(Canvas&, float from, float to)> draw;
    float *scroll = nullptr, *limit = nullptr;
    Rect view{};
    float at = 0, margin = 0;  // a rolagem com que a folha foi desenhada, e quanto ela sobra
    int y0 = 0;                // onde a folha começa, em pixels do painel
    bool drawing = false;
};

struct Panel {
    GlassWin win;
    wuc::SpriteVisual shadow{nullptr};
    Surface shadowSurf;
    PanelRoll roll;
    float slid = 0;       // quanto a lista andou desde que a folha foi desenhada
    float shadowFor = 0;  // o que a sombra em nove partes já desenhada representa (0: nada)
    // O realce fica sob o conteúdo e o cursor, sobre ele.
    PanelLayer lamp, caret;
    struct Lamp {
        Rect r, clip;
        float radius;
        bool pressable;  // escurece com o botão do mouse apertado
        bool rolls;
    };
    std::vector<Lamp> lamps;
    Caret caretAt;
    struct Watch {
        Rect r, clip;
        bool on, rolls;
    };
    mutable std::vector<Watch> watched;  // o que o desenho perguntou sobre o mouse
    float w = 0, h = 0, radius = 20;
    int x = 0, y = 0;  // canto do vidro, em pixels de tela
    Screen at;         // a tela em que o painel está
    bool primaryOnly = false;  // abre sempre na principal, onde quer que a pessoa esteja
    std::vector<Region> regs;
    Region down;
    bool pressed = false, dragging = false;
    int hot = -1;
    float mx = -1, my = -1;
    Rect clip{};
    std::function<void(Canvas&)> paint;
    std::function<void(float)> wheel;
    std::function<void(UINT, WPARAM)> key;
    std::function<void()> lost;

    bool Open() const { return win.hwnd; }
    bool Under(const Rect& r, const Rect& in, bool rolls) const {
        return rolls ? Inside(roll.view, mx, my) && Inside(r, mx, my + slid) : Inside(r, mx, my) && Inside(in, mx, my);
    }
    // Quem desenha outra coisa conforme o mouse pergunta aqui; o painel é redesenhado quando
    // a resposta muda.
    bool Hover(const Rect& r) const {
        bool on = Under(r, clip, roll.drawing);
        watched.push_back({r, clip, on, roll.drawing});
        return on;
    }
    // Um realce simples sob o mouse, sem redesenhar nada: vale no lugar de pintar o fundo.
    void Light(Rect r, float rad, bool pressable = false) { lamps.push_back({r, clip, rad, pressable, roll.drawing}); }
    bool Down(const Rect& r) const { return pressed && Hover(r); }
    RECT Bounds() const { return {x, y, x + (int)ceilf(w * at.scale), y + (int)ceilf(h * at.scale)}; }

    void Add(Rect r, std::function<void()> click, std::function<void(float)> drag = {}, std::function<void()> menu = {}) {
        r = {std::max(r.left, clip.left), std::max(r.top, clip.top), std::min(r.right, clip.right), std::min(r.bottom, clip.bottom)};
        if (r.right > r.left && r.bottom > r.top)
            regs.push_back({r, std::move(click), std::move(drag), std::move(menu), roll.drawing});
    }
    bool Over(const Region& r) const { return r.rolls ? Inside(roll.view, mx, my) && Inside(r.r, mx, my + slid) : Inside(r.r, mx, my); }
    int Hit() const {
        for (int i = (int)regs.size() - 1; i >= 0; i--)
            if (Over(regs[i]))
                return i;
        return -1;
    }
    // Chamada por `paint`: a lista é desenhada depois dele, na folha própria.
    void Roll(const Rect& view, float& scroll, float& limit, std::function<float(Canvas&, float, float)> draw) {
        roll.view = view;
        roll.scroll = &scroll;
        roll.limit = &limit;
        roll.draw = std::move(draw);
    }
    void PaintRoll() {
        if (!roll.draw) {
            if (roll.port)
                roll.port.IsVisible(false);
            roll.thumb.Hide();
            return;
        }
        float s = at.scale, view = roll.view.bottom - roll.view.top;
        roll.margin = view / 2;
        int x0 = (int)floorf(roll.view.left * s), x1 = (int)ceilf(roll.view.right * s);
        int top = ClipRow(roll.view.top), bottom = ClipRow(roll.view.bottom);
        float content = 0, from = roll.view.top - roll.margin, to = roll.view.bottom + roll.margin;
        roll.y0 = (int)floorf(from * s);
        size_t before = regs.size();
        for (int again = 0; again < 2; again++) {
            regs.resize(before);
            roll.surf.Draw(x1 - x0, (int)ceilf(to * s) - roll.y0, s, [&](Canvas& c) {
                D2D1_MATRIX_3X2_F t;
                c.dc->GetTransform(&t);
                c.dc->SetTransform(D2D1::Matrix3x2F::Translation(-x0 / s, -roll.y0 / s) * *(D2D1::Matrix3x2F*)&t);
                clip = {0, from, w, to};
                roll.drawing = true;
                content = roll.draw(c, from, to);
                roll.drawing = false;
                clip = {0, 0, w, h};
            });
            *roll.limit = std::max(0.f, content - view);
            if (*roll.scroll <= *roll.limit)
                break;
            *roll.scroll = *roll.limit;  // a lista encolheu
        }
        roll.at = *roll.scroll;
        slid = 0;
        if (!roll.port) {
            auto& c = G->comp;
            roll.port = c.CreateContainerVisual();
            roll.sheet = c.CreateSpriteVisual();
            roll.sheet.Brush(c.CreateSurfaceBrush(roll.surf.s));
            roll.cut = c.CreateRoundedRectangleGeometry();
            roll.cut.CornerRadius({0, 0});
            roll.port.Clip(c.CreateGeometricClip(roll.cut));
            roll.port.Children().InsertAtTop(roll.sheet);
            win.root.Children().InsertAbove(roll.port, win.content);
        }
        auto from_ = win.content.Offset();
        roll.port.Offset({from_.x + x0, from_.y + top, 0});
        roll.port.Size({(float)(x1 - x0), (float)(bottom - top)});
        roll.cut.Size(roll.port.Size());
        roll.sheet.Size({(float)roll.surf.w, (float)roll.surf.h});
        roll.port.IsVisible(true);
        MoveSheet(top);
    }
    // A linha de pixels onde um recorte sem suavização começa ou acaba, como no Direct2D.
    int ClipRow(float y) const { return (int)ceilf(y * at.scale - .5f); }
    // Põe a folha e a barra de rolagem onde a lista está.
    void MoveSheet(int top) {
        float s = at.scale, view = roll.view.bottom - roll.view.top, limit = *roll.limit, scroll = *roll.scroll;
        roll.sheet.Offset({0, roll.y0 - top - roundf(slid * s), 0});
        if (limit <= 0) {
            roll.thumb.Hide();
            return;
        }
        float bh = std::max(36.f, view * view / (limit + view)), by = roll.view.top + 3 + (view - 6 - bh) * scroll / limit;
        roll.thumb.Show(win, s, true, {w - 9, by, w - 5, by + bh}, {0, 0, w, h}, 2, Ink(C(T.dark ? 0xFFFFFF : 0x000000, .28f)));
    }
    // A lista andou: move a folha, e só redesenha quando ela acaba ou o realce muda de item.
    void Scrolled() {
        if (!roll.draw || !roll.port)
            return;
        slid = *roll.scroll - roll.at;
        if (fabsf(slid) > roll.margin) {
            Paint();
            return;
        }
        MoveSheet(ClipRow(roll.view.top));
        Moved(true);
    }
    void Glow() {
        const Lamp* lit = nullptr;
        for (auto& l : lamps)
            if (Under(l.r, l.clip, l.rolls))
                lit = &l;
        if (!lit) {
            lamp.Hide();
            return;
        }
        Rect r = lit->r;
        if (lit->rolls)
            r.top -= slid, r.bottom -= slid;
        // Com contraste não há um tom para o realce: ele é um contorno na cor de destaque.
        lamp.Show(win, at.scale, false, r, lit->rolls ? roll.view : lit->clip, lit->radius,
                  g_hc.on ? C(AccentColor()) : pressed && lit->pressable ? T.off : T.hover, g_hc.on ? 2.f : 0.f);
    }
    // O mouse ou a lista andaram: redesenha só se o desenho depende do ponto novo; senão,
    // move o realce.
    void Moved(bool scrolled = false) {
        for (auto& was : watched)
            if (Under(was.r, was.clip, was.rolls) != was.on) {
                Paint();
                return;
            }
        if (int i = Hit(); i != hot || scrolled) {
            hot = i;
            Glow();
        }
    }
    void Blink(bool on) {
        caretAt.on = on;
        if (caret.vis)
            caret.vis.IsVisible(on && caretAt.r.right > caretAt.r.left);
    }
    void Paint() {
        if (!win.hwnd)
            return;
        regs.clear();
        lamps.clear();
        watched.clear();
        caretAt = {};
        roll.draw = nullptr;
        slid = 0;
        clip = {0, 0, w, h};
        RECT b = Bounds();
        win.Paint(b.right - b.left, b.bottom - b.top, [&](Canvas& c) {
            paint(c);
            float o = .5f / at.scale;
            c.Stroke({o, o, w - o, h - o}, radius - o, T.edge, 1 / at.scale);
            if (T.dark && !g_hc.on)
                c.Stroke({-o, -o, w + o, h + o}, radius + o, C(0x000000, .35f), 1 / at.scale);
        }, at.scale);
        PaintRoll();
        hot = Hit();
        Glow();
        if (caretAt.r.right > caretAt.r.left) {
            caret.Show(win, at.scale, true, caretAt.r, caretAt.clip, 0, C(AccentColor()));
            Blink(caretAt.on);
        } else {
            caret.Hide();
        }
    }
    void Place(float nw, float nh, int nx, int ny) {
        w = nw;
        h = nh;
        x = nx;
        y = ny;
        RECT b = Bounds();
        int m = (int)(kMargin * at.scale), pw = b.right - b.left, ph = b.bottom - b.top;
        SetWindowPos(win.hwnd, nullptr, x - m, y - m, pw + 2 * m, ph + 2 * m, SWP_NOZORDER | SWP_NOACTIVATE);
        win.SetGlass((float)m, (float)m, (float)pw, (float)ph, radius * at.scale);
        win.content.Offset({(float)m, (float)m, 0});
        Shade(pw, ph, m);
    }
    // A sombra é uma imagem em nove partes, como a do Dock: os cantos são desenhados uma vez
    // e o meio se estica, para a altura mudar sem redesenhar as 17 camadas.
    void Shade(int pw, int ph, int m) {
        const float s = at.scale;
        float rad = radius * s;
        // Onde as bordas passam a ser retas.
        int side = (int)ceilf(m + rad) + 2, top = (int)ceilf(m + 8 * s + rad) + 2, bottom = (int)ceilf(m - 6 * s + rad) + 2;
        int sw = 2 * side + 8, sh = top + bottom + 8;
        bool nine = pw + 2 * m >= sw && ph + 2 * m >= sh;  // um painel minúsculo é desenhado inteiro
        float key = nine ? (radius * 1000 + s) * (T.dark ? -1 : 1) : 0;
        shadow.Size({(float)pw + 2 * m, (float)ph + 2 * m});
        if (g_hc.on) {  // um fundo opaco com contorno não tem sombra
            shadow.Brush(nullptr);
            shadowFor = 0;
            return;
        }
        if (nine && key == shadowFor)
            return;
        shadowFor = key;
        int iw = nine ? sw : pw + 2 * m, ih = nine ? sh : ph + 2 * m;
        shadowSurf.Draw(iw, ih, 1, [&](Canvas& c) {
            for (int i = 16; i >= 0; i--) {
                float e = i * 2.1f * s;
                c.Fill({m - e, m - e + 8 * s, iw - m + e, ih - m + e + 6 * s}, rad + e, C(0x020A18, T.dark ? .018f : .0115f));
            }
        });
        auto image = G->comp.CreateSurfaceBrush(shadowSurf.s);
        if (!nine) {
            shadow.Brush(image);
            return;
        }
        image.Stretch(wuc::CompositionStretch::Fill);  // exigido pelo NineGridBrush
        auto parts = G->comp.CreateNineGridBrush();
        parts.Source(image);
        parts.LeftInset((float)side);
        parts.RightInset((float)side);
        parts.TopInset((float)top);
        parts.BottomInset((float)bottom);
        shadow.Brush(parts);
    }
    // O que pertence à janela do painel, e não sobrevive a ela.
    void Forget() {
        shadowSurf = {};
        roll = {};
        shadowFor = 0;
        lamp = {};
        caret = {};
        lamps.clear();
        watched.clear();
    }
    void Show(float nw, float nh, int nx, int ny, bool focus);
    // Um painel já aberto passa a receber o teclado, para um campo de texto, ou o devolve.
    void TakeKeys(bool on);
    void Close() {
        if (win.hwnd)
            FadeOut(win);
        shadow = nullptr;
        Forget();
        regs.clear();
        down = {};
        pressed = dragging = false;
        hot = -1;
        mx = my = -1;
    }
};

std::vector<GlassWin> g_fading;

// Depois de um painel sair, o Direct2D e o driver ainda guardam o que usaram para desenhá-lo:
// dezenas de MB depois de rolar o Iniciar. Devolver custa pouco e o próximo painel recria.
static void ReleaseGraphics() {
    if (!G || !G->dev)
        return;
    G->dev->ClearResources(0);
    if (auto d = G->d3d.try_as<IDXGIDevice3>())
        d->Trim();
}

static void CALLBACK EndFade(HWND h, UINT, UINT_PTR id, DWORD) {
    KillTimer(h, id);
    for (size_t i = 0; i < g_fading.size(); i++)
        if (g_fading[i].hwnd == h) {
            GlassWin w = g_fading[i];
            g_fading.erase(g_fading.begin() + i);
            w.Destroy();
            if (g_fading.empty())
                ReleaseGraphics();
            return;
        }
}

static void FadeOut(GlassWin& win) {
    HWND h = win.hwnd;
    SetWindowLongPtrW(h, GWLP_USERDATA, 0);
    SetWindowLongW(h, GWL_EXSTYLE, GetWindowLongW(h, GWL_EXSTYLE) | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
    if (GetForegroundWindow() == h)
        SetForegroundWindow(TargetReady() ? g_fg : GetShellWindow());
    if (ReduceMotion()) {
        win.root.Opacity(0);
    } else {
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(1, 0);
        a.Duration(std::chrono::milliseconds(110));
        win.root.StartAnimation(L"Opacity", a);
    }
    g_fading.push_back(win);
    win = GlassWin();
    SetTimer(h, 99, 130, EndFade);
}

static LRESULT PanelProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    auto* p = (Panel*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (m == WM_NCHITTEST) {
        // A sombra em volta do painel não recebe o mouse. A do Iniciar cai sobre a parte
        // de cima do Dock e, sem isto, ficaria com os cliques dele.
        POINT pt{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
        RECT b = p && p->win.hwnd == h ? p->Bounds() : RECT{};
        return PtInRect(&b, pt) ? HTCLIENT : HTTRANSPARENT;
    }
    if (!p || p->win.hwnd != h)
        return DefWindowProcW(h, m, w, l);
    auto locate = [&](LPARAM pos) {
        p->mx = GET_X_LPARAM(pos) / p->at.scale - kMargin;
        p->my = GET_Y_LPARAM(pos) / p->at.scale - kMargin;
    };
    auto drag = [&] {
        auto f = p->down.drag;
        f(std::clamp((p->mx - p->down.r.left) / (p->down.r.right - p->down.r.left), 0.f, 1.f));
        p->Paint();
    };
    switch (m) {
        case WM_MOUSEACTIVATE:
            return p->key ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && p->lost)
                RunLater(p->lost);
            return 0;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            locate(l);
            if (p->dragging)
                drag();
            else
                p->Moved();
            return 0;
        }
        case WM_MOUSELEAVE:
            if (!p->dragging) {
                p->mx = p->my = -1;
                p->Moved();
            }
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            locate(l);
            int i = p->Hit();
            p->pressed = i >= 0;
            p->down = i >= 0 ? p->regs[i] : Region{};
            if (p->down.rolls)  // onde a região está agora
                p->down.r.top -= p->slid, p->down.r.bottom -= p->slid;
            if (p->down.drag) {
                p->dragging = true;
                SetCapture(h);
                drag();
            } else {
                p->Paint();
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            locate(l);
            if (p->dragging) {
                p->dragging = false;
                ReleaseCapture();
            }
            auto click = p->pressed && Inside(p->down.r, p->mx, p->my) ? p->down.click : nullptr;
            p->pressed = false;
            p->Paint();
            if (click)
                RunLater(click);
            return 0;
        }
        case WM_RBUTTONUP: {
            locate(l);
            int i = p->Hit();
            if (i >= 0 && p->regs[i].menu)
                RunLater(p->regs[i].menu);
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (p->wheel) {
                p->wheel(GET_WHEEL_DELTA_WPARAM(w) / 120.f);
                if (!p->roll.draw)  // a lista que rola se move sozinha, a cada quadro
                    p->Paint();
            }
            return 0;
        }
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_CHAR:
        case WM_TIMER:
            if (p->key)
                p->key(m, w);
            if (m != WM_SYSKEYDOWN)
                return 0;
            break;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void ForceForeground(HWND h) {
    // Uma entrada nossa libera a troca de janela ativa.
    INPUT in{INPUT_MOUSE};
    SendInput(1, &in, sizeof in);
    if (SetForegroundWindow(h) && GetForegroundWindow() == h)
        return;
    DWORD other = GetWindowThreadProcessId(GetForegroundWindow(), nullptr);
    AttachThreadInput(GetCurrentThreadId(), other, TRUE);
    BringWindowToTop(h);
    SetForegroundWindow(h);
    AttachThreadInput(GetCurrentThreadId(), other, FALSE);
}

void Panel::TakeKeys(bool on) {
    if (!win.hwnd)
        return;
    const LONG ex = GetWindowLongW(win.hwnd, GWL_EXSTYLE);
    SetWindowLongW(win.hwnd, GWL_EXSTYLE, on ? ex & ~WS_EX_NOACTIVATE : ex | WS_EX_NOACTIVATE);
    if (on)
        ForceForeground(win.hwnd);
    else if (GetForegroundWindow() == win.hwnd)
        SetForegroundWindow(TargetReady() ? g_fg : GetShellWindow());
}

void Panel::Show(float nw, float nh, int nx, int ny, bool focus) {
    HWND h_ = MakeWindow(L"MacUI.Panel", SafeProc<PanelProc>, focus ? kOverlayEx & ~WS_EX_NOACTIVATE : kOverlayEx, WS_POPUP, {nx, ny, nx + 1, ny + 1});
    win.Attach(h_);
    win.SetTint(T.panel);
    SetWindowLongPtrW(h_, GWLP_USERDATA, (LONG_PTR)this);
    at = primaryOnly ? g_screens[0] : g_at;
    Forget();
    shadow = G->comp.CreateSpriteVisual();
    win.root.Children().InsertAtBottom(shadow);
    Place(nw, nh, nx, ny);
    Paint();
    if (!ReduceMotion()) {
        auto ease = G->comp.CreateCubicBezierEasingFunction({.2f, .8f}, {.2f, 1});
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(0, 0);
        a.InsertKeyFrame(1, 1, ease);
        a.Duration(std::chrono::milliseconds(140));
        auto z = G->comp.CreateVector3KeyFrameAnimation();
        z.InsertKeyFrame(0, {.965f, .965f, 1});
        z.InsertKeyFrame(1, {1, 1, 1}, ease);
        z.Duration(std::chrono::milliseconds(190));
        win.root.CenterPoint({(w / 2 + kMargin) * at.scale, (h / 2 + kMargin) * at.scale, 0});
        win.root.StartAnimation(L"Opacity", a);
        win.root.StartAnimation(L"Scale", z);
    }
    SetWindowPos(h_, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (focus)
        ForceForeground(h_);
}
