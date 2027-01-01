////////////////////////////////////////////////////////////////////////////////
// Dock

static LRESULT PlainProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    return DefWindowProcW(h, m, w, l);
}

static double Millis() {
    static const double hz = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f.QuadPart / 1000.0;
    }();
    LARGE_INTEGER n;
    QueryPerformanceCounter(&n);
    return n.QuadPart / hz;
}

enum class Kind { Start, App, Sep, Trash };

struct DockItem {
    Kind kind = Kind::App;
    std::wstring key, token;
    AppPtr app;
    bool pinned = false, drawn = false;
    int badge = 0;  // notificações do app
    std::vector<HWND> windows;
    wuc::ContainerVisual box{nullptr};
    wuc::SpriteVisual vis{nullptr};
    wuc::SpriteVisual dot{nullptr};
    Surface surf;
    float x = 0, w = 0;  // posição e largura atuais, em pixels
    std::wstring Name() const {
        return kind == Kind::Start ? Tr(L"Iniciar", L"Start") : kind == Kind::Trash ? Tr(L"Lixeira", L"Recycle Bin") : app ? app->name : L"";
    }
};
using ItemPtr = std::shared_ptr<DockItem>;

struct Dock {
    GlassWin win;            // desenho, transparente a cliques
    HWND hit{};              // recebe o mouse
    wuc::ContainerVisual body{nullptr};
    wuc::SpriteVisual shadow{nullptr}, border{nullptr}, tip{nullptr}, dotProto{nullptr};
    Surface borderSurf, tipSurf, dotSurf, shadowSurf;
    std::vector<ItemPtr> items;
    int hot = -1, tipFor = -1;
    bool inside = false, trashFull = false, appbar = false;
    float mouseX = 0, mag = 0, slide = 0, slideTo = 0;  // slide: 0 visível, 1 oculto
    float slideFrom = 0;          // de onde a animação em curso partiu
    double slideAt = 0, magAt = 0;  // quando ela começou; quando foi o último quadro da ampliação
    bool sliding = false, magging = false;
    float left = 0, width = 0;
    Screen at;      // a tela em que o Dock está
    float fit = 1;  // encolhe os ícones quando eles não cabem na largura da tela
    int W = 0, H = 0;
    RECT hitRect{};
    std::wstring tipText;  // o que o balão diz agora
} D;

// Um ícone sendo arrastado: para outro lugar, ou para fora do Dock.
struct DockDrag {
    ItemPtr item;               // o que foi pressionado
    POINT from{};               // onde o botão desceu, na tela
    bool on = false;            // passou da distância de arraste do sistema
    bool out = false;           // longe do Dock
    bool removable = false;     // solto longe, sai do Dock
    bool stale = false;         // o Dock precisa ser relido quando o arraste acabar
    std::vector<ItemPtr> before;  // a ordem de antes, para o Esc
    GlassWin ghost;             // o ícone que acompanha o mouse
    HHOOK key{};
} g_drag;

// Arquivos arrastados de outro programa para cima do Dock.
struct DockDrop {
    std::vector<std::wstring> files;
    std::wstring hint;               // o que acontece ao soltar
    std::map<std::wstring, bool> can;  // quais apps abrem estes arquivos
    std::optional<bool> recyclable;    // dá para recuperar da Lixeira?
} g_drop;

// Miniaturas das janelas do app sob o mouse.
struct PeekCard {
    HWND window{};
    std::wstring title;
    HTHUMBNAIL thumb{};
    bool live = false;      // há miniatura; senão, o ícone do app
    bool minimized = false;
    Rect card{}, close{}, picture{};  // em unidades do painel
};
struct PeekPanel {
    GlassWin win;
    std::wstring key;     // o app à mostra
    std::wstring wanted;  // o app sob o mouse, à espera do tempo de parada
    std::vector<PeekCard> cards;
    int hot = -1;
    bool onClose = false;
    int more = 0;         // janelas que não couberam
    float anchor = 0;     // o meio do ícone, na tela do Dock
    float w = 0, h = 0;   // em unidades
    RECT rc{};
    HHOOK esc{};
} g_peek;
std::vector<HWND> g_closing;  // janelas a que se pediu para fechar

// Notificações por app: o número de cada uma e o app, só em memória.
std::map<uint32_t, std::wstring> g_noteApps;

static bool PeekShowing() { return g_peek.win.hwnd != nullptr; }
static bool PanelsOpen();
static void PeekRefresh();
static void ShellJob(std::function<void()> job);
static void DockDragCancel();
static bool AppHandles(const std::wstring& aumid, const std::wstring& ext);
static void AppActivate(const std::wstring& aumid, const std::vector<std::wstring>& files);
static void FilesToBin(const std::vector<std::wstring>& files);

static int BadgeCount(const DockItem& it) {
    if (!S.badges || it.kind != Kind::App || !it.app)
        return 0;
    int n = 0;
    for (auto& [id, app] : g_noteApps)
        n += app == it.key || FindAumid(app) == it.app;
    return n;
}

