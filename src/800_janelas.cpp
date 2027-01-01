////////////////////////////////////////////////////////////////////////////////
// Parte 3: janelas, menus e Explorador, dentro de cada app

namespace Win {

struct {
    COLORREF light, dark;
    bool title, buttons, appButtons, menus, explorer, blueFolders, quickLook, left;
    std::vector<std::wstring> keep;  // executáveis que mantêm os botões originais
    bool keepSelf;                   // este processo é um deles
} g_set;

// O Windhawk não consegue carregar o mod em alguns apps (Chrome, Edge, Claude e outros
// baseados no Chromium). Nesse caso, quem desenha os botões é o processo da interface,
// de fora do app. `g_host` indica que o código está rodando nesse processo.
bool g_host;
constexpr WCHAR kFrameProp[] = L"MacUI.Frame";  // marca as janelas atendidas de dentro do app

struct Frame {
    HWND hwnd{}, overlay{};
    RECT rc{};             // área coberta pela barra, em coordenadas de tela
    int hover = -1;        // botão sob o mouse
    int pressed = -1;
    bool active = false;
    bool styled = false;   // a janela usa a barra de título padrão
    bool colored = false;  // DWMWA_CAPTION_COLOR foi alterado
    bool contrast = false;  // visto com um tema de contraste na última atualização
    COLORREF color = 0;    // a última cor aplicada
    bool busy = false;
    bool explorer = false;
    bool custom = false;   // o app desenha a própria barra: botões à direita
    // Só para `custom`: posição dos botões originais em relação ao canto superior
    // direito da janela e as cores da barra do app, linha a linha.
    int probeW = 0, probeH = 0;
    bool probed = false, zoomed = false;
    int probeDpi = 0;
    ULONGLONG probeAt = 0;  // só em `g_host`: quando perguntar de novo ao app
    int probeFails = 0;
    std::vector<UINT32> back;
    struct Finder* finder = nullptr;  // janela do Explorador
    HHOOK look{};                     // o Espaço da prévia, na janela do Explorador
};

std::mutex g_lock;
std::vector<Frame*> g_frames;
std::atomic<bool> g_unloading;
UINT g_msgDetach, g_msgUpdate;
constexpr WCHAR kOverlayClass[] = L"MacUI.TitleBar";

constexpr DWORD kCaptionColor = 35;  // DWMWA_CAPTION_COLOR
constexpr DWORD kDarkMode = 20;      // DWMWA_USE_IMMERSIVE_DARK_MODE

static COLORREF HexSetting(PCWSTR name, COLORREF def) {
    auto s = WindhawkUtils::StringSetting::make(name);
    PCWSTR p = s.get();
    if (*p == L'#')
        p++;
    PWSTR end;
    unsigned long v = wcstoul(p, &end, 16);
    return end - p == 6 && !*end ? RGB(v >> 16 & 255, v >> 8 & 255, v & 255) : def;
}

static bool KeepsButtons(DWORD pid);

static void LoadSettings() {
    LoadContrast();
    g_set.light = HexSetting(L"lightColor", RGB(0xF6, 0xF7, 0xFA));
    g_set.dark = HexSetting(L"darkColor", RGB(0x2B, 0x2D, 0x32));
    g_set.title = Wh_GetIntSetting(L"showTitle");
    g_set.buttons = Wh_GetIntSetting(L"windowButtons");
    g_set.appButtons = Wh_GetIntSetting(L"appButtons");
    g_set.menus = Wh_GetIntSetting(L"contextMenus");
    g_set.explorer = Wh_GetIntSetting(L"explorer");
    g_set.blueFolders = Wh_GetIntSetting(L"blueFolders");
    g_set.quickLook = Wh_GetIntSetting(L"quickLook");
    g_set.left = wcscmp(WindhawkUtils::StringSetting::make(L"buttonsSide").get(), L"left") == 0;
    ReadAccentOption();
    g_set.keep.clear();
    for (int i = 0; i < 100; i++) {
        PCWSTR p = Wh_GetStringSetting(L"appButtonsExclude[%d]", i);
        std::wstring name = Lower(p ? p : L"");
        Wh_FreeStringSetting(p);
        if (name.empty())
            break;
        g_set.keep.push_back(name);
    }
    g_set.keepSelf = !g_host && KeepsButtons(GetCurrentProcessId());
}

static bool KeepsButtons(DWORD pid) {
    if (g_set.keep.empty())
        return false;
    std::wstring path = Lower(Ui::ProcessPath(pid));
    std::wstring name = path.substr(path.rfind(L'\\') + 1);
    return std::find(g_set.keep.begin(), g_set.keep.end(), name) != g_set.keep.end();
}

static bool PerMonitorAware(HWND h) {
    return GetAwarenessFromDpiAwarenessContext(GetWindowDpiAwarenessContext(h)) == DPI_AWARENESS_PER_MONITOR_AWARE;
}

static bool IsCandidate(HWND h) {
    LONG st = GetWindowLongW(h, GWL_STYLE), ex = GetWindowLongW(h, GWL_EXSTYLE);
    return !(st & WS_CHILD) && (st & WS_CAPTION) == WS_CAPTION && !(ex & (WS_EX_TOOLWINDOW | WS_EX_LAYOUTRTL));
}

static int Dpi(HWND h) {
    // De fora do app, as medidas são sempre em pixels físicos.
    if (g_host && !PerMonitorAware(h))
        return (int)(96 * Ui::g_scale + .5f);
    UINT d = GetDpiForWindow(h);
    return d ? (int)d : 96;
}

// Calcula a área da barra de título padrão. Retorna falso quando o app desenha a
// própria barra, isto é, quando a área cliente avança sobre ela.
static bool TitleRect(HWND h, RECT* out) {
    if (!IsCandidate(h) || !(GetWindowLongW(h, GWL_STYLE) & WS_SYSMENU) || IsIconic(h) || !IsWindowVisible(h))
        return false;
    BOOL nc = FALSE;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_NCRENDERING_ENABLED, &nc, sizeof nc)) || !nc)
        return false;
    int dpi = Dpi(h);
    RECT w;
    POINT c{0, 0};
    GetWindowRect(h, &w);
    ClientToScreen(h, &c);
    // Altura padrão da moldura superior, sem contar a barra de menus do app.
    RECT nca{};
    AdjustWindowRectExForDpi(&nca, GetWindowLongW(h, GWL_STYLE) & ~(WS_VSCROLL | WS_HSCROLL), FALSE,
                             GetWindowLongW(h, GWL_EXSTYLE) & ~(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE), dpi);
    int top = -nca.top, frame = top - GetSystemMetricsForDpi(SM_CYCAPTION, dpi);
    if (c.y - w.top < top - 1)
        return false;
    // Os limites vêm em pixels físicos. Converte para as coordenadas da janela.
    RECT v;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &v, sizeof v)))
        return false;
    POINT a{v.left, v.top}, b{v.right, v.bottom};
    if (!PerMonitorAware(h)) {
        PhysicalToLogicalPointForPerMonitorDPI(h, &a);
        PhysicalToLogicalPointForPerMonitorDPI(h, &b);
    }
    int border = IsZoomed(h) ? 0 : 1;
    out->left = a.x + border;
    out->right = b.x - border;
    out->top = IsZoomed(h) ? w.top + frame : a.y + border;
    out->bottom = w.top + top;
    return out->right - out->left > 60 && out->bottom - out->top > 8;
}

