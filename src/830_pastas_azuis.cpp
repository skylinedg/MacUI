////////////////////////////////////////////////////////////////////////////////
// Pastas azuis e menu de contexto clássico

// Matiz entre o vermelho e o amarelo, em graus, ou -1 nas demais cores.
static float WarmHue(UINT32 p, float& s, int& v) {
    int r = p >> 16 & 255, g = p >> 8 & 255, b = p & 255, lo = std::min({r, g, b});
    v = std::max({r, g, b});
    s = v ? (float)(v - lo) / v : 0;
    if (v != r || v == lo || g < b)
        return -1.f;
    return 60.f * (g - b) / (v - lo);
}

static bool FolderYellow(UINT32 p) {
    int a = p >> 24, v;
    float s, h = WarmHue(p, s, v);
    return a >= 200 && h >= 34 && h <= 55 && s > .3f && v > a * .78f;
}

// Reconhece a pasta amarela do Windows e troca só a cor dela.
static bool PaintFolderBlue(UINT32* px, int n) {
    int solid = 0, yellow = 0, x0 = n, x1 = -1, y0 = n, y1 = -1;
    for (int i = 0; i < n * n; i++) {
        if (px[i] >> 24 < 200)
            continue;
        solid++;
        x0 = std::min(x0, i % n);
        x1 = std::max(x1, i % n);
        y0 = std::min(y0, i / n);
        y1 = std::max(y1, i / n);
        yellow += FolderYellow(px[i]);
    }
    float w = (float)(x1 - x0 + 1) / n, h = (float)(y1 - y0 + 1) / n;
    if (solid * 10 < n * n * 4 || yellow * 100 < solid * 42 || w < .78f || h < .55f || h > .9f || w < h)
        return false;
    for (int i = 0; i < n * n; i++) {
        float s;
        int v;
        float hh = WarmHue(px[i], s, v);
        if (hh < 24 || hh > 60 || s < .12f)
            continue;
        float V = v * .97f, S = s * .84f, t = (212 - (hh - 24) * .28f) / 60 - 3;  // entre o ciano e o azul
        auto ch = [&](float k) { return (UINT32)(V * (1 - S * k) + .5f); };
        px[i] = (px[i] & 0xFF000000) | ch(1) << 16 | ch(std::clamp(t, 0.f, 1.f)) << 8 | ch(0);
    }
    return true;
}

static HMODULE ModuleOf(void* address) {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (PCWSTR)address, &m);
    return m;
}

// O Windows guarda ícones já prontos em um cache comum a todos os processos. Eles são
// gerados em um bitmap quadrado só deles, que precisa continuar com a cor original.
static bool IsIconBitmap(HDC dc) {
    BITMAP b{};
    POINT o{}, v{};
    GetWindowOrgEx(dc, &o);
    GetViewportOrgEx(dc, &v);
    return GetObjectW(GetCurrentObject(dc, OBJ_BITMAP), sizeof b, &b) && b.bmWidth == abs(b.bmHeight) && !o.x && !o.y && !v.x && !v.y;
}

// Amostra de 64 pontos, lida direto da memória da imagem. Uma pasta tem pelo menos 17% de
// amarelo, o que daria uns 11 deles: quase todos os outros ícones são descartados aqui.
static bool MaybeFolder(HDC s, int sx, int sy, int n) {
    DIBSECTION d{};
    POINT o{};
    if (GetObjectW(GetCurrentObject(s, OBJ_BITMAP), sizeof d, &d) != sizeof d || !d.dsBm.bmBits || d.dsBm.bmBitsPixel != 32 || !LPtoDP(s, &(o = {sx, sy}), 1))
        return true;  // sem acesso direto: decide pela cópia
    int w = d.dsBm.bmWidth, h = abs(d.dsBm.bmHeight), down = 0, up = 0;
    if (o.x < 0 || o.y < 0 || o.x + n > w || o.y + n > h)
        return true;
    GdiFlush();
    // O Windows não informa se as linhas estão de cima para baixo ou ao contrário: testa os
    // dois casos.
    auto yellow = [&](int x, int y) { return FolderYellow(*(UINT32*)((BYTE*)d.dsBm.bmBits + (size_t)y * d.dsBm.bmWidthBytes + x * 4)); };
    for (int i = 0; i < 64; i++) {
        int x = o.x + (i % 8 * 2 + 1) * n / 16, y = o.y + (i / 8 * 2 + 1) * n / 16;
        down += yellow(x, y);
        up += yellow(x, h - 1 - y);
    }
    return down >= 3 || up >= 3;
}