// Círculo vermelho com a contagem, no canto do ícone (área de 100 x 100).
static void DrawBadge(Canvas& c, int n) {
    std::wstring t = n > 99 ? L"99+" : std::to_wstring(n);
    const float h = 42, w = std::min(100.f, std::max(h, TextWidth(t, 27, 600) + 18));
    Rect r{100 - w, 0, 100, h};
    c.Fill(r, h / 2, g_hc.on ? C(AccentColor()) : C(0xFF3B30));
    c.Center(t, {r.left, r.top, r.right, r.bottom - 2}, 27, OnAccent(), 600);
}

static float IconPx() { return S.iconSize * D.at.scale * D.fit; }
static float DockPadY() { return IconPx() * .29f; }
static float DockHeight() { return IconPx() + DockPadY() * 2; }
static float DockMargin() { return 10 * D.at.scale; }

constexpr int kDockIconPx = 256, kStartIconPx = 128;
static void AskIcon(const AppPtr& a, int size);

// O desenho de um ícone, numa área de 100 x 100.
static void PaintDockIcon(Canvas& c, DockItem& it) {
    if (it.kind == Kind::Start)
        DrawStart(c);
    else if (it.kind == Kind::Trash)
        DrawTrash(c, D.trashFull);
    else if (!it.app || !DrawKnownApp(c, it.app->key)) {
        if (it.app && !it.app->icon && it.app->dockIcon == App::Asked)
            c.Plate(kTile, kTileR, T.off);
        else
            DrawAppTile(c, it.app ? it.app->icon.get() : nullptr);
    }
    if (it.badge > 0)
        DrawBadge(c, it.badge);
}

static void DrawItem(DockItem& it) {
    float px = IconPx() * S.magnification / 100;
    if (it.kind == Kind::Sep) {
        it.surf.Draw(4, (int)DockHeight(), 1, [&](Canvas& c) {
            float h = DockHeight();
            c.dc->FillRectangle({1, h * .2f, 1 + std::max(1.f, D.at.scale), h * .8f}, c.Brush(Ink(C(0x0A2A5A, .35f))).get());
        });
        it.vis.Size({4, DockHeight()});
    } else {
        // O ícone vem de outra thread, para um ícone lento não travar o Dock. Até lá, um
        // bloco neutro do mesmo tamanho.
        if (it.kind == Kind::App && it.app && !it.app->icon && it.app->dockIcon == App::NotAsked && !KnownApp(it.app->key)) {
            it.app->dockIcon = App::Asked;
            AskIcon(it.app, kDockIconPx);
        }
        it.surf.Draw((int)ceilf(px), (int)ceilf(px), px / 100, [&](Canvas& c) { PaintDockIcon(c, it); });
        it.vis.Size({ceilf(px), ceilf(px)});
    }
    auto br = G->comp.CreateSurfaceBrush(it.surf.s);
    br.BitmapInterpolationMode(wuc::CompositionBitmapInterpolationMode::Linear);
    it.vis.Brush(br);
    it.drawn = true;
}

static void DockLayout();
static bool ReduceMotion();

////////////////////////////////////////////////////////////////////////////////
// Animações do Dock
//
// Esconder e mostrar é uma animação do compositor, que roda na taxa da tela sem a interface.
// A interface conhece a curva e sabe onde o Dock está sem perguntar, para mover a área que
// recebe o mouse. A ampliação (como a rolagem do Iniciar) é calculada pela interface a cada
// quadro do compositor, avisada por uma thread que só existe enquanto algo se anima.

constexpr double kSlideMs = 380;
static const winrt::Windows::Foundation::Numerics::float2 kSlideEase1{.12f, .87f}, kSlideEase2{.5f, 1};

// A mesma curva de Bézier que o compositor segue: quanto do caminho já foi feito em `t`.
static float SlideEase(float t) {
    auto at = [](float u, float a, float b) { return 3 * (1 - u) * (1 - u) * u * a + 3 * (1 - u) * u * u * b + u * u * u; };
    float lo = 0, hi = 1;
    for (int i = 0; i < 20; i++) {
        float mid = (lo + hi) / 2;
        (at(mid, kSlideEase1.x, kSlideEase2.x) < t ? lo : hi) = mid;
    }
    return at((lo + hi) / 2, kSlideEase1.y, kSlideEase2.y);
}

static float SlideNow() {
    if (!D.sliding)
        return D.slideTo;
    float t = (float)std::clamp((Millis() - D.slideAt) / kSlideMs, 0., 1.);
    return D.slideFrom + (D.slideTo - D.slideFrom) * SlideEase(t);
}

static float SlideDistance() { return DockHeight() + DockMargin() * 2; }

// Atualiza a área que recebe o mouse e marca a próxima vez que ela muda: quando o Dock passa
// da metade do caminho e quando para.
static void SlideStep() {
    KillTimer(g_ctl, TIMER_SLIDE);
    if (!D.sliding)
        return;
    double done = Millis() - D.slideAt;
    D.sliding = done < kSlideMs;
    DockLayout();
    if (!D.sliding)
        return;
    double next = kSlideMs;
    if ((D.slideFrom - .5f) * (D.slideTo - .5f) < 0) {
        float want = (.5f - D.slideFrom) / (D.slideTo - D.slideFrom), lo = 0, hi = 1;
        for (int i = 0; i < 16; i++) {
            float mid = (lo + hi) / 2;
            (SlideEase(mid) < want ? lo : hi) = mid;
        }
        if (hi * kSlideMs >= done)
            next = hi * kSlideMs;
    }
    SetTimer(g_ctl, TIMER_SLIDE, (UINT)std::max(next - done + 1, 1.), nullptr);
}