static bool IsDark(HWND h) {
    BOOL d = FALSE;
    DwmGetWindowAttribute(h, kDarkMode, &d, sizeof d);
    return d;
}

static COLORREF BarColor(HWND h, bool active) {
    COLORREF c = IsDark(h) ? g_set.dark : g_set.light;
    if (active)
        return c;
    auto mix = [](int v) { return v > 128 ? v - 6 : v + 6; };
    return RGB(mix(GetRValue(c)), mix(GetGValue(c)), mix(GetBValue(c)));
}

// Quais botões existem: 0 fechar, 1 minimizar, 2 maximizar.
static bool ButtonEnabled(HWND h, int i) {
    LONG st = GetWindowLongW(h, GWL_STYLE);
    if (i == 1)
        return st & WS_MINIMIZEBOX;
    if (i == 2)
        return st & WS_MAXIMIZEBOX;
    if (GetClassLongW(h, GCL_STYLE) & CS_NOCLOSE)
        return false;
    HMENU m = GetSystemMenu(h, FALSE);
    UINT s = m ? GetMenuState(m, SC_CLOSE, MF_BYCOMMAND) : 0;
    return s == (UINT)-1 || !(s & (MF_GRAYED | MF_DISABLED));
}

// Centro de cada botão, a partir da esquerda da sobreposição. À direita a ordem é a do
// Windows: minimizar, maximizar e fechar. Nos apps com barra própria é sempre assim: os
// botões deles ficam lá, e à esquerda há abas e menus.
static float ButtonX(const Frame& f, int i) {
    float s = Dpi(f.hwnd) / 96.f;
    if (!f.custom && g_set.left)
        return (20 + 20 * i) * s;
    const int fromRight[] = {20, 60, 40};
    return (f.rc.right - f.rc.left) - fromRight[i] * s;
}

