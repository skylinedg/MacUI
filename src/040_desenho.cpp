static DWORD RegDword(PCWSTR key, PCWSTR name, DWORD def) {
    DWORD v = def, cb = sizeof v;
    RegGetValueW(HKEY_CURRENT_USER, key, name, RRF_RT_REG_DWORD, nullptr, &v, &cb);
    return v;
}

constexpr PCWSTR kPersonalize = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

static bool SystemDark() {
    return !RegDword(kPersonalize, L"SystemUsesLightTheme", 1);
}
static bool AppsDark() {
    return !RegDword(kPersonalize, L"AppsUseLightTheme", 1);
}

static std::wstring ClassOf(HWND h) {
    WCHAR c[128]{};
    GetClassNameW(h, c, 128);
    return c;
}

static D2D1_COLOR_F C(UINT32 rgb, float a = 1) {
    return {(rgb >> 16 & 255) / 255.f, (rgb >> 8 & 255) / 255.f, (rgb & 255) / 255.f, a};
}
constexpr UINT32 kMacBlue = 0x0A7AFF;

// Brilho relativo de uma cor, como no cálculo de contraste da WCAG.
static float Luminance(UINT32 rgb) {
    auto part = [](UINT32 v) {
        const float c = (v & 255) / 255.f;
        return c <= .04045f ? c / 12.92f : powf((c + .055f) / 1.055f, 2.4f);
    };
    return .2126f * part(rgb >> 16) + .7152f * part(rgb >> 8) + .0722f * part(rgb);
}

// `a` misturada com `b`: 0 é `a`, 1 é `b`.
static UINT32 Blend(UINT32 a, UINT32 b, float t) {
    UINT32 out = 0;
    for (int i = 0; i < 24; i += 8)
        out |= (UINT32)((a >> i & 255) * (1 - t) + (b >> i & 255) * t + .5f) << i;
    return out;
}

// Clara demais, o texto branco some sobre a cor; escura demais, ela some no vidro escuro. O tom
// é escurecido ou clareado até o brilho ficar entre os dois limites; o azul do MacUI já fica.
static UINT32 ReadableAccent(UINT32 rgb) {
    const float now = Luminance(rgb);
    if (now >= .16f && now <= .22f)
        return rgb;
    const bool darken = now > .22f;
    const UINT32 to = darken ? 0x000000 : 0xFFFFFF;
    float low = 0, high = 1;
    for (int i = 0; i < 16; i++) {
        const float mid = (low + high) / 2;
        ((Luminance(Blend(rgb, to, mid)) > .19f) == darken ? low : high) = mid;
    }
    return Blend(rgb, to, high);
}

// Com um tema de contraste do Windows ligado, o vidro vira um fundo opaco e as cores são as
// do sistema, escolhidas por quem montou o tema.
struct Contrast {
    std::atomic<bool> on;
    std::atomic<UINT32> window, text, gray, highlight, highlightText, link;
} g_hc;

static bool ContrastOn() {
    HIGHCONTRASTW hc{sizeof hc};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof hc, &hc, 0) && (hc.dwFlags & HCF_HIGHCONTRASTON);
}

static UINT32 SysRgb(int index) {
    const COLORREF c = GetSysColor(index);  // 0x00BBGGRR
    return (c & 0xFF) << 16 | (c & 0xFF00) | (c >> 16 & 0xFF);
}

// Lê o estado e as cores; devolve se algo mudou.
static bool LoadContrast() {
    const bool on = ContrastOn();
    bool changed = g_hc.on.exchange(on) != on;
    std::atomic<UINT32>* to[] = {&g_hc.window, &g_hc.text, &g_hc.gray, &g_hc.highlight, &g_hc.highlightText, &g_hc.link};
    const int from[] = {COLOR_WINDOW, COLOR_WINDOWTEXT, COLOR_GRAYTEXT, COLOR_HIGHLIGHT, COLOR_HIGHLIGHTTEXT, COLOR_HOTLIGHT};
    for (int i = 0; i < 6; i++) {
        const UINT32 now = on ? SysRgb(from[i]) : 0;
        changed |= to[i]->exchange(now) != now;
    }
    return changed;
}