// Interrompida no meio do caminho, a animação nova parte de onde o Dock está.
static void SlideTo(float to) {
    if (D.slideTo == to)
        return;
    D.slideFrom = SlideNow();
    D.slideTo = to;
    D.sliding = !ReduceMotion();
    if (!D.sliding) {
        KillTimer(g_ctl, TIMER_SLIDE);
        DockLayout();
        return;
    }
    D.slideAt = Millis();
    auto a = G->comp.CreateScalarKeyFrameAnimation();
    a.InsertKeyFrame(1, to * SlideDistance(), G->comp.CreateCubicBezierEasingFunction(kSlideEase1, kSlideEase2));
    a.Duration(std::chrono::milliseconds((int)kSlideMs));
    D.body.StartAnimation(L"Offset.Y", a);
    SlideStep();
}

// Relógio dos quadros. O número é ímpar enquanto há uma thread avisando.
std::atomic<unsigned> g_frameRun;
std::atomic<bool> g_framePosted;
HANDLE g_frameThread;

static DWORD WINAPI FrameThread(void* p) {
    unsigned run = (unsigned)(UINT_PTR)p;
    // Do Windows 11. Sem ela, DwmFlush, que também espera o próximo quadro.
    static const auto clock = (DWORD(WINAPI*)(UINT, const HANDLE*, DWORD))GetProcAddress(
        LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "DCompositionWaitForCompositorClock");
    const HANDLE none = nullptr;  // nenhum evento próprio, mas a função exige a lista
    int hurried = 0;
    while (g_frameRun == run) {
        double before = Millis();
        // Com o relógio falhando, como com a tela apagada, o DwmFlush leva mais de meio segundo:
        // um intervalo curto faz as animações terminarem no tempo delas.
        if (clock ? clock(0, &none, 100) != 0 : FAILED(DwmFlush()))
            Sleep(8);
        // Várias esperas seguidas sem esperar nada: não há quadros, e não é para girar à toa.
        hurried = Millis() - before < .5 ? hurried + 1 : 0;
        if (hurried > 8)
            Sleep(8);
        // Um aviso de cada vez: a interface atrasada não acumula quadros.
        if (g_frameRun == run && !g_framePosted.exchange(true))
            PostMessageW(g_ctl, WM_APP_FRAME, 0, 0);
    }
    return 0;
}

static void StopFrames() {
    if (g_frameRun & 1)
        ++g_frameRun;
}

static bool StartFrames() {
    if (g_frameRun & 1)
        return true;
    unsigned run = ++g_frameRun;
    if (g_frameThread)
        CloseHandle(g_frameThread);  // a anterior sai sozinha no próximo quadro
    g_framePosted = false;
    g_frameThread = CreateThread(nullptr, 0, FrameThread, (void*)(UINT_PTR)run, 0, nullptr);
    if (!g_frameThread)
        ++g_frameRun;
    return g_frameThread != nullptr;
}

static float MagTarget() { return D.inside && D.slideTo == 0 && !g_drag.on ? 1.f : 0.f; }

// Depois de mudar o que o Dock deve mostrar: liga os quadros se a ampliação precisa andar.
static void Magnify() {
    if (D.mag == MagTarget())
        return;
    if (ReduceMotion() || !StartFrames()) {
        D.mag = MagTarget();
        D.magging = false;
        DockLayout();
    } else if (!D.magging) {
        D.magging = true;
        D.magAt = Millis();
    }
}

// Um quadro da ampliação. Devolve se ela continua.
static bool DockFrame() {
    if (!D.magging)
        return false;
    double now = Millis();
    float dt = (float)std::clamp((now - D.magAt) / 1000, 0., .05), to = MagTarget();
    D.magAt = now;
    D.mag += (to - D.mag) * (1 - expf(-dt * 16));
    if (ReduceMotion() || fabsf(to - D.mag) < .004f) {
        D.mag = to;
        D.magging = false;
    }
    DockLayout();
    return D.magging;
}

static void PaintTip() {
    const bool dropping = !g_drop.files.empty();
    int i = D.inside && !P.win.hwnd && !g_drag.on && !PeekShowing() && (D.mag > .3f || dropping) ? D.hot : -1;
    if (i >= (int)D.items.size() || (i >= 0 && D.items[i]->kind == Kind::Sep))
        i = -1;
    if (i < 0) {
        D.tipFor = -1;
        D.tip.IsVisible(false);
        return;
    }
    auto& it = *D.items[i];
    const std::wstring text = dropping && !g_drop.hint.empty() ? g_drop.hint : it.Name();
    float tw = TextWidth(text, 13.5f) + 24, th = 28;
    if (D.tipFor != i || D.tipText != text) {
        D.tipFor = i;
        D.tipText = text;
        D.tipSurf.Draw((int)ceilf(tw * D.at.scale), (int)ceilf(th * D.at.scale), D.at.scale, [&](Canvas& c) {
            c.Fill({.5f, .5f, tw - .5f, th - .5f}, 7, Ground(T.dark ? C(0x2E323A, .96f) : C(0xF7F9FC, .96f)));
            c.Stroke({.5f, .5f, tw - .5f, th - .5f}, 7, Ink(C(0x000000, .12f)));
            c.Center(text, {0, 0, tw, th - 1}, 13.5f, T.text);
        });
        D.tip.Size({(float)D.tipSurf.w, (float)D.tipSurf.h});
        D.tip.Brush(G->comp.CreateSurfaceBrush(D.tipSurf.s));
        D.tip.IsVisible(true);
    }
    float top = D.H - DockMargin() - DockPadY() - it.w - (th + 10) * D.at.scale;
    D.tip.Offset({roundf(std::clamp(it.x + it.w / 2 - D.tipSurf.w / 2.f, 4.f, std::max(4.f, D.W - D.tipSurf.w - 4.f))), roundf(top), 0});
}