static int ButtonAt(const Frame& f, POINT screen) {
    if (!PtInRect(&f.rc, screen))
        return -1;
    float s = Dpi(f.hwnd) / 96.f, x = (float)(screen.x - f.rc.left);
    for (int i = 0; i < 3; i++)
        if (fabsf(x - ButtonX(f, i)) <= 10 * s)
            return i;
    return -1;
}

static bool IsButton(LRESULT r) { return r == HTCLOSE || r == HTMAXBUTTON || r == HTMINBUTTON; }

// HTERROR quando o app não responde ou é executado como administrador.
static LRESULT HitTest(HWND h, int x, int y) {
    POINT pos{x, y};
    if (g_host && !PerMonitorAware(h))
        PhysicalToLogicalPointForPerMonitorDPI(h, &pos);  // o app espera as coordenadas dele
    auto ask = [&](HWND w) {
        DWORD_PTR r = 0;
        return SendMessageTimeoutW(w, WM_NCHITTEST, 0, MAKELPARAM(pos.x, pos.y), SMTO_ABORTIFHUNG, 100, &r) ? (LRESULT)(LONG_PTR)r : HTERROR;
    };
    LRESULT r = ask(h);
    // No Terminal e em apps WinUI, quem responde é uma janela filha sobre a barra.
    for (HWND w = h; r != HTERROR && !IsButton(r);) {
        POINT p{x, y};
        ScreenToClient(w, &p);
        HWND child = ChildWindowFromPointEx(w, p, CWP_SKIPINVISIBLE);
        if (!child || child == w)
            break;
        w = child;
        if (LRESULT c = ask(w); IsButton(c))
            return c;
    }
    return r;
}