// A cor dos controles ligados e do que está selecionado: o azul do MacUI ou, pela opção
// `accentColor`, a cor de destaque do Windows.
std::atomic<UINT32> g_accent{kMacBlue};
std::atomic<bool> g_accentWindows;
static UINT32 AccentColor() { return g_hc.on ? g_hc.highlight.load() : g_accent.load(); }
// A mesma cor mais clara, para um link sobre vidro escuro.
static UINT32 AccentLink() {
    if (g_hc.on)
        return g_hc.link;
    const UINT32 c = g_accent;
    return c == kMacBlue ? 0x4A9EFF : Blend(c, 0xFFFFFF, .26f);
}

// O que vai sobre a cor de destaque.
static D2D1_COLOR_F OnAccent(float a = 1) { return g_hc.on ? C(g_hc.highlightText) : C(0xFFFFFF, a); }
// Uma cor desenhada à mão: com contraste, passa a ser a do texto, ou a do fundo.
static D2D1_COLOR_F Ink(D2D1_COLOR_F c) { return g_hc.on ? C(g_hc.text) : c; }
static D2D1_COLOR_F Ground(D2D1_COLOR_F c) { return g_hc.on ? C(g_hc.window) : c; }

static void LoadAccent() {
    DWORD v = 0, size = sizeof v;  // 0xAABBGGRR
    if (!g_accentWindows || RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", RRF_RT_REG_DWORD, nullptr, &v, &size)) {
        g_accent = kMacBlue;
        return;
    }
    g_accent = ReadableAccent((v & 0xFF) << 16 | (v & 0xFF00) | (v >> 16 & 0xFF));
}

static void ReadAccentOption() {
    g_accentWindows = StrSetting(L"accentColor") == L"windows";
    LoadAccent();
}

static bool Inside(const Rect& r, float x, float y) {
    return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
}

struct Canvas;

struct Gfx {
    wuc::Compositor comp{nullptr};
    com_ptr<ID3D11Device> d3d;
    com_ptr<ID2D1Factory1> d2d;
    com_ptr<ID2D1Device> dev;
    com_ptr<IDWriteFactory> dw;
    com_ptr<ID2D1DCRenderTarget> rt;
    wuc::CompositionGraphicsDevice gd{nullptr};
    std::map<std::tuple<int, int, bool>, com_ptr<IDWriteTextFormat>> fmt;
    int serial = 0;

    // Sem composição, só desenha em DCs. É o modo usado dentro do Explorador.
    void Init(const std::wstring& font, bool composition) {
        static int count = 0;
        serial = ++count;
        D2D1_FACTORY_OPTIONS o{};
        winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &o, d2d.put_void()));
        winrt::check_hresult(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)dw.put()));
        com_ptr<IDWriteFontCollection> fonts;
        dw->GetSystemFontCollection(fonts.put(), FALSE);
        const std::wstring wanted[] = {font, L"SF Pro Text", L"SF Pro Display", L"SF Pro", L"Inter", L"Segoe UI Variable Text", L"Segoe UI"};
        for (auto& f : wanted) {
            UINT32 i;
            BOOL ok = FALSE;
            if (!f.empty() && fonts && SUCCEEDED(fonts->FindFamilyName(f.c_str(), &i, &ok)) && ok) {
                g_fontText = f;
                break;
            }
        }
        if (!composition)
            return;
        comp = wuc::Compositor();
        const D3D_DRIVER_TYPE kinds[] = {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP};
        HRESULT hr = E_FAIL;
        for (auto k : kinds) {
            hr = D3D11CreateDevice(nullptr, k, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                   D3D11_SDK_VERSION, d3d.put(), nullptr, nullptr);
            if (SUCCEEDED(hr))
                break;
        }
        winrt::check_hresult(hr);
        winrt::check_hresult(d2d->CreateDevice(d3d.as<IDXGIDevice>().get(), dev.put()));
        auto ci = comp.as<ABI::Windows::UI::Composition::ICompositorInterop>();
        winrt::check_hresult(ci->CreateGraphicsDevice(
            dev.get(), reinterpret_cast<ABI::Windows::UI::Composition::ICompositionGraphicsDevice**>(winrt::put_abi(gd))));
    }

    IDWriteTextFormat* Format(float size, int weight, bool icon) {
        auto& f = fmt[{(int)(size * 100 + .5f), weight, icon}];
        if (!f) {
            dw->CreateTextFormat(icon ? g_fontIcon.c_str() : g_fontText.c_str(), nullptr, (DWRITE_FONT_WEIGHT)weight,
                                 DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, Tr(L"pt-BR", L"en-US"), f.put());
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            com_ptr<IDWriteInlineObject> sign;
            dw->CreateEllipsisTrimmingSign(f.get(), sign.put());
            f->SetTrimming(&tr, sign.get());
        }
        return f.get();
    }

    void DrawOn(HDC dc, int w, int h, float scale, const std::function<void(Canvas&)>& f);
};
// Sem destrutor: quando um app termina, o Direct2D pode já ter sido encerrado. Quem libera
// é DestroyUi, na interface, ou Uninit, no Explorador.
std::unique_ptr<Gfx>& G = *new std::unique_ptr<Gfx>;