static void PlaceEdges();
static void ShowEdges();

static void DockLayout() {
    if (!D.win.hwnd || D.items.empty())
        return;
    const float icon = IconPx(), gap = icon * .35f, padX = icon * .3f, sepW = 2 * D.at.scale;
    const float range = 2.4f * (icon + gap), k = (S.magnification / 100.f - 1) * D.mag;
    const size_t n = D.items.size();
    std::vector<float> base(n), w(n);
    float total = 0;
    // O ícone arrastado para longe não ocupa lugar: os outros fecham o vão.
    auto gone = [&](size_t i) { return g_drag.out && g_drag.removable && D.items[i] == g_drag.item; };
    for (size_t i = 0; i < n; i++) {
        base[i] = total;
        w[i] = D.items[i]->kind == Kind::Sep ? sepW : gone(i) ? -gap : icon;
        total += w[i] + (i + 1 < n ? gap : 0);
    }
    float x0 = (D.W - total) / 2, m = D.mouseX - x0;
    float big = 0;
    std::vector<float> nx(n), nw(n);
    for (size_t i = 0; i < n; i++) {
        float d = fabsf(m - (base[i] + w[i] / 2)) / range;
        float f = D.items[i]->kind != Kind::Sep && !gone(i) && d < 1 ? powf(cosf(d * 3.14159265f / 2), 2) : 0;
        nw[i] = w[i] * (1 + k * f);
        nx[i] = big;
        big += nw[i] + (i + 1 < n ? gap : 0);
    }
    // Mantém sob o mouse o mesmo ponto que estava ali sem ampliação.
    float start = x0 - (big - total) / 2;
    if (k > 0 && m > 0 && m < total) {
        for (size_t i = 0; i < n; i++) {
            float cell = w[i] + gap;
            if (m < base[i] + cell || i + 1 == n) {
                float t = (m - base[i]) / cell;
                start = D.mouseX - (nx[i] + t * (nw[i] + gap));
                break;
            }
        }
    }
    const float H = DockHeight(), bottom = D.H - DockMargin(), padY = DockPadY();
    D.left = start - padX;
    D.width = big + padX * 2;
    float r = icon * .46f;
    D.win.SetGlass(D.left, bottom - H, D.width, H, r);
    D.shadow.Offset({D.left - 40 * D.at.scale, bottom - H - 40 * D.at.scale, 0});
    D.shadow.Size({D.width + 80 * D.at.scale, H + 80 * D.at.scale});
    D.border.Offset({D.left, bottom - H, 0});
    D.border.Size({D.width, H});

    float tallest = 0;
    D.hot = -1;
    for (size_t i = 0; i < n; i++) {
        auto& it = *D.items[i];
        it.x = start + nx[i];
        it.w = nw[i];
        tallest = std::max(tallest, it.kind == Kind::Sep ? 0 : it.w);
        if (D.inside && D.mouseX >= it.x - gap / 2 && D.mouseX < it.x + it.w + gap / 2)
            D.hot = (int)i;
        const bool dragged = g_drag.on && D.items[i] == g_drag.item;
        if (dragged && it.dot)
            it.dot.IsVisible(false);
        if (!it.box || gone(i))
            continue;
        if (it.kind == Kind::Sep) {
            it.box.Offset({roundf(it.x), bottom - H, 0});
        } else {
            float z = it.w / it.vis.Size().x;
            it.box.Scale({z, z, 1});
            it.box.Offset({it.x, bottom - padY - it.w, 0});
        }
        if (it.dot) {
            it.dot.IsVisible(S.indicators && !it.windows.empty() && !dragged);
            it.dot.Offset({roundf(it.x + it.w / 2 - it.dot.Size().x / 2), roundf(bottom - padY * .5f - it.dot.Size().y / 2), 0});
        }
    }
    // Durante o esconder ou mostrar quem move o corpo é o compositor.
    D.slide = SlideNow();
    if (!D.sliding)
        D.body.Offset({0, D.slide * SlideDistance(), 0});
    PaintTip();

    // Janela que recebe o mouse: acompanha o Dock e cresce com a ampliação.
    RECT hr;
    int top = D.at.mon.bottom - D.H;
    if (D.slide > .5f) {
        hr = {D.at.mon.left + (int)D.left, D.at.mon.bottom - (int)ceilf(2 * D.at.scale), D.at.mon.left + (int)(D.left + D.width), D.at.mon.bottom};
    } else {
        float y = bottom - std::max(H, D.inside ? padY + tallest : 0.f);
        hr = {D.at.mon.left + (int)D.left, top + (int)y, D.at.mon.left + (int)(D.left + D.width), D.inside ? D.at.mon.bottom : top + (int)bottom};
    }
    if (!EqualRect(&hr, &D.hitRect)) {
        D.hitRect = hr;
        SetWindowPos(D.hit, nullptr, hr.left, hr.top, hr.right - hr.left, hr.bottom - hr.top, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    PlaceEdges();
}

static bool ForegroundCoversDock() {
    HWND h = GetForegroundWindow();
    RECT r, dock{D.at.mon.left + (int)D.left, D.at.mon.bottom - (int)(DockHeight() + DockMargin()), D.at.mon.left + (int)(D.left + D.width), D.at.mon.bottom}, both;
    if (!h || IsDesktop(h) || IsIconic(h) || !IsWindowVisible(h) || FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)))
        return false;
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    return pid != GetCurrentProcessId() && IntersectRect(&both, &r, &dock);
}