// Pergunta ao próprio app onde ficam os botões. Chromium, Electron, WinUI e outros
// respondem ao WM_NCHITTEST com HTCLOSE, HTMAXBUTTON e HTMINBUTTON.
static bool Probe(Frame& f, const RECT& v) {
    int dpi = Dpi(f.hwnd), step = std::max(2, MulDiv(3, dpi, 96)), y = v.top + MulDiv(12, dpi, 96), left = 0, close = 0;
    bool in = false;
    for (int x = v.right - step; x > v.right - MulDiv(230, dpi, 96) && x > v.left; x -= step) {
        LRESULT r = HitTest(f.hwnd, x, y);
        if (r == HTERROR)
            return false;
        if (IsButton(r)) {
            in = true;
            left = x;
            close += r == HTCLOSE;
        } else if ((in ? left : v.right) - x > MulDiv(in ? 60 : 40, dpi, 96)) {  // um botão desativado deixa um vão
            break;
        }
    }
    if (close * step < MulDiv(18, dpi, 96))
        return false;
    int bottom = y;
    while (bottom < v.top + MulDiv(64, dpi, 96) && HitTest(f.hwnd, v.right - MulDiv(16, dpi, 96), bottom) == HTCLOSE)
        bottom++;
    f.probeW = std::max(v.right - left + step, (LONG)MulDiv(74, dpi, 96));
    // Na barra padrão, o Windows responde com medidas antigas, menores que os três botões
    // de 46 px que ele desenha.
    POINT client{0, 0};
    ClientToScreen(f.hwnd, &client);
    if (client.y - v.top >= MulDiv(28, dpi, 96) && GetWindowLongW(f.hwnd, GWL_STYLE) & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX))
        f.probeW = std::max(f.probeW, MulDiv(140, dpi, 96));
    f.probeH = bottom - v.top;
    return f.probeH >= MulDiv(18, dpi, 96);
}

static bool CustomRect(Frame& f, RECT* out) {
    HWND h = f.hwnd;
    // Sem exigir WS_SYSMENU: apps Electron, como o Claude, não usam esse estilo.
    if (!g_set.appButtons || g_set.keepSelf || !IsCandidate(h) || IsIconic(h) || !IsWindowVisible(h) ||
        (!g_host && !PerMonitorAware(h)) || (g_host && Ui::IsCloaked(h)))
        return false;
    RECT v;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &v, sizeof v)))
        return false;
    bool zoomed = IsZoomed(h);
    int dpi = Dpi(h);
    if (!f.probed || f.zoomed != zoomed || f.probeDpi != dpi) {
        if (f.zoomed != zoomed)
            f.probeAt = 0;
        f.zoomed = zoomed;
        f.probeDpi = dpi;
        if (g_host && GetTickCount64() < f.probeAt)
            return false;
        f.probed = Probe(f, v);
        if (!f.probed) {  // insiste cada vez menos nos apps que não informam os botões
            f.probeFails = std::min(f.probeFails + 1, 6);
            f.probeAt = GetTickCount64() + (250ull << f.probeFails);
            return false;
        }
        f.probeFails = 0;
    }
    int border = zoomed ? 0 : 1, top = v.top + border;
    if (zoomed) {
        // Maximizados, apps como Configurações começam um pouco atrás da barra de menus. Ali
        // a amostra da cor viria dela, e não do app.
        MONITORINFO mi{sizeof mi};
        if (GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi) && mi.rcWork.top - top < f.probeH / 2)
            top = std::max(top, (int)mi.rcWork.top);
    }
    *out = {v.right - f.probeW, top, v.right - border, v.top + f.probeH};
    return out->left > v.left;
}

// Copia da tela a coluna logo à esquerda dos botões: é a cor da barra do app.
static bool Sample(Frame& f) {
    int h = f.rc.bottom - f.rc.top, x = f.rc.left - 3;
    if (h <= 0 || (!g_host && GetForegroundWindow() != f.hwnd))
        return false;
    for (int y : {f.rc.top + 2, (f.rc.top + f.rc.bottom) / 2, f.rc.bottom - 2})
        if (GetAncestor(WindowFromPoint({x, y}), GA_ROOT) != f.hwnd)
            return false;
    std::vector<UINT32> px((size_t)h);
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), 1, -h, 1, 32, BI_RGB}};
    void* bits = nullptr;
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp) {
        HGDIOBJ old = SelectObject(dc, bmp);
        BitBlt(dc, 0, 0, 1, h, screen, x, f.rc.top, SRCCOPY);
        GdiFlush();
        for (int i = 0; i < h; i++)
            px[(size_t)i] = ((UINT32*)bits)[i] | 0xFF000000;
        SelectObject(dc, old);
        DeleteObject(bmp);
    }
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
    if (!bmp || px == f.back)
        return false;
    f.back = std::move(px);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Desenho

struct Pixels {
    UINT32* px;
    int w, h;