// As listas de ícones são desenhadas pela biblioteca de controles comuns.
static bool FromImageList(void* caller) {
    static std::atomic<void*> yes, no;  // os últimos de cada tipo: quase sempre os mesmos
    if (caller == yes)
        return true;
    if (caller == no)
        return false;
    HMODULE m = ModuleOf(caller);
    bool r = m && GetProcAddress(m, "ImageList_DrawIndirect");
    (r ? yes : no) = caller;
    return r;
}

using GdiAlphaBlend_t = BOOL(WINAPI*)(HDC, int, int, int, int, HDC, int, int, int, int, BLENDFUNCTION);
GdiAlphaBlend_t GdiAlphaBlend_Original;
BOOL WINAPI GdiAlphaBlend_Hook(HDC d, int x, int y, int w, int h, HDC s, int sx, int sy, int sw, int sh, BLENDFUNCTION b) {
    if (sw == sh && sw >= 16 && sw <= 256 && b.AlphaFormat == AC_SRC_ALPHA && g_set.blueFolders && !g_unloading) {
        if (FromImageList(__builtin_return_address(0)) && MaybeFolder(s, sx, sy, sw) && !IsIconBitmap(d)) {
            InCall in;
            Layer t(sw, sh);
            BitBlt(t.dc, 0, 0, sw, sh, s, sx, sy, SRCCOPY);
            GdiFlush();
            if (t.px && PaintFolderBlue(t.px, sw))
                return GdiAlphaBlend_Original(d, x, y, w, h, t.dc, 0, 0, sw, sh, b);
        }
    }
    return GdiAlphaBlend_Original(d, x, y, w, h, s, sx, sy, sw, sh, b);
}

// A página Início recebe cada ícone como uma imagem só dela. O Windows lê essa imagem logo
// depois de criá-la, e é aí que ela troca de cor.
using GetDIBits_t = decltype(&GetDIBits);
GetDIBits_t GetDIBits_Original;
int WINAPI GetDIBits_Hook(HDC dc, HBITMAP bmp, UINT start, UINT lines, LPVOID bits, LPBITMAPINFO bi, UINT use) {
    int r = GetDIBits_Original(dc, bmp, start, lines, bits, bi, use);
    if (r > 0 && bits && !start && g_set.blueFolders && !g_unloading) {
        auto& h = bi->bmiHeader;
        if (h.biBitCount == 32 && h.biWidth == abs(h.biHeight) && r == h.biWidth && r >= 16 && r <= 256) {
            HMODULE storage = GetModuleHandleW(L"windows.storage.dll");
            if (storage && ModuleOf(__builtin_return_address(0)) == storage)
                if (PaintFolderBlue((UINT32*)bits, r))
                    SetDIBits(dc, bmp, start, lines, bits, bi, use);
        }
    }
    return r;
}

using CoCreateInstance_t = decltype(&CoCreateInstance);
CoCreateInstance_t CoCreateInstance_Original;
HRESULT WINAPI CoCreateInstance_Hook(REFCLSID c, LPUNKNOWN u, DWORD x, REFIID i, LPVOID* p) {
    // Sem o menu compacto do Windows 11, o Explorador abre o completo, que tem o
    // visual do MacUI.
    static const CLSID modern = {0x86CA1AA0, 0x34AA, 0x4E8B, {0xA5, 0x09, 0x50, 0xC9, 0x05, 0xBA, 0xE2, 0xA2}};
    if (g_set.menus && !g_unloading && IsEqualGUID(c, modern)) {
        if (p)
            *p = nullptr;
        return REGDB_E_CLASSNOTREG;
    }
    return CoCreateInstance_Original(c, u, x, i, p);
}

// O Explorador estende a moldura translúcida por trás da barra original, que não está
// mais lá. O conteúdo que subiu precisa de um fundo opaco.
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original;
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND h, const MARGINS* m) {
    static const MARGINS none{};
    if (m && FindWindowExW(h, nullptr, kFinderClass, nullptr))
        m = &none;
    return DwmExtendFrameIntoClientArea_Original(h, m);
}