// "Efeitos de animação" desligado no Windows: tudo muda de estado sem movimento.
static bool ReduceMotion() {
    BOOL on = TRUE;
    return SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0) && !on;
}

static void UpdateDockVisibility() {
    if (!D.win.hwnd)
        return;
    // Com o nosso Iniciar aberto, o Dock fica à mostra logo abaixo dele. Os painéis do
    // próprio Windows abrem no lugar do Dock, então ele sai da frente.
    const bool full = Covered(D.at);
    bool hide = full || g_flyoutOpen;
    if (g_drag.on && full)
        DockDragCancel();
    if (PeekShowing() && (hide || P.win.hwnd || PanelsOpen()))
        PeekClose();
    // Um menu ou o Iniciar de outra tela não seguram o Dock.
    const bool menu = P.win.hwnd && SameScreen(P.at, D.at);
    if (!hide && !StartOn(D.at) && !D.inside && !menu && !PeekShowing() && !g_drag.on)
        hide = S.dockMode == L"autohide" || (S.dockMode == L"smart" && ForegroundCoversDock());
    SlideTo(hide ? 1.f : 0.f);
    Magnify();
    ShowWindow(D.hit, full ? SW_HIDE : SW_SHOWNOACTIVATE);
    ShowEdges();
}

static void Bounce(DockItem& it) {
    if (ReduceMotion())
        return;
    auto a = G->comp.CreateScalarKeyFrameAnimation();
    float h = it.vis.Size().y * .4f;
    auto up = G->comp.CreateCubicBezierEasingFunction({.2f, .6f}, {.4f, 1});
    auto down = G->comp.CreateCubicBezierEasingFunction({.6f, 0}, {.8f, .4f});
    a.InsertKeyFrame(.5f, -h, up);
    a.InsertKeyFrame(1, 0, down);
    a.Duration(std::chrono::milliseconds(560));
    a.IterationCount(3);
    it.vis.StartAnimation(L"Offset.Y", a);
}

static BOOL CALLBACK CollectAppWindow(HWND h, LPARAM p) {
    if (IsAppWindow(h))
        ((std::vector<HWND>*)p)->push_back(h);
    return TRUE;
}

static std::vector<HWND> ZOrderedAppWindows() {
    std::vector<HWND> v;
    EnumWindows(CollectAppWindow, (LPARAM)&v);
    return v;
}

static std::vector<HWND> AppWindows(const std::wstring& key) {
    std::vector<HWND> r;
    for (HWND h : ZOrderedAppWindows())
        if (auto a = ResolveWindow(h); a && a->key == key)
            r.push_back(h);
    return r;
}

std::map<std::wstring, std::vector<std::wstring>> g_lists;  // só este processo as grava

static std::vector<std::wstring> StoredList(PCWSTR name) {
    if (auto i = g_lists.find(name); i != g_lists.end())
        return i->second;
    std::vector<std::wstring> v;
    std::vector<WCHAR> b(32768);
    Wh_GetStringValue(name, b.data(), b.size());
    std::wstring s = b.data();
    for (size_t i = 0; i < s.size();) {
        size_t e = std::min(s.find(L'|', i), s.size());
        if (e > i)
            v.push_back(s.substr(i, e - i));
        i = e + 1;
    }
    g_lists[name] = v;
    return v;
}

static void StoreList(PCWSTR name, const std::vector<std::wstring>& v) {
    std::wstring s;
    for (auto& i : v)
        s += i + L"|";
    g_lists[name] = v;
    Wh_SetStringValue(name, s.c_str());
}

// Quantas vezes cada app foi aberto pelo MacUI, para os mais usados virem primeiro na busca.
// Fica só no computador, com a identidade do app e a contagem: nada do que é digitado. Com o
// rastreamento de apps desligado no Windows, nada é contado, e o que havia é apagado.
static bool UsageAllowed() {
    return RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Start_TrackProgs", 1) != 0;
}

static std::map<std::wstring, int> AppUses() {
    std::map<std::wstring, int> r;
    auto v = StoredList(L"appUse");  // "contagem app"
    if (!UsageAllowed()) {
        if (!v.empty())
            StoreList(L"appUse", {});
        return r;
    }
    for (auto& e : v)
        if (size_t p = e.find(L' '); p != e.npos)
            r[e.substr(p + 1)] = std::clamp(_wtoi(e.c_str()), 1, 1000);
    return r;
}