    void Blend(int x, int y, COLORREF c, float a) {
        if (x < 0 || y < 0 || x >= w || y >= h || a <= 0)
            return;
        UINT32& p = px[y * w + x];
        a = std::min(a, 1.f);
        auto mix = [&](int d, int s) { return (UINT32)(d + (s - d) * a + .5f); };
        p = 0xFF000000 | mix(p >> 16 & 255, GetRValue(c)) << 16 | mix(p >> 8 & 255, GetGValue(c)) << 8 | mix(p & 255, GetBValue(c));
    }
    void Circle(float cx, float cy, float r, COLORREF c) {
        for (int y = (int)(cy - r - 1); y <= (int)(cy + r + 1); y++)
            for (int x = (int)(cx - r - 1); x <= (int)(cx + r + 1); x++)
                Blend(x, y, c, r + .5f - hypotf(x + .5f - cx, y + .5f - cy));
    }
    void Line(float x0, float y0, float x1, float y1, float width, COLORREF c, float a) {
        float dx = x1 - x0, dy = y1 - y0, len = dx * dx + dy * dy;
        for (int y = (int)(std::min(y0, y1) - width - 1); y <= (int)(std::max(y0, y1) + width + 1); y++)
            for (int x = (int)(std::min(x0, x1) - width - 1); x <= (int)(std::max(x0, x1) + width + 1); x++) {
                float px_ = x + .5f - x0, py = y + .5f - y0;
                float t = std::clamp((px_ * dx + py * dy) / len, 0.f, 1.f);
                Blend(x, y, c, a * std::clamp(width / 2 + .5f - hypotf(px_ - t * dx, py - t * dy), 0.f, 1.f));
            }
    }
};

static HFONT TitleFont(int dpi) {
    static std::mutex lock;
    static std::vector<std::pair<int, HFONT>> cache;
    std::lock_guard l(lock);
    for (auto& i : cache)
        if (i.first == dpi)
            return i.second;
    LOGFONTW lf{};
    lf.lfHeight = -MulDiv(13, dpi, 96);
    lf.lfWeight = FW_SEMIBOLD;
    lf.lfQuality = ANTIALIASED_QUALITY;
    wcscpy_s(lf.lfFaceName, L"Segoe UI Variable Text Semibold");
    HFONT f = CreateFontIndirectW(&lf);
    cache.push_back({dpi, f});
    return f;
}