// COM durante a vida de uma thread. Declare antes de qualquer com_ptr.
struct ComThread {
    ComThread() { CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE); }
    ~ComThread() { CoUninitialize(); }
    ComThread(const ComThread&) = delete;
};

static float TextWidth(const std::wstring& s, float size, int weight = 400) {
    com_ptr<IDWriteTextLayout> l;
    if (FAILED(G->dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), G->Format(size, weight, false), 4000, 100, l.put())))
        return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

// Contexto de desenho em unidades independentes de DPI.
struct Canvas {
    ID2D1DeviceContext* dc;

    com_ptr<ID2D1SolidColorBrush> Brush(D2D1_COLOR_F c) {
        com_ptr<ID2D1SolidColorBrush> b;
        dc->CreateSolidColorBrush(c, b.put());
        return b;
    }
    com_ptr<ID2D1LinearGradientBrush> Gradient(D2D1_POINT_2F a, D2D1_POINT_2F b, std::vector<D2D1_GRADIENT_STOP> st) {
        com_ptr<ID2D1GradientStopCollection> c;
        com_ptr<ID2D1LinearGradientBrush> g;
        dc->CreateGradientStopCollection(st.data(), (UINT32)st.size(), c.put());
        dc->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(a, b), c.get(), g.put());
        return g;
    }
    void Text(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400,
              DWRITE_TEXT_ALIGNMENT h = DWRITE_TEXT_ALIGNMENT_LEADING, bool icon = false) {
        auto f = G->Format(size, weight, icon);
        f->SetTextAlignment(h);
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        dc->DrawText(s.c_str(), (UINT32)s.size(), f, r, Brush(c).get());
    }
    void Center(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400) {
        Text(s, r, size, c, weight, DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    void Right(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400) {
        Text(s, r, size, c, weight, DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    // Texto em várias linhas, a partir do topo da área. Devolve a altura usada.
    float Wrap(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400, bool center = true) {
        com_ptr<IDWriteTextLayout> l;
        if (FAILED(G->dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), G->Format(size, weight, false), r.right - r.left, r.bottom - r.top, l.put())))
            return 0;
        l->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        l->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
        l->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        if (dc)
            dc->DrawTextLayout({r.left, r.top}, l.get(), Brush(c).get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        DWRITE_TEXT_METRICS m{};
        l->GetMetrics(&m);
        return m.height;
    }
    void Icon(PCWSTR s, Rect r, float size, D2D1_COLOR_F c) { Text(s, r, size, c, 400, DWRITE_TEXT_ALIGNMENT_CENTER, true); }
    void Fill(Rect r, float rad, D2D1_COLOR_F c) { dc->FillRoundedRectangle({r, rad, rad}, Brush(c).get()); }
    void Stroke(Rect r, float rad, D2D1_COLOR_F c, float w = 1) { dc->DrawRoundedRectangle({r, rad, rad}, Brush(c).get(), w); }
    void Dot(float x, float y, float r, D2D1_COLOR_F c) { dc->FillEllipse({{x, y}, r, r}, Brush(c).get()); }
    void HLine(float x0, float x1, float y, D2D1_COLOR_F c) { dc->FillRectangle({x0, y, x1, y + 1}, Brush(c).get()); }
    // Um bloco ou botão. Com contraste não há tons: ele é o fundo com um contorno, que é o do
    // destaque, e mais grosso, no que está sob o mouse ou escolhido.
    void Plate(Rect r, float rad, D2D1_COLOR_F fill, bool hot = false) {
        if (!g_hc.on)
            return Fill(r, rad, fill);
        const float w = hot ? 2.f : 1.f, o = w / 2;
        Stroke({r.left + o, r.top + o, r.right - o, r.bottom - o}, std::max(0.f, rad - o), C(hot ? g_hc.highlight : g_hc.text), w);
    }
    // Sem o vidro, o contorno que separa do fundo um menu, uma prévia ou uma janela.
    void Edge(float w, float h) {
        if (g_hc.on)
            Stroke({.5f, .5f, w - .5f, h - .5f}, 8, C(g_hc.text));
    }
    // O mesmo para um botão redondo; `on`: preenchido com o destaque.
    void Disc(float x, float y, float r, D2D1_COLOR_F fill, bool on = false) {
        if (!g_hc.on)
            return Dot(x, y, r, fill);
        Dot(x, y, r, C(on ? g_hc.highlight : g_hc.window));
        if (!on)
            dc->DrawEllipse({{x, y}, r - .5f, r - .5f}, Brush(C(g_hc.text)).get(), 1);
    }
    void Line(float x0, float y0, float x1, float y1, D2D1_COLOR_F c, float w) {
        com_ptr<ID2D1StrokeStyle> st;
        G->d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND), nullptr, 0, st.put());
        dc->DrawLine({x0, y0}, {x1, y1}, Brush(c).get(), w, st.get());
    }
    // Arco que começa no topo e segue no sentido horário. part vai de 0 a 1.
    void Arc(float x, float y, float r, float part, D2D1_COLOR_F c, float w) {
        if (part <= 0)
            return;
        if (part >= .999f) {
            dc->DrawEllipse({{x, y}, r, r}, Brush(c).get(), w);
            return;
        }
        float a = part * 6.2831853f;
        com_ptr<ID2D1StrokeStyle> st;
        G->d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND), nullptr, 0, st.put());
        auto g = Path([&](ID2D1GeometrySink* s) {
            s->BeginFigure({x, y - r}, D2D1_FIGURE_BEGIN_HOLLOW);
            s->AddArc({{x + r * std::sin(a), y - r * std::cos(a)}, {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, part > .5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
            s->EndFigure(D2D1_FIGURE_END_OPEN);
        });
        dc->DrawGeometry(g.get(), Brush(c).get(), w, st.get());
    }
    void Clip(Rect r, float rad, const std::function<void()>& f) {
        com_ptr<ID2D1RoundedRectangleGeometry> geo;
        G->d2d->CreateRoundedRectangleGeometry({r, rad, rad}, geo.put());
        dc->PushLayer(D2D1::LayerParameters(r, geo.get()), nullptr);
        f();
        dc->PopLayer();
    }
    // Polígono ou curva fechada a partir de uma função que preenche o sink.
    com_ptr<ID2D1PathGeometry> Path(const std::function<void(ID2D1GeometrySink*)>& f) {
        com_ptr<ID2D1PathGeometry> g;
        com_ptr<ID2D1GeometrySink> s;
        G->d2d->CreatePathGeometry(g.put());
        g->Open(s.put());
        f(s.get());
        s->Close();
        return g;
    }
};

void Gfx::DrawOn(HDC dc, int w, int h, float scale, const std::function<void(Canvas&)>& f) {
    if (!rt) {
        auto p = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
        winrt::check_hresult(d2d->CreateDCRenderTarget(&p, rt.put()));
        rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }
    RECT r{0, 0, w, h};
    winrt::check_hresult(rt->BindDC(dc, &r));
    auto c2 = rt.as<ID2D1DeviceContext>();
    c2->BeginDraw();
    c2->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale));
    Canvas c{c2.get()};
    f(c);
    if (FAILED(c2->EndDraw()))
        rt = nullptr;
}