static void CountUse(const std::wstring& key) {
    if (key.empty() || key.size() > 300 || key.find(L'|') != key.npos || !UsageAllowed())
        return;
    auto uses = AppUses();
    // Passado o teto, tudo cai pela metade: o que deixou de ser usado perde a vez.
    if (++uses[key] > 40)
        for (auto& u : uses)
            u.second /= 2;
    std::vector<std::pair<int, std::wstring>> v;
    for (auto& u : uses)
        if (u.second > 0)
            v.push_back({u.first == key ? 2000 : u.second, std::to_wstring(u.second) + L" " + u.first});
    std::stable_sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.first > b.first; });
    std::vector<std::wstring> keep;
    for (auto& e : v)
        if (keep.size() < 60)
            keep.push_back(e.second);
    StoreList(L"appUse", keep);
}

static bool Contains(const std::vector<std::wstring>& v, const std::wstring& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

static AppPtr AppFromToken(const std::wstring& t) {
    static const std::map<std::wstring, std::vector<PCWSTR>> known = {
        {L"explorer", {L"Microsoft.Windows.Explorer"}},
        {L"edge", {L"MSEdge"}},
        {L"word", {L"Microsoft.Office.WINWORD.EXE.15"}},
        {L"excel", {L"Microsoft.Office.EXCEL.EXE.15"}},
        {L"copilot", {L"Microsoft.Copilot_8wekyb3d8bbwe!App", L"Microsoft.MicrosoftOfficeHub_8wekyb3d8bbwe!Microsoft.MicrosoftOfficeHub"}},
        {L"store", {L"Microsoft.WindowsStore_8wekyb3d8bbwe!App"}},
        {L"settings", {L"windows.immersivecontrolpanel_cw5n1h2txyewy!microsoft.windows.immersivecontrolpanel"}},
        {L"terminal", {L"Microsoft.WindowsTerminal_8wekyb3d8bbwe!App"}},
        {L"photos", {L"Microsoft.Windows.Photos_8wekyb3d8bbwe!App"}},
    };
    if (auto k = known.find(Lower(t)); k != known.end()) {
        for (auto id : k->second)
            if (auto a = FindAumid(id))
                return a;
        return nullptr;
    }
    if (auto a = FindAumid(t))
        return a;
    WCHAR p[MAX_PATH]{};
    ExpandEnvironmentStringsW(t.c_str(), p, MAX_PATH);
    return AppFromExe(p);
}

std::vector<BYTE> g_pinsData;  // a lista de fixados já lida

// Os fixados da barra de tarefas, na ordem em que estão nela. A lista oficial fica
// no registro e inclui os apps da Store, que não criam atalho na pasta TaskBar.
// Cada item é um byte, o tamanho e o identificador do shell; 0xFF termina.
static std::vector<AppPtr> TaskbarPins() {
    constexpr PCWSTR key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband";
    static std::vector<AppPtr> cache;
    DWORD cb = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY, nullptr, nullptr, &cb) || !cb)
        return {};
    std::vector<BYTE> data(cb);
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY, nullptr, data.data(), &cb))
        return {};
    data.resize(cb);
    if (data == g_pinsData)
        return cache;
    std::vector<AppPtr> v;
    for (size_t i = 0; i + 5 < data.size() && data[i] != 0xFF;) {
        DWORD size;
        memcpy(&size, &data[i + 1], sizeof size);
        if (size < 2 || size > data.size() - i - 5)
            break;
        std::vector<BYTE> id(data.begin() + i + 5, data.begin() + i + 5 + size);
        i += 5 + size;
        com_ptr<IShellItem2> it;
        if (FAILED(SHCreateItemFromIDList((PCIDLIST_ABSOLUTE)id.data(), IID_PPV_ARGS(it.put()))))
            continue;
        AppPtr a = FindAumid(PropStr(it.get(), kPropAumid));
        if (!a)
            if (std::wstring t = PropStr(it.get(), kPropTarget); !t.empty())
                a = AppFromExe(t);
        if (a)
            v.push_back(a);
    }
    g_pinsData = std::move(data);
    cache = v;
    return v;
}

static std::wstring UserSid() {
    std::wstring s;
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok))
        return s;
    alignas(TOKEN_USER) BYTE buf[256];
    DWORD cb = sizeof buf;
    PWSTR sid = nullptr;
    if (GetTokenInformation(tok, TokenUser, buf, cb, &cb) && ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) {
        s = sid;
        LocalFree(sid);
    }
    CloseHandle(tok);
    return s;
}

// Consultar a Lixeira lê um arquivo por item apagado e pode acordar discos parados. Por
// isso roda em outra thread e, a menos que `force` peça, só quando a pasta dela mudou.
// Uma lixeira do usuário: a pasta dele na unidade e quando ela mudou pela última vez.
struct TrashBin {
    std::wstring folder;
    ULONGLONG changed;
    // Só a unidade do Windows é vigiada: manter uma pasta aberta em um disco externo
    // impediria a remoção segura dele.
    bool watch;
};