static void Paint(Frame& f) {
    int w = f.rc.right - f.rc.left, h = f.rc.bottom - f.rc.top, dpi = Dpi(f.hwnd);
    float s = dpi / 96.f;
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB}};
    void* bits = nullptr;
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    COLORREF bar = BarColor(f.hwnd, f.active);
    bool dark = GetRValue(bar) + GetGValue(bar) + GetBValue(bar) < 384;
    RECT all{0, 0, w, h};
    HBRUSH br = CreateSolidBrush(bar);
    FillRect(dc, &all, br);
    DeleteObject(br);

    if (g_set.title && !f.custom) {
        WCHAR t[256]{};
        InternalGetWindowText(f.hwnd, t, 256);
        // O mesmo recuo dos dois lados, para o título ficar no meio da janela.
        int side = (int)((g_set.left ? ButtonX(f, 2) : w - ButtonX(f, 1)) + 16 * s);
        RECT r{side, 0, w - side, h - (int)s};
        HGDIOBJ oldFont = SelectObject(dc, TitleFont(dpi));
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, dark ? (f.active ? RGB(240, 241, 244) : RGB(140, 143, 150)) : (f.active ? RGB(24, 26, 31) : RGB(150, 153, 160)));
        // Título longo demais fica alinhado à esquerda, com reticências.
        SIZE sz;
        GetTextExtentPoint32W(dc, t, (int)wcslen(t), &sz);
        UINT align = sz.cx > r.right - r.left ? DT_LEFT : DT_CENTER;
        DrawTextW(dc, t, -1, &r, align | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(dc, oldFont);
    }
    GdiFlush();

    Pixels p{(UINT32*)bits, w, h};
    for (int i = 0; i < w * h; i++)  // o GDI zera o canal alfa
        p.px[i] |= 0xFF000000;
    if (f.custom && !f.back.empty()) {
        for (int y = 0; y < h; y++)
            std::fill_n(p.px + y * w, w, f.back[std::min((size_t)y, f.back.size() - 1)]);
        UINT32 b = f.back[f.back.size() / 2];
        dark = (b & 255) + (b >> 8 & 255) + (b >> 16 & 255) < 384;
    }

    const COLORREF col[] = {RGB(0xFF, 0x5F, 0x57), RGB(0xFE, 0xBC, 0x2E), RGB(0x28, 0xC8, 0x40)};
    float cy = h / 2.f;
    for (int i = 0; i < 3; i++) {
        float cx = ButtonX(f, i);
        bool enabled = ButtonEnabled(f.hwnd, i), on = enabled && (f.active || f.hover >= 0);
        COLORREF c = on ? col[i] : dark ? RGB(0x5A, 0x5D, 0x64) : RGB(0xCD, 0xD0, 0xD6);
        if (on && f.pressed == i)
            c = RGB(GetRValue(c) * 3 / 4, GetGValue(c) * 3 / 4, GetBValue(c) * 3 / 4);
        p.Circle(cx, cy, 6.25f * s, c);
        if (!enabled || f.hover < 0)
            continue;
        float g = 2.3f * s, k = 2.9f * s, lw = 1.25f * s;
        if (i == 0) {
            p.Line(cx - g, cy - g, cx + g, cy + g, lw, 0, .58f);
            p.Line(cx - g, cy + g, cx + g, cy - g, lw, 0, .58f);
        } else {
            p.Line(cx - k, cy, cx + k, cy, lw, 0, .58f);
            if (i == 2 && !IsZoomed(f.hwnd))
                p.Line(cx, cy - k, cx, cy + k, lw, 0, .58f);
        }
    }

    if (!IsZoomed(f.hwnd)) {  // acompanha os cantos arredondados do DWM
        float r = 7.f * s;
        for (int y = 0; y < (int)r + 1 && y < h; y++)
            for (int x = 0; x < (int)r + 1 && x < w; x++) {
                float a = x + .5f < r && y + .5f < r ? std::clamp(r + .5f - hypotf(r - x - .5f, r - y - .5f), 0.f, 1.f) : 1.f;
                if (a >= 1)
                    continue;
                for (int q : {f.custom ? -1 : y * w + x, y * w + w - 1 - x}) {
                    if (q < 0)
                        continue;
                    UINT32 v = p.px[q];
                    auto m = [&](int sh) { return (UINT32)((v >> sh & 255) * a + .5f) << sh; };
                    p.px[q] = (UINT32)(255 * a + .5f) << 24 | m(16) | m(8) | m(0);
                }
            }
    }

    POINT pos{f.rc.left, f.rc.top}, zero{};
    SIZE size{w, h};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(f.overlay, screen, &pos, &size, dc, &zero, 0, &bf, ULW_ALPHA);
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

////////////////////////////////////////////////////////////////////////////////
// Janelas

static void SetBarColor(Frame& f, bool on) {
    COLORREF c = on ? BarColor(f.hwnd, f.active) : 0xFFFFFFFF;  // DWMWA_COLOR_DEFAULT
    DwmSetWindowAttribute(f.hwnd, kCaptionColor, &c, sizeof c);
    f.colored = on;
    f.color = c;
}

static void RemoveOverlay(Frame& f) {
    if (f.overlay) {
        DestroyWindow(f.overlay);
        f.overlay = nullptr;
    }
    if (f.colored)
        SetBarColor(f, false);
    f.styled = false;
}

static void LayoutFinder(Finder& f);
static void RemoveFinder(Finder& f);
static void FinderMessage(Finder& f, UINT m, WPARAM w);