// Em que lugar, da esquerda para a direita, fica cada botão (0 fechar, 1 minimizar, 2
// maximizar). À direita a ordem é a do Windows, com o fechar no canto.
static int LightSlot(int i, bool right) {
    return right ? (i + 2) % 3 : i;
}
static int LightAt(int slot, bool right) {
    return right ? (slot + 1) % 3 : slot;
}

// `x`: o centro do botão mais à esquerda.
static void DrawTrafficLights(Canvas& c, float x, float y, bool active, int hover, int pressed, bool dark, bool zoom, bool zoomed, bool right) {
    const UINT32 col[] = {0xFF5F57, 0xFEBC2E, 0x28C840};
    for (int i = 0; i < 3; i++) {
        float cx = x + LightSlot(i, right) * 20.f;
        bool on = (active || hover >= 0) && (i < 2 || zoom);
        if (g_hc.on) {  // sem as três cores: o contorno, e o sinal sempre à vista
            c.Disc(cx, y, 6.25f, {}, on && hover == i);
            if (!on)
                c.Arc(cx, y, 5.75f, 1, C(g_hc.gray), 1.2f);
        } else {
            c.Dot(cx, y, 6.25f, on ? C(col[i]) : dark ? C(0x5A5D64) : C(0xCDD0D6));
            if (on && pressed == i)
                c.Dot(cx, y, 6.25f, C(0x000000, .22f));
        }
        if (!on || (hover < 0 && !g_hc.on))
            continue;
        auto g = !g_hc.on ? C(0x000000, .58f) : C(hover == i ? g_hc.highlightText : g_hc.text);
        if (i == 0) {
            c.Line(cx - 2.3f, y - 2.3f, cx + 2.3f, y + 2.3f, g, 1.25f);
            c.Line(cx - 2.3f, y + 2.3f, cx + 2.3f, y - 2.3f, g, 1.25f);
        } else {
            c.Line(cx - 3, y, cx + 3, y, g, 1.25f);
            if (i == 2 && !zoomed)
                c.Line(cx, y - 3, cx, y + 3, g, 1.25f);
        }
    }
}