static std::vector<TrashBin> ReadTrashBins() {
    static const std::wstring sid = UserSid();
    WCHAR windows[MAX_PATH]{};
    GetWindowsDirectoryW(windows, MAX_PATH);
    std::vector<TrashBin> out;
    DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        std::wstring root = std::wstring(1, (WCHAR)(L'A' + i)) + L":\\";
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (drives >> i & 1 && GetDriveTypeW(root.c_str()) == DRIVE_FIXED && GetFileAttributesExW((root + L"$Recycle.Bin\\" + sid).c_str(), GetFileExInfoStandard, &fa))
            out.push_back({root + L"$Recycle.Bin\\" + sid, (ULONGLONG)fa.ftLastWriteTime.dwHighDateTime << 32 | fa.ftLastWriteTime.dwLowDateTime,
                           towupper(windows[0]) == root[0]});
    }
    return out;
}

static void CheckTrash(bool force);
static void WatchTrash(const std::vector<TrashBin>& bins);

std::vector<HWND> g_appWindows;  // as que o Dock já conhece

// No modo sempre visível, reserva o espaço que o Dock ocupa de fato.
static void SetDockSpace() {
    if (!D.appbar)
        return;
    APPBARDATA d{sizeof d};
    d.hWnd = D.hit;
    d.uEdge = ABE_BOTTOM;
    d.rc = {D.at.mon.left, D.at.mon.bottom - (int)(DockHeight() + DockMargin() * 1.5f), D.at.mon.right, D.at.mon.bottom};
    SHAppBarMessage(ABM_SETPOS, &d);
}

static void PaintDockFrame();
static void SetDockInsets();
static float DockFit();

static void RefreshDock() {
    std::erase_if(g_resolved, [](auto& i) { return !IsWindow(i.first); });
    if (!D.win.hwnd)
        return;
    if (g_drag.on) {  // o que está sendo arrastado não muda de lugar sozinho
        g_drag.stale = true;
        return;
    }
    std::vector<ItemPtr> old = std::move(D.items), next;
    auto add = [&](Kind kind, const std::wstring& key, AppPtr app, bool pinned) -> ItemPtr {
        for (auto& i : next)
            if (i->key == key)
                return i;
        for (auto& i : old)
            if (i->key == key) {
                i->pinned = pinned;
                i->windows.clear();
                next.push_back(i);
                return i;
            }
        auto i = std::make_shared<DockItem>();
        i->kind = kind;
        i->key = key;
        i->app = app;
        if (app && app->dockIcon == App::NoIcon)
            app->dockIcon = App::NotAsked;  // um item novo tenta de novo
        i->pinned = pinned;
        next.push_back(i);
        return i;
    };
    auto extra = StoredList(L"dockPinned"), removed = StoredList(L"dockRemoved");
    auto pin = [&](AppPtr a) {
        if (a && !Contains(removed, a->key))
            add(Kind::App, a->key, a, true);
    };
    for (auto& t : S.dockApps) {
        if (Lower(t) == L"start")
            add(Kind::Start, L":start", nullptr, true);
        else
            pin(AppFromToken(t));
    }
    if (S.taskbarPins)
        for (auto& a : TaskbarPins())
            pin(a);
    for (auto& k : extra) {
        auto i = Db.byAumid.find(k);
        pin(i != Db.byAumid.end() ? i->second : AppFromExe(k));
    }
    // Depois do primeiro arraste, a ordem é a do MacUI: o que apareceu depois vai para o fim.
    if (auto order = StoredList(L"dockOrder"); !order.empty()) {
        auto at = [&](const ItemPtr& i) { return std::find(order.begin(), order.end(), i->key) - order.begin(); };
        std::stable_sort(next.begin(), next.end(), [&](const ItemPtr& a, const ItemPtr& b) { return at(a) < at(b); });
    }
    std::vector<ItemPtr> running;
    auto wins = ZOrderedAppWindows();
    for (auto w = wins.rbegin(); w != wins.rend(); ++w) {
        auto a = ResolveWindow(*w);
        if (!a)
            continue;
        ItemPtr it;
        for (auto& i : next)
            if (i->key == a->key)
                it = i;
        if (!it && S.runningApps)
            it = add(Kind::App, a->key, a, false);
        if (it)
            it->windows.insert(it->windows.begin(), *w);
    }
    g_appWindows = std::move(wins);
    // Apps abertos mantêm a ordem em que apareceram.
    std::stable_sort(next.begin(), next.end(), [&](const ItemPtr& a, const ItemPtr& b) {
        auto rank = [&](const ItemPtr& i) {
            if (i->pinned)
                return -1;
            auto p = std::find(old.begin(), old.end(), i);
            return p == old.end() ? INT_MAX : (int)(p - old.begin());
        };
        return rank(a) < rank(b);
    });
    add(Kind::Sep, L":sep", nullptr, true);
    add(Kind::Trash, L":trash", nullptr, true);
    for (auto& i : old)
        if (std::find(next.begin(), next.end(), i) == next.end() && i->box) {
            D.body.Children().Remove(i->box);
            if (i->dot)
                D.body.Children().Remove(i->dot);
        }
    D.items = std::move(next);
    if (float fit = DockFit(); fabsf(fit - D.fit) > .005f) {
        D.fit = fit;
        PaintDockFrame();
        SetDockInsets();
        SetDockSpace();
        for (auto& i : D.items)
            i->drawn = false;
    }
    for (auto& i : D.items) {
        if (int n = BadgeCount(*i); n != i->badge) {
            i->badge = n;
            i->drawn = false;
        }
        if (!i->box) {
            i->box = G->comp.CreateContainerVisual();
            i->vis = G->comp.CreateSpriteVisual();
            i->box.Children().InsertAtTop(i->vis);
            D.body.Children().InsertBelow(i->box, D.tip);
            if (i->kind == Kind::App) {
                i->dot = G->comp.CreateSpriteVisual();
                i->dot.Size({(float)D.dotSurf.w, (float)D.dotSurf.h});
                i->dot.Brush(G->comp.CreateSurfaceBrush(D.dotSurf.s));
                D.body.Children().InsertBelow(i->dot, D.tip);
            }
        }
        if (!i->drawn)
            DrawItem(*i);
    }
    D.tipFor = -1;
    DockLayout();
    PeekRefresh();
}