// Mantém os botões logo acima da janela do app, mas abaixo do que estiver sobre ela. Ser
// dono da sobreposição faria isso sozinho, só que ligaria a fila de entrada do app à nossa:
// um app travado travaria os demais.
static void Stack(Frame& f) {
    bool top = GetWindowLongW(f.hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST;
    HWND prev = GetWindow(f.hwnd, GW_HWNDPREV);
    if (prev == f.overlay)
        return;
    const UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    if (top != !!(GetWindowLongW(f.overlay, GWL_EXSTYLE) & WS_EX_TOPMOST))
        SetWindowPos(f.overlay, top ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, flags);
    if (!prev || (!top && GetWindowLongW(prev, GWL_EXSTYLE) & WS_EX_TOPMOST))
        prev = top ? HWND_TOPMOST : HWND_TOP;
    SetWindowPos(f.overlay, prev, 0, 0, 0, 0, flags);
}

// Sempre chamada na thread da janela ou, em `g_host`, na thread das sobreposições.
static void Update(Frame& f, bool repaint) {
    if (f.busy)
        return;
    if (f.finder) {
        LayoutFinder(*f.finder);
        return;
    }
    f.busy = true;
    f.contrast = g_hc.on;
    if (f.contrast) {  // a barra de título e os botões são os do Windows, nas cores do tema
        if (!g_host)
            RemoveOverlay(f);
        else if (f.overlay)  // de fora, ela só se esconde: o temporizador dela a traz de volta
            ShowWindow(f.overlay, SW_HIDE);
        f.rc = {};
        f.busy = false;
        return;
    }
    RECT r{};
    bool standard = !g_host && g_set.buttons && TitleRect(f.hwnd, &r), custom = !standard && g_set.buttons && CustomRect(f, &r);
    if (f.overlay && (standard ? f.custom : !f.custom) && (standard || custom))
        RemoveOverlay(f);  // o app trocou de tipo de barra
    if (!standard && !custom) {
        // Minimizada ou oculta: a sobreposição some junto com a janela dona, se houver.
        if (g_host) {
            if (f.overlay && IsWindowVisible(f.overlay))
                ShowWindow(f.overlay, SW_HIDE);
        } else if (f.overlay && IsWindowVisible(f.hwnd) && !IsIconic(f.hwnd)) {
            if (f.custom && g_set.buttons && g_set.appButtons && !g_set.keepSelf)  // tela cheia, por exemplo
                ShowWindow(f.overlay, SW_HIDE);
            else
                RemoveOverlay(f);
        }
        f.busy = false;
        return;
    }
    if (!f.overlay) {
        f.custom = custom;
        auto old = g_host ? nullptr : SetThreadDpiAwarenessContext(GetWindowDpiAwarenessContext(f.hwnd));
        f.overlay = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | (custom ? 0 : WS_EX_TRANSPARENT), kOverlayClass, L"",
                                    WS_POPUP | (custom ? 0 : WS_DISABLED), r.left, r.top, 1, 1, g_host ? nullptr : f.hwnd, nullptr, g_inst, &f);
        if (old)
            SetThreadDpiAwarenessContext(old);
        if (!f.overlay) {
            f.busy = false;
            return;
        }
        f.styled = repaint = true;
        f.active = GetForegroundWindow() == f.hwnd;
        if (custom)
            SetTimer(f.overlay, 1, 600, nullptr);
        else
            SetBarColor(f, true);
    }
    if (g_host)
        if (bool active = GetForegroundWindow() == f.hwnd; active != f.active) {
            f.active = active;
            repaint = true;
        }
    bool resized = r.right - r.left != f.rc.right - f.rc.left || r.bottom - r.top != f.rc.bottom - f.rc.top;
    bool moved = !EqualRect(&r, &f.rc);
    f.rc = r;
    if (f.custom && f.back.empty() && !Sample(f)) {
        // Ainda sem uma amostra da barra do app: tenta de novo no próximo ciclo.
        f.rc = {};
        SetTimer(f.overlay, 1, 120, nullptr);
        f.busy = false;
        return;
    }
    if (repaint || resized)
        Paint(f);
    else if (moved)
        SetWindowPos(f.overlay, nullptr, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    if (!IsWindowVisible(f.overlay))
        ShowWindow(f.overlay, SW_SHOWNOACTIVATE);
    if (g_host)
        Stack(f);
    f.busy = false;
}

// Os apps com barra própria mudam de cor e de modo sem avisar.
static void Watch(Frame& f) {
    if (!IsWindowVisible(f.hwnd) || IsIconic(f.hwnd))
        return;
    SetTimer(f.overlay, 1, GetForegroundWindow() == f.hwnd ? 400 : 1500, nullptr);
    if (f.rc.right > f.rc.left && f.probed) {
        POINT c{f.rc.right - MulDiv(16, Dpi(f.hwnd), 96), (f.rc.top + f.rc.bottom) / 2};
        if (HitTest(f.hwnd, c.x, c.y) != HTCLOSE)
            f.probed = false;
    }
    bool changed = Sample(f);
    if (changed)  // a cor ainda pode estar mudando, como ao abrir o app
        SetTimer(f.overlay, 1, 100, nullptr);
    Update(f, changed);
}

static void Press(HWND h, int button) {
    PostMessageW(h, WM_SYSCOMMAND, button == 0 ? SC_CLOSE : button == 1 ? SC_MINIMIZE : IsZoomed(h) ? SC_RESTORE : SC_MAXIMIZE, 0);
}

// Nas janelas comuns, a sobreposição é transparente ao mouse e quem responde é a
// própria janela. Nos apps com barra própria, ela recebe os cliques.
static LRESULT CALLBACK OverlayProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCCREATE)
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
    auto* f = (Frame*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!f)
        return DefWindowProcW(h, m, w, l);
    if (m == WM_NCDESTROY) {
        SetWindowLongPtrW(h, GWLP_USERDATA, 0);
        f->overlay = nullptr;
        f->styled = false;
        return DefWindowProcW(h, m, w, l);
    }
    if (!f->custom)
        return DefWindowProcW(h, m, w, l);
    POINT p{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
    if (m >= WM_MOUSEFIRST && m <= WM_MOUSELAST)
        ClientToScreen(h, &p);
    LPARAM pos = MAKELPARAM(p.x, p.y);
    bool edge = !IsZoomed(f->hwnd) && p.y - f->rc.top < MulDiv(4, Dpi(f->hwnd), 96);
    int i = ButtonAt(*f, p);
    if (i >= 0 && !ButtonEnabled(f->hwnd, i))
        i = -1;
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_TIMER:
            Watch(*f);
            return 0;
        case WM_MOUSEMOVE: {
            SetCursor(LoadCursorW(nullptr, edge && i < 0 ? IDC_SIZENS : IDC_ARROW));
            if (i != f->hover) {
                f->hover = i;
                Paint(*f);
            }
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            return 0;
        }
        case WM_MOUSELEAVE:
            f->hover = -1;
            Paint(*f);
            return 0;
        case WM_LBUTTONDOWN:
            SetForegroundWindow(f->hwnd);
            if (i >= 0) {
                f->pressed = i;
                SetCapture(h);
                Paint(*f);
            } else {
                PostMessageW(f->hwnd, WM_NCLBUTTONDOWN, edge ? HTTOP : HTCAPTION, pos);
            }
            return 0;
        case WM_LBUTTONUP:
            if (f->pressed >= 0) {
                bool hit = i == f->pressed;
                f->pressed = -1;
                ReleaseCapture();
                Paint(*f);
                if (hit)
                    Press(f->hwnd, i);
            }
            return 0;
        case WM_LBUTTONDBLCLK:
            if (i < 0)
                Press(f->hwnd, 2);
            return 0;
        case WM_RBUTTONUP:
            PostMessageW(f->hwnd, 0x313 /*WM_POPUPSYSTEMMENU*/, 0, pos);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