// Onde o cursor de um campo cai, para quem o desenha em uma camada própria.
struct Caret {
    Rect r{}, clip{};
    bool on = false;  // o piscar
};

// Campo de texto de uma linha.
struct TextField {
    std::wstring s;
    size_t caret = 0, anchor = 0;
    float scroll = 0;  // quanto o texto andou para a esquerda, para o cursor ficar à vista
    bool blink = true;

    // Posição vizinha: um caractere (emojis ocupam dois lugares) ou uma palavra.
    size_t Prev(size_t i, bool word) const {
        if (word) {
            while (i && !IsCharAlphaNumericW(s[i - 1]))
                i--;
            while (i && IsCharAlphaNumericW(s[i - 1]))
                i--;
            return i;
        }
        return i > 1 && IS_SURROGATE_PAIR(s[i - 2], s[i - 1]) ? i - 2 : i ? i - 1 : 0;
    }
    size_t Next(size_t i, bool word) const {
        if (word) {
            while (i < s.size() && IsCharAlphaNumericW(s[i]))
                i++;
            while (i < s.size() && !IsCharAlphaNumericW(s[i]))
                i++;
            return i;
        }
        return i + 1 < s.size() && IS_SURROGATE_PAIR(s[i], s[i + 1]) ? i + 2 : std::min(i + 1, s.size());
    }