static void FinderInit() {
    WCHAR path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR exe = wcsrchr(path, L'\\');
    g_isExplorer = exe && !_wcsicmp(exe + 1, L"explorer.exe");
    if (HMODULE g = GetModuleHandleW(L"gdi32full.dll"))
        if (auto f = (GdiAlphaBlend_t)GetProcAddress(g, "GdiAlphaBlend"))
            WindhawkUtils::SetFunctionHook(f, GdiAlphaBlend_Hook, &GdiAlphaBlend_Original);
    if (!g_isExplorer)
        return;
    WindhawkUtils::SetFunctionHook(GetDIBits, GetDIBits_Hook, &GetDIBits_Original);
    WNDCLASSW wc{};
    wc.lpfnWndProc = FinderProc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = g_inst;
    wc.lpszClassName = kFinderClass;
    RegisterClassW(&wc);
    if (HMODULE g = GetModuleHandleW(L"combase.dll"))
        if (auto f = (CoCreateInstance_t)GetProcAddress(g, "CoCreateInstance"))
            WindhawkUtils::SetFunctionHook(f, CoCreateInstance_Hook, &CoCreateInstance_Original);
    if (HMODULE d = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32))
        if (auto f = (DwmExtendFrameIntoClientArea_t)GetProcAddress(d, "DwmExtendFrameIntoClientArea"))
            WindhawkUtils::SetFunctionHook(f, DwmExtendFrameIntoClientArea_Hook, &DwmExtendFrameIntoClientArea_Original);
}