// As contagens mudaram: redesenha só os ícones que mudaram.
static void BadgeApply() {
    for (auto& i : D.items)
        if (int n = BadgeCount(*i); n != i->badge) {
            i->badge = n;
            if (i->drawn)
                DrawItem(*i);
        }
}

static void DockClick(ItemPtr it) {
    PeekClose();
    if (it->badge)  // o que for lido no app sai do número sem esperar a próxima leitura
        SetTimer(g_ctl, TIMER_BADGE, 3000, nullptr);
    switch (it->kind) {
        case Kind::Start:
            if (S.startMenu)
                ToggleStart(false);
            else
                SendChord({VK_LWIN});
            return;
        case Kind::Trash:
            Open(L"shell:RecycleBinFolder");
            return;
        case Kind::Sep:
            return;
        case Kind::App:
            break;
    }
    auto w = AppWindows(it->key);
    if (w.empty()) {
        Bounce(*it);
        CountUse(it->app->key);
        Open(it->app->parse);
        return;
    }
    // Uma janela minimizada pode continuar em primeiro plano, se não houver outra para
    // assumir o lugar dela.
    HWND fg = GetForegroundWindow();
    if (IsIconic(fg) || std::find(w.begin(), w.end(), fg) == w.end())
        ActivateWindow(w.front());
    else if (w.size() == 1)
        ShowWindowAsync(fg, SW_MINIMIZE);
    else
        ActivateWindow(w.back());  // alterna entre as janelas do app
}

static void PinToDock(const std::wstring& key, bool on) {
    auto a = StoredList(L"dockPinned"), r = StoredList(L"dockRemoved");
    std::erase(a, key);
    std::erase(r, key);
    (on ? a : r).push_back(key);
    StoreList(L"dockPinned", a);
    StoreList(L"dockRemoved", r);
    if (auto o = StoredList(L"dockOrder"); !on && std::erase(o, key))  // se voltar, vai para o fim
        StoreList(L"dockOrder", o);
    RefreshDock();
}

static void DockMenu(ItemPtr it) {
    Menu m;
    const MenuItem sep{};
    if (it->kind == Kind::Start) {
        m = {{Tr(L"Sobre o Windows", L"About Windows"), L"", OpenAbout}, Go(Tr(L"Ajustes do Sistema…", L"System Settings…"), L"ms-settings:"), {Tr(L"Menu de Energia", L"Power User Menu"), L"Win+X", [] { SendChord({VK_LWIN, 'X'}); }}};
    } else if (it->kind == Kind::Trash) {
        m = {Go(Tr(L"Abrir", L"Open"), L"shell:RecycleBinFolder"), sep, {Tr(L"Esvaziar Lixeira…", L"Empty Recycle Bin…"), L"", [] {
                 // Sem flags: o próprio Windows pede a confirmação.
                 std::thread([] { ComThread com; SHEmptyRecycleBinW(nullptr, nullptr, 0); PostMessageW(g_ctl, WM_APP_REFRESH, 0, 0); }).detach();
             }, D.trashFull}};
    } else if (it->kind == Kind::App) {
        auto wins = AppWindows(it->key);
        for (HWND h : wins)
            m.push_back({TitleOf(h), L"", [h] { ActivateWindow(h); }, true, h == g_fg});
        m.push_back(sep);
        m.push_back({wins.empty() ? Tr(L"Abrir", L"Open") : Tr(L"Abrir Outra Janela", L"Open Another Window"), L"", [p = it->app->parse, key = it->app->key] {
            CountUse(key);
            Open(p);
        }});
        m.push_back({Tr(L"Manter no Dock", L"Keep in Dock"), L"", [key = it->key, on = it->pinned] { PinToDock(key, !on); }, true, it->pinned});
        if (!wins.empty()) {
            m.push_back(sep);
            m.push_back({Tr(L"Ocultar", L"Hide"), L"", [wins] { for (HWND h : wins) ShowWindowAsync(h, SW_MINIMIZE); }});
            m.push_back({Tr(L"Encerrar", L"Quit"), L"", [key = it->key] { CloseAll(key); }});
        }
    }
    if (m.empty())
        return;
    OpenPopup(m, D.at.mon.left + (int)(it->x + it->w / 2), D.at.mon.bottom - (int)(DockMargin() + DockHeight() + 8 * D.at.scale), 1000 + D.hot, true);
}