    void Set(std::wstring t) {
        s = std::move(t);
        caret = anchor = s.size();
    }
    void Erase() {
        size_t a = std::min(caret, anchor), b = std::max(caret, anchor);
        s.erase(a, b - a);
        caret = anchor = a;
    }
    void Insert(const std::wstring& t) {
        Erase();
        s.insert(caret, t);
        caret = anchor = caret + t.size();
    }
    std::wstring Selected() const { return s.substr(std::min(caret, anchor), std::max(caret, anchor) - std::min(caret, anchor)); }
    void Copy() const {
        // Sem uma janela dona, o Windows pode recusar o texto depois de esvaziar a área.
        HWND owner = GetFocus();
        if (!OpenClipboard(owner ? owner : GetActiveWindow()))
            return;
        auto t = Selected();
        size_t bytes = (t.size() + 1) * sizeof(WCHAR);
        if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
            memcpy(GlobalLock(g), t.c_str(), bytes);
            GlobalUnlock(g);
            EmptyClipboard();
            if (!SetClipboardData(CF_UNICODETEXT, g))
                GlobalFree(g);
        }
        CloseClipboard();
    }
    // Devolve verdadeiro quando a tecla foi usada.
    bool Key(UINT m, WPARAM w) {
        blink = true;
        bool ctrl = GetKeyState(VK_CONTROL) < 0, shift = GetKeyState(VK_SHIFT) < 0;
        if (m == WM_CHAR) {
            if (w < 32 || w == 127)
                return false;
            Insert(std::wstring(1, (WCHAR)w));
            return true;
        }
        if (m != WM_KEYDOWN)
            return false;
        auto move = [&](size_t to) {
            caret = to;
            if (!shift)
                anchor = to;
        };
        switch (w) {
            case VK_BACK:
                if (caret == anchor)
                    anchor = Prev(caret, ctrl);
                Erase();
                return true;
            case VK_DELETE:
                if (caret == anchor)
                    anchor = Next(caret, ctrl);
                Erase();
                return true;
            case VK_LEFT:
                if (s.empty())
                    return false;
                move(caret != anchor && !shift && !ctrl ? std::min(caret, anchor) : Prev(caret, ctrl));
                return true;
            case VK_RIGHT:
                if (s.empty())
                    return false;
                move(caret != anchor && !shift && !ctrl ? std::max(caret, anchor) : Next(caret, ctrl));
                return true;
            case VK_HOME:
                move(0);
                return true;
            case VK_END:
                move(s.size());
                return true;
            case 'A':
                if (!ctrl)
                    return false;
                anchor = 0;
                caret = s.size();
                return true;
            case 'C':
            case 'X':
                if (!ctrl || caret == anchor)
                    return false;
                Copy();
                if (w == 'X')
                    Erase();
                return true;
            case 'V':
                if (!ctrl)
                    return false;
                if (OpenClipboard(nullptr)) {
                    std::wstring t;
                    if (HANDLE g = GetClipboardData(CF_UNICODETEXT))
                        if (auto* p = (PCWSTR)GlobalLock(g)) {
                            t = p;
                            GlobalUnlock(g);
                        }
                    CloseClipboard();
                    std::erase_if(t, [](WCHAR c) { return c < 32; });
                    Insert(t.substr(0, 300));
                }
                return true;
        }
        return false;
    }
    // Com `apart`, o cursor não entra no desenho: fica descrito ali.
    void Draw(Canvas& c, Rect r, float size, PCWSTR hint, bool focused, D2D1_COLOR_F ink, D2D1_COLOR_F dim, Caret* apart = nullptr) {
        if (s.empty())
            c.Text(hint, {r.left + 3, r.top, r.right, r.bottom}, size, dim);
        // Um texto maior que o campo rola para manter o cursor à vista.
        float w = r.right - r.left - 2, full = TextWidth(s, size), at = TextWidth(s.substr(0, caret), size);
        scroll = std::clamp(scroll, std::max(0.f, at - w), at);
        scroll = std::min(scroll, std::max(0.f, full - w));
        float x0 = r.left - scroll, x = x0 + at, ax = x0 + TextWidth(s.substr(0, anchor), size);
        float cy = (r.top + r.bottom) / 2, hh = size * .72f;
        c.dc->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_ALIASED);
        const Rect chosen{std::min(ax, x), cy - hh, std::max(ax, x), cy + hh};
        if (ax != x)
            c.Fill(chosen, 3, C(AccentColor(), g_hc.on ? 1.f : .35f));
        c.Text(s, {x0, r.top, x0 + full + 8, r.bottom}, size, ink);
        if (g_hc.on && ax != x) {  // o trecho selecionado, na cor que vai sobre o destaque
            c.dc->PushAxisAlignedClip(chosen, D2D1_ANTIALIAS_MODE_ALIASED);
            c.Text(s, {x0, r.top, x0 + full + 8, r.bottom}, size, OnAccent());
            c.dc->PopAxisAlignedClip();
        }
        if (focused && apart)
            *apart = {{x, cy - hh, x + 1.6f, cy + hh}, r, blink};
        else if (focused && blink)
            c.dc->FillRectangle({x, cy - hh, x + 1.6f, cy + hh}, c.Brush(C(AccentColor())).get());
        c.dc->PopAxisAlignedClip();
    }
};