static LRESULT CALLBACK FrameProc(HWND h, UINT m, WPARAM w, LPARAM l, DWORD_PTR ref) {
    InCall in;
    Frame& f = *(Frame*)ref;
    LRESULT menu;
    if (MenuMessage(h, m, w, l, &menu) || MenuBarMessage(f, m, w, l, &menu))
        return menu;
    if (m == g_msgDetach) {
        LookDetach(f);
        if (f.finder)
            RemoveFinder(*f.finder);
        RemoveOverlay(f);
        RemovePropW(h, kFrameProp);
        return 0;
    }
    if (m == g_msgUpdate) {
        if (f.explorer && !f.finder != !g_set.explorer) {
            if (f.finder) {
                RemoveFinder(*f.finder);
                delete f.finder;
                f.finder = nullptr;
            } else {
                f.finder = new Finder;
                f.finder->top = h;
            }
        }
        if (f.explorer)
            g_set.quickLook ? LookAttach(f) : LookDetach(f);
        if (f.colored)
            SetBarColor(f, true);
        Update(f, true);
        return 0;
    }
    if (f.finder && m != WM_NCDESTROY) {
        LRESULT r = DefSubclassProc(h, m, w, l);
        if (IsWindow(h) && f.finder)  // a mensagem pode ter fechado a janela
            FinderMessage(*f.finder, m, w);
        return r;
    }
    switch (m) {
        case WM_NCHITTEST: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (!f.styled || f.custom)
                return r;
            if (r != HTCAPTION && r != HTSYSMENU && r != HTCLOSE && r != HTMINBUTTON && r != HTMAXBUTTON && r != HTHELP)
                return r;
            int i = ButtonAt(f, {GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            if (i < 0 || !ButtonEnabled(h, i))
                return HTCAPTION;
            return i == 0 ? HTCLOSE : i == 1 ? HTMINBUTTON : HTMAXBUTTON;
        }
        case WM_NCMOUSEMOVE:
            if (f.styled && !f.custom) {
                int i = w == HTCLOSE ? 0 : w == HTMINBUTTON ? 1 : w == HTMAXBUTTON ? 2 : -1;
                if (i != f.hover) {
                    f.hover = i;
                    if (i < 0)
                        f.pressed = -1;
                    Paint(f);
                }
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE | TME_NONCLIENT, h, 0};
                TrackMouseEvent(&t);
            }
            break;
        case WM_NCMOUSELEAVE:
            if (f.styled && !f.custom && f.hover >= 0) {
                f.hover = f.pressed = -1;
                Paint(f);
            }
            break;
        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK:
            if (f.styled && !f.custom && (w == HTCLOSE || w == HTMINBUTTON || w == HTMAXBUTTON)) {
                f.pressed = w == HTCLOSE ? 0 : w == HTMINBUTTON ? 1 : 2;
                Paint(f);
                return 0;
            }
            break;
        case WM_NCLBUTTONUP:
            if (f.styled && !f.custom && f.pressed >= 0) {
                int i = w == HTCLOSE ? 0 : w == HTMINBUTTON ? 1 : w == HTMAXBUTTON ? 2 : -1;
                bool hit = i == f.pressed;
                f.pressed = -1;
                Paint(f);
                if (hit)
                    Press(h, i);
                return 0;
            }
            break;
        case WM_GETTITLEBARINFOEX: {
            // Posiciona os layouts de ajuste junto ao botão verde.
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (f.styled && !f.custom && l) {
                auto* t = (TITLEBARINFOEX*)l;
                float s = Dpi(h) / 96.f;
                const int slot[] = {5, 2, 3};
                for (int i = 0; i < 3; i++) {
                    int x = f.rc.left + (int)ButtonX(f, i), d = (int)(9 * s);
                    t->rgrect[slot[i]] = {x - d, f.rc.top, x + d, f.rc.bottom};
                }
            }
            return r;
        }
        case WM_NCACTIVATE: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            CoverMenuLine(f);
            if (f.active != !!w) {
                f.active = w;
                if (f.styled) {
                    if (!f.custom)
                        SetBarColor(f, true);
                    Update(f, true);
                }
            }
            return r;
        }
        case WM_NCPAINT: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            CoverMenuLine(f);
            return r;
        }
        case WM_WINDOWPOSCHANGED:
        case WM_SHOWWINDOW: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            Update(f, false);
            return r;
        }
        case WM_SETTEXT:
        case WM_STYLECHANGED:
        case WM_DPICHANGED: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (f.styled)
                Update(f, true);
            return r;
        }
        case WM_SYSCOLORCHANGE:
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED: {
            // Chegam várias vezes a cada troca de tema: só redesenha se a cor mudou.
            LRESULT r = DefSubclassProc(h, m, w, l);
            LoadContrast();
            if (f.contrast != g_hc.on) {  // um tema de contraste entrou ou saiu
                Update(f, true);
            } else if (f.styled && f.custom) {
                SetTimer(f.overlay, 1, 100, nullptr);
            } else if (f.styled) {
                bool changed = BarColor(h, f.active) != f.color;
                if (changed)
                    SetBarColor(f, true);
                Update(f, changed);
            }
            return r;
        }
        case WM_DESTROY:
            f.busy = true;  // não recria a sobreposição durante a destruição
            break;
        case WM_NCDESTROY: {
            LookDetach(f);
            RemovePropW(h, kFrameProp);
            LRESULT r = DefSubclassProc(h, m, w, l);
            {
                std::lock_guard g(g_lock);
                std::erase(g_frames, &f);
            }
            if (f.finder && f.finder->hook)
                UnhookWindowsHookEx(f.finder->hook);
            delete f.finder;
            delete &f;
            return r;
        }
    }
    return DefSubclassProc(h, m, w, l);
}

static void Attach(HWND h) {
    if (!IsCandidate(h))
        return;
    WCHAR cls[64]{};
    GetClassNameW(h, cls, 64);
    if (!wcscmp(cls, kOverlayClass))
        return;
    auto* f = new Frame;
    f->hwnd = h;
    f->explorer = g_isExplorer && !wcscmp(cls, L"CabinetWClass");
    if (f->explorer && g_set.explorer) {
        f->finder = new Finder;
        f->finder->top = h;
    }
    {
        std::lock_guard g(g_lock);
        for (auto* i : g_frames)
            if (i->hwnd == h) {
                delete f;
                return;
            }
        g_frames.push_back(f);
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(h, FrameProc, (DWORD_PTR)f)) {
        std::lock_guard g(g_lock);
        std::erase(g_frames, f);
        delete f;
        return;
    }
    if (f->explorer && g_set.quickLook)
        LookAttach(*f);
    SetPropW(h, kFrameProp, (HANDLE)1);
}
