////////////////////////////////////////////////////////////////////////////////
// Menus nativos: de contexto, das barras de menus e do sistema
//
// Quando um menu vai abrir, seus itens viram "owner-draw" e a janela dona passa a
// desenhá-los aqui. O texto continua no item, então o app não percebe a diferença.
// Ao fechar, os itens voltam ao tipo original.

bool g_isExplorer;

struct MenuItem {
    UINT type = 0, id = 0;
    HMENU sub = nullptr;
    HBITMAP image = nullptr;
    HBITMAP bitmap = nullptr;  // o que estava no item: volta quando o menu fecha
    std::wstring text, keys;
    PCWSTR glyph = nullptr;
    int accel = -1;  // posição da letra sublinhada
    bool drawn = false;  // já era desenhado pelo Explorador
    int height = 0;
    bool first = false, last = false;  // pontas de uma coluna
    bool checked = false, radio = false, ours = false;
};

constexpr UINT kColumn = MFT_MENUBREAK | MFT_MENUBARBREAK;

struct Popup {
    HMENU menu = nullptr;
    HWND window = nullptr;
    HBRUSH back = nullptr;
    DWORD thread = 0;
    int dpi = 96, next = 0;
    bool dark = false, native = false, checks = false, images = false;
    bool shell = false;  // menu do Explorador, que já vem com desenho próprio
    std::vector<MenuItem> items;
};

std::mutex g_menuLock;
std::vector<Popup*> g_popups;  // cada um só é usado pela thread que o abriu
std::atomic<int> g_depth;      // chamadas em andamento dentro deste módulo

struct InCall {
    InCall() { g_depth++; }
    ~InCall() { g_depth--; }
};

// Bitmap de 32 bits com alfa pré-multiplicado.
struct Layer {
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    UINT32* px = nullptr;
    int w, h;

    Layer(int w_, int h_) : w(std::max(1, w_)), h(std::max(1, h_)) {
        BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB}};
        dc = CreateCompatibleDC(nullptr);
        // Sem memória ou sem objetos do GDI, `px` fica nulo: quem lê os pixels confere antes.
        bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
        old = SelectObject(dc, bmp);
    }
    ~Layer() {
        SelectObject(dc, old);
        DeleteObject(bmp);
        DeleteDC(dc);
    }
    Layer(const Layer&) = delete;

    void Over(int x, int y, UINT32 rgb, float a) {
        if (x < 0 || y < 0 || x >= w || y >= h || a <= 0 || !px)
            return;
        UINT32& d = px[y * w + x];
        a = std::min(a, 1.f);
        auto ch = [&](int sh) { return (UINT32)((d >> sh & 255) * (1 - a) + (rgb >> sh & 255) * a + .5f) << sh; };
        d = (UINT32)((d >> 24) * (1 - a) + 255 * a + .5f) << 24 | ch(16) | ch(8) | ch(0);
    }
    void Round(float l, float t, float r, float b, float rad, UINT32 rgb, float a) {
        float cx = (l + r) / 2, cy = (t + b) / 2, hx = (r - l) / 2 - rad, hy = (b - t) / 2 - rad;
        for (int y = std::max(0, (int)t - 1); y < std::min(h, (int)b + 2); y++)
            for (int x = std::max(0, (int)l - 1); x < std::min(w, (int)r + 2); x++) {
                float qx = std::max(fabsf(x + .5f - cx) - hx, 0.f), qy = std::max(fabsf(y + .5f - cy) - hy, 0.f);
                Over(x, y, rgb, a * std::clamp(rad + .5f - hypotf(qx, qy), 0.f, 1.f));
            }
    }
    // O GDI não escreve alfa: o texto é desenhado em branco sobre preto e usado como
    // máscara de cobertura.
    void Text(HFONT f, PCWSTR s, int n, RECT r, UINT fmt, UINT32 rgb, float a = 1) {
        int tw = r.right - r.left, th = r.bottom - r.top;
        if (tw <= 0 || th <= 0 || !n)
            return;
        Layer m(tw, th);
        if (!m.px)
            return;
        RECT t{0, 0, tw, th};
        HGDIOBJ of = SelectObject(m.dc, f);
        SetBkMode(m.dc, TRANSPARENT);
        SetTextColor(m.dc, RGB(255, 255, 255));
        DrawTextW(m.dc, s, n, &t, fmt | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        SelectObject(m.dc, of);
        GdiFlush();
        for (int y = 0; y < th; y++)
            for (int x = 0; x < tw; x++)
                if (UINT32 v = m.px[y * tw + x] >> 8 & 255)
                    Over(r.left + x, r.top + y, rgb, v / 255.f * a);
    }
};

struct MenuFonts {
    HFONT text, icon, small;
};

static int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM p) {
    *(bool*)p = true;
    return 0;
}

static const MenuFonts& Fonts(int dpi) {
    static std::mutex lock;
    static std::map<int, MenuFonts> cache;
    static std::wstring face;
    std::lock_guard l(lock);
    if (face.empty()) {
        HDC dc = GetDC(nullptr);
        for (const std::wstring& f : {StrSetting(L"font"), std::wstring(L"SF Pro Text"), std::wstring(L"SF Pro"), std::wstring(L"Inter"), std::wstring(L"Segoe UI Variable Text"), std::wstring(L"Segoe UI")}) {
            LOGFONTW lf{};
            lf.lfCharSet = DEFAULT_CHARSET;
            wcsncpy_s(lf.lfFaceName, f.c_str(), _TRUNCATE);
            bool found = false;
            if (!f.empty())
                EnumFontFamiliesExW(dc, &lf, FontFound, (LPARAM)&found, 0);
            if (found) {
                face = lf.lfFaceName;
                break;
            }
        }
        ReleaseDC(nullptr, dc);
        if (face.empty())
            face = L"Segoe UI";
    }
    auto it = cache.find(dpi);
    if (it != cache.end())
        return it->second;
    auto make = [&](PCWSTR name, float size) {
        LOGFONTW lf{};
        lf.lfHeight = -(int)(size * dpi / 96 + .5f);
        lf.lfWeight = FW_NORMAL;
        lf.lfQuality = ANTIALIASED_QUALITY;
        lf.lfCharSet = DEFAULT_CHARSET;
        wcsncpy_s(lf.lfFaceName, name, _TRUNCATE);
        return CreateFontIndirectW(&lf);
    };
    return cache[dpi] = {make(face.c_str(), 13), make(L"Segoe Fluent Icons", 14.5f), make(L"Segoe Fluent Icons", 10)};
}

// Ícones para os comandos mais comuns, em português e em inglês.
static PCWSTR GlyphFor(std::wstring t) {
    static const struct {
        PCWSTR names, glyph;
    } map[] = {
        {L"|abrir|open|", L"\uE8E5"},
        {L"|abrir em nova janela|abrir em uma nova janela|open in new window|", L"\uE8A7"},
        {L"|abrir em nova guia|abrir em uma nova guia|open in new tab|", L"\uF7ED"},
        {L"|abrir com|open with|", L"\uE7AC"},
        {L"|abrir no terminal|open in terminal|", L"\uE756"},
        {L"|abrir local do arquivo|open file location|", L"\uE838"},
        {L"|executar como administrador|run as administrator|", L"\uE7EF"},
        {L"|recortar|cut|", L"\uE8C6"},
        {L"|copiar|copy|", L"\uE8C8"},
        {L"|copiar como caminho|copiar caminho|copy as path|", L"\uE8C8"},
        {L"|colar|paste|", L"\uE77F"},
        {L"|colar atalho|criar atalho|criar atalhos|create shortcut|paste shortcut|", L"\uE71B"},
        {L"|excluir|deletar|apagar|delete|", L"\uE74D"},
        {L"|esvaziar lixeira|empty recycle bin|", L"\uE74D"},
        {L"|renomear|rename|", L"\uE8AC"},
        {L"|propriedades|properties|", L"\uE946"},
        {L"|atualizar|refresh|", L"\uE72C"},
        {L"|desfazer|undo|", L"\uE7A7"},
        {L"|refazer|redo|", L"\uE7A6"},
        {L"|selecionar tudo|select all|", L"\uE8B3"},
        {L"|imprimir|print|", L"\uE749"},
        {L"|salvar|save|", L"\uE74E"},
        {L"|salvar como|save as|", L"\uE792"},
        {L"|novo|nova|new|", L"\uE710"},
        {L"|localizar|pesquisar|procurar|find|search|", L"\uE721"},
        {L"|enviar para|send to|", L"\uE724"},
        {L"|compartilhar|share|", L"\uE72D"},
        {L"|exibir|visualizar|view|", L"\uE8A9"},
        {L"|classificar por|sort by|", L"\uE8CB"},
        {L"|agrupar por|group by|", L"\uF168"},
        {L"|personalizar|personalize|", L"\uE771"},
        {L"|personalizar esta pasta|customize this folder|", L"\uE771"},
        {L"|configurações de exibição|display settings|", L"\uE7F4"},
        {L"|restaurar versões anteriores|restaurar as versões anteriores|restore previous versions|", L"\uE81C"},
        {L"|fixar no acesso rápido|fixar em início|fixar em iniciar|fixar na barra de tarefas|pin to quick access|pin to start|pin to taskbar|", L"\uE718"},
        {L"|desafixar do acesso rápido|remover do acesso rápido|unpin from quick access|", L"\uE77A"},
        {L"|adicionar a favoritos|adicionar aos favoritos|add to favorites|", L"\uE734"},
        {L"|expandir|expand|", L"\uE70D"},
        {L"|ajuda|help|", L"\uE897"},
        {L"|configurações|ajustes|opções|settings|options|", L"\uE713"},
        {L"|restaurar|restore|", L"\uE923"},
        {L"|mover|move|", L"\uE7C2"},
        {L"|tamanho|size|", L"\uE740"},
        {L"|minimizar|minimize|", L"\uE921"},
        {L"|maximizar|maximize|", L"\uE922"},
        {L"|fechar|close|", L"\uE8BB"},
    };
    while (!t.empty() && (t.back() == L'.' || t.back() == L'…' || t.back() == L' '))
        t.pop_back();
    if (t.empty() || t.size() > 60)
        return nullptr;
    t = L"|" + Lower(t) + L"|";
    for (auto& i : map)
        if (wcsstr(i.names, t.c_str()))
            return i.glyph;
    return nullptr;
}

static int MenuDpi(HWND h) {
    UINT d = GetDpiForWindow(h);
    return d ? (int)d : 96;
}

static Popup* FindPopup(HMENU m) {
    std::lock_guard l(g_menuLock);
    for (auto* p : g_popups)
        if (p->menu == m && p->thread == GetCurrentThreadId())
            return p;
    return nullptr;
}

// WM_MEASUREITEM não diz de qual menu é o item: vale o último aberto pela thread.
static Popup* LastPopup() {
    std::lock_guard l(g_menuLock);
    for (size_t i = g_popups.size(); i-- > 0;)
        if (g_popups[i]->thread == GetCurrentThreadId())
            return g_popups[i];
    return nullptr;
}

static void Glass(HWND w, bool on, bool dark) {
    struct Accent {
        int state, flags;
        DWORD color;
        int anim;
    } a{on ? 4 /*ACCENT_ENABLE_ACRYLICBLURBEHIND*/ : 0, 0, on ? (dark ? 0xC4282422 : 0xC0FAF8F7) : 0, 0};
    struct Data {
        int attr;
        void* p;
        SIZE_T n;
    } d{19 /*WCA_ACCENT_POLICY*/, &a, sizeof a};
    static auto set = (BOOL(WINAPI*)(HWND, Data*))GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    if (set)
        set(w, &d);
    int round = on ? 2 /*DWMWCP_ROUND*/ : 0;
    COLORREF border = !on ? 0xFFFFFFFF : dark ? RGB(0x50, 0x53, 0x5A) : RGB(0xCB, 0xCE, 0xD4);
    DwmSetWindowAttribute(w, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    DwmSetWindowAttribute(w, 34 /*DWMWA_BORDER_COLOR*/, &border, sizeof border);
}

struct MenuSearch {
    HMENU menu;
    HWND found;
};

static BOOL CALLBACK FindMenuWindow(HWND h, LPARAM l) {
    auto& c = *(MenuSearch*)l;
    if (ClassOf(h) == L"#32768" && (HMENU)SendMessageW(h, 0x1E1 /*MN_GETHMENU*/, 0, 0) == c.menu)
        c.found = h;
    return !c.found;
}

static void StyleWindow(Popup& p, HDC dc) {
    if (p.window || p.native)
        return;
    HWND w = dc ? WindowFromDC(dc) : nullptr;
    if (!w || ClassOf(w) != L"#32768") {
        MenuSearch c{p.menu, nullptr};
        EnumThreadWindows(p.thread, FindMenuWindow, (LPARAM)&c);
        w = c.found;
    }
    if (!w)
        return;
    p.window = w;
    Glass(w, true, p.dark);
}

// Ao desenhar um menu, o Explorador tira a imagem do item e a guarda, com uma cópia do
// texto, no bloco apontado pelos dados do item. O texto confirma que o bloco é esse.
static HBITMAP StoredImage(ULONG_PTR data, PCWSTR text) {
    auto readable = [](ULONG_PTR p, size_t n) {
        MEMORY_BASIC_INFORMATION m{};
        return p > 0xFFFF && VirtualQuery((void*)p, &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD)) && p + n <= (ULONG_PTR)m.BaseAddress + m.RegionSize;
    };
    auto* v = (const ULONG_PTR*)data;
    size_t n = wcslen(text);
    if (!n || !readable(data, 8 * sizeof *v) || v[1] != n || !readable(v[0], n * sizeof *text) || wcsncmp((PCWSTR)v[0], text, n))
        return nullptr;
    for (int i = 3; i < 7; i++)
        if (GetObjectType((HGDIOBJ)v[i]) == OBJ_BITMAP)
            return (HBITMAP)v[i];
    return nullptr;
}

static void ReadItems(Popup& p) {
    int n = std::max(0, GetMenuItemCount(p.menu));
    std::vector<MenuItem> v((size_t)n);
    p.checks = p.images = false;
    for (int i = 0; i < n; i++) {
        WCHAR text[512]{};
        MENUITEMINFOW m{sizeof m};
        m.fMask = MIIM_FTYPE | MIIM_ID | MIIM_SUBMENU | MIIM_BITMAP | MIIM_CHECKMARKS | MIIM_STATE | MIIM_STRING | MIIM_DATA;
        m.dwTypeData = text;
        m.cch = 512;
        if (!GetMenuItemInfoW(p.menu, (UINT)i, TRUE, &m))
            continue;
        auto& d = v[(size_t)i];
        // Um item já convertido nesta abertura mantém o tipo original guardado.
        for (auto& o : p.items)
            if (o.ours && o.id == m.wID && o.sub == m.hSubMenu && (o.type & MFT_SEPARATOR) == (m.fType & MFT_SEPARATOR)) {
                m.fType &= ~(UINT)MFT_OWNERDRAW;
                if (o.type & MFT_MENUBARBREAK && m.fType & MFT_MENUBREAK)
                    m.fType ^= kColumn;
                if (!m.hbmpItem)
                    m.hbmpItem = o.bitmap;
                d.drawn = o.drawn;
                break;
            }
        // O Explorador desenha os menus dele, mas mantém o texto e a imagem nos itens.
        if (p.shell && m.fType & MFT_OWNERDRAW && (*text || m.fType & MFT_SEPARATOR)) {
            m.fType &= ~(UINT)MFT_OWNERDRAW;
            d.drawn = true;
        }
        d.bitmap = m.hbmpItem;
        if (d.drawn && !m.hbmpItem)
            m.hbmpItem = StoredImage(m.dwItemData, text);
        d.type = m.fType;
        d.id = m.wID;
        d.sub = m.hSubMenu;
        d.checked = m.fState & MFS_CHECKED;
        d.radio = m.fType & MFT_RADIOCHECK;
        d.image = m.hbmpItem ? m.hbmpItem : !d.checked ? m.hbmpUnchecked : nullptr;
        if (m.fType & (MFT_OWNERDRAW | MFT_BITMAP | MFT_RIGHTORDER))
            p.native = true;  // o app já desenha este menu
        std::wstring s = text;
        if (size_t t = s.find(L'\t'); t != s.npos) {
            d.keys = s.substr(t + 1);
            s.resize(t);
        }
        for (size_t k = 0; k < s.size(); k++) {
            if (s[k] == L'&') {
                if (k + 1 < s.size() && s[k + 1] != L'&')
                    d.accel = (int)d.text.size();
                if (++k >= s.size())
                    break;
            }
            d.text += s[k];
        }
        // Constantes HBMMENU: 1 é desenhada pelo app; 8 a 11 são as do menu do sistema.
        INT_PTR sys = (INT_PTR)d.image;
        if (sys >= 2 && sys <= 11) {
            d.image = nullptr;
            d.glyph = sys == 8 ? L"\uE8BB" : sys == 9 ? L"\uE923" : sys == 10 ? L"\uE922" : sys == 11 ? L"\uE921" : nullptr;
        }
        if (!d.image && !d.glyph)
            d.glyph = GlyphFor(d.text);
        // "Mover" e "Tamanho" só são comandos da janela no menu do sistema.
        if (d.glyph && (*d.glyph == 0xE7C2 || *d.glyph == 0xE740) && (d.id < 0xF000 || d.id > 0xF1FF))
            d.glyph = nullptr;
        p.checks |= d.checked;
        p.images |= d.image || d.glyph;
        d.ours = true;
        d.first = !i || d.type & kColumn;
        d.last = i == n - 1;
        if (i && d.first)
            v[(size_t)i - 1].last = true;
    }
    p.items = std::move(v);
}

static void Convert(Popup& p) {
    ReadItems(p);
    if (p.native || p.items.empty())
        return;
    for (size_t i = 0; i < p.items.size(); i++) {
        MENUITEMINFOW m{sizeof m};
        auto& d = p.items[i];
        m.fMask = MIIM_FTYPE;
        m.fType = d.type | MFT_OWNERDRAW;
        if (m.fType & MFT_MENUBARBREAK)  // sem a linha clara entre as colunas
            m.fType = (m.fType & ~kColumn) | MFT_MENUBREAK;
        if (d.bitmap)  // com um bitmap no item, o Windows ignora a altura pedida
            m.fMask |= MIIM_BITMAP;
        SetMenuItemInfoW(p.menu, (UINT)i, TRUE, &m);
    }
}

// Devolve um item ao estado em que o app o deixou.
static void Restore(Popup& p, UINT at) {
    WCHAR text[512]{};
    MENUITEMINFOW m{sizeof m};
    m.fMask = MIIM_FTYPE | MIIM_ID | MIIM_SUBMENU | MIIM_BITMAP | MIIM_STRING;
    m.dwTypeData = text;
    m.cch = 512;
    if (!GetMenuItemInfoW(p.menu, at, TRUE, &m) || !(m.fType & MFT_OWNERDRAW))
        return;
    auto same = [&](const MenuItem& i) { return i.ours && i.id == m.wID && i.sub == m.hSubMenu && (i.type & MFT_SEPARATOR) == (m.fType & MFT_SEPARATOR); };
    MenuItem* d = at < p.items.size() && same(p.items[at]) ? &p.items[at] : nullptr;
    for (size_t k = 0; k < p.items.size() && !d; k++)
        if (same(p.items[k]))
            d = &p.items[k];
    if (!d)
        return;
    m.fMask = MIIM_FTYPE;
    if (!d->drawn) {
        m.fType &= ~(UINT)MFT_OWNERDRAW;
        if (*text)  // sem regravar o texto e a imagem, o Windows deixa de desenhar o item
            m.fMask |= MIIM_STRING | MIIM_BITMAP;
    }
    if (d->type & MFT_MENUBARBREAK && m.fType & MFT_MENUBREAK)
        m.fType ^= kColumn;
    if (!m.hbmpItem && d->bitmap) {
        m.fMask |= MIIM_BITMAP;
        m.hbmpItem = d->bitmap;
    }
    SetMenuItemInfoW(p.menu, at, TRUE, &m);
}

// Pastas, inclusive nas janelas de abrir e salvar, área de trabalho e barra de tarefas.
static bool ShellMenus(HWND owner) {
    auto c = ClassOf(owner);
    return g_isExplorer || c == L"SHELLDLL_DefView" || c == L"NamespaceTreeControl" || c == L"SysTreeView32" || c == L"CtrlNotifySink";
}

static void OpenMenu(HWND owner, HMENU menu) {
    LoadContrast();
    if (g_hc.on)  // o menu fica como o Windows o desenha, nas cores do tema
        return;
    auto* p = FindPopup(menu);
    if (!p) {
        p = new Popup;
        p->menu = menu;
        p->thread = GetCurrentThreadId();
        std::lock_guard l(g_menuLock);
        g_popups.push_back(p);
    }
    p->dpi = MenuDpi(owner);
    p->dark = AppsDark();
    LoadAccent();  // a cor do Windows pode ter mudado
    p->shell = ShellMenus(owner);
    p->next = 0;
    Convert(*p);
    if (p->native || p->items.empty())
        return;
    MENUINFO mi{sizeof mi};
    mi.fMask = MIM_BACKGROUND;
    GetMenuInfo(menu, &mi);
    HBRUSH black = (HBRUSH)GetStockObject(BLACK_BRUSH);  // preto sem alfa: transparente no vidro
    if (mi.hbrBack != black)
        p->back = mi.hbrBack;
    mi.hbrBack = black;
    SetMenuInfo(menu, &mi);
    StyleWindow(*p, nullptr);
}

static void CloseMenu(HMENU menu) {
    auto* p = FindPopup(menu);
    if (!p)
        return;
    if (!p->native && IsMenu(menu)) {
        for (int i = 0, n = GetMenuItemCount(menu); i < n; i++)
            Restore(*p, (UINT)i);
        MENUINFO mi{sizeof mi};
        mi.fMask = MIM_BACKGROUND;
        mi.hbrBack = p->back;
        SetMenuInfo(menu, &mi);
    }
    // O Windows reaproveita a janela do menu: outro app pode usá-la sem o vidro.
    if (p->window && IsWindow(p->window))
        Glass(p->window, false, false);
    std::lock_guard l(g_menuLock);
    std::erase(g_popups, p);
    delete p;
}

static int MenuTextWidth(HFONT f, const std::wstring& s) {
    if (s.empty())
        return 0;
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, f);
    SIZE z{};
    GetTextExtentPoint32W(dc, s.c_str(), (int)s.size(), &z);
    SelectObject(dc, old);
    DeleteDC(dc);
    return z.cx;
}

static bool Measure(MEASUREITEMSTRUCT& m) {
    auto* p = LastPopup();
    if (!p || p->native || p->items.empty())
        return false;
    int n = (int)p->items.size(), at = -1;
    for (int k = 0; k < n && at < 0; k++)
        if (p->items[(size_t)((p->next + k) % n)].id == m.itemID)
            at = (p->next + k) % n;
    if (at < 0)
        return false;
    p->next = at + 1;
    StyleWindow(*p, nullptr);
    auto& i = p->items[(size_t)at];
    auto d = [&](int v) { return MulDiv(v, p->dpi, 96); };
    i.height = i.type & MFT_SEPARATOR ? d(11) : d(26);
    m.itemHeight = (UINT)(i.height + (i.first ? d(5) : 0) + (i.last ? d(5) : 0));
    auto& f = Fonts(p->dpi);
    int w = d(14) + (p->checks ? d(18) : 0) + (p->images ? d(25) : 0) + MenuTextWidth(f.text, i.text) + d(26);
    if (!i.keys.empty())
        w += d(22) + MenuTextWidth(f.text, i.keys);
    else if (i.sub)
        w += d(16);
    // O Windows soma a largura da marca de seleção aos itens owner-draw.
    m.itemWidth = (UINT)std::max(d(120), w - GetSystemMetricsForDpi(SM_CXMENUCHECK, (UINT)p->dpi));
    return true;
}

// Desenha a imagem do item. As que o próprio app desenha são pedidas a ele.
static void DrawImage(Layer& l, HWND owner, const DRAWITEMSTRUCT& d, const MenuItem& i, int x, int cy, int box, float alpha) {
    int w = box, h = box;
    if (i.image == HBMMENU_CALLBACK) {
        MEASUREITEMSTRUCT ms{};
        ms.CtlType = ODT_MENU;
        ms.itemID = i.id;
        ms.itemData = d.itemData;
        DefSubclassProc(owner, WM_MEASUREITEM, 0, (LPARAM)&ms);
        if (ms.itemWidth && ms.itemWidth < 200 && ms.itemHeight && ms.itemHeight < 200) {
            w = (int)ms.itemWidth;
            h = (int)ms.itemHeight;
        }
    } else {
        BITMAP b{};
        if (!GetObjectW(i.image, sizeof b, &b) || b.bmWidth <= 0)
            return;
        w = b.bmWidth;
        h = abs(b.bmHeight);
    }
    Layer t(w, h);
    if (!t.px)
        return;
    if (i.image == HBMMENU_CALLBACK) {
        DRAWITEMSTRUCT ds = d;
        ds.hDC = t.dc;
        ds.rcItem = {0, 0, w, h};
        ds.itemState = d.itemState & ~(UINT)ODS_SELECTED;
        DefSubclassProc(owner, WM_DRAWITEM, 0, (LPARAM)&ds);
    } else {
        HDC s = CreateCompatibleDC(nullptr);
        HGDIOBJ o = SelectObject(s, i.image);
        if (!o) {  // o bitmap está selecionado em outro DC: usa uma cópia
            HBITMAP copy = (HBITMAP)CopyImage(i.image, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
            o = SelectObject(s, copy);
            BitBlt(t.dc, 0, 0, w, h, s, 0, 0, SRCCOPY);
            SelectObject(s, o);
            DeleteObject(copy);
        } else {
            BitBlt(t.dc, 0, 0, w, h, s, 0, 0, SRCCOPY);
            SelectObject(s, o);
        }
        DeleteDC(s);
    }
    GdiFlush();
    bool hasAlpha = false;
    for (int k = 0; k < w * h && !hasAlpha; k++)
        hasAlpha = t.px[k] >> 24;
    if (!hasAlpha) {  // sem canal alfa: a cor do canto é o fundo
        UINT32 key = t.px[0];
        for (int k = 0; k < w * h; k++)
            t.px[k] = t.px[k] == key ? 0 : t.px[k] | 0xFF000000;
    }
    int dw = w, dh = h;
    if (w > box * 5 / 4 || h > box * 5 / 4) {
        dw = w >= h ? box : box * w / h;
        dh = h >= w ? box : box * h / w;
    }
    SetStretchBltMode(l.dc, HALFTONE);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(alpha * 255), AC_SRC_ALPHA};
    GdiAlphaBlend(l.dc, x + (box - dw) / 2, cy - dh / 2, dw, dh, t.dc, 0, 0, w, h, bf);
    GdiFlush();
}

static bool Draw(HWND owner, const DRAWITEMSTRUCT& d) {
    auto* p = FindPopup((HMENU)d.hwndItem);
    if (!p || p->native)
        return false;
    // Itens podem repetir o identificador: desempata pela posição.
    int at = -1, best = INT_MAX, top = 0, n = (int)p->items.size();
    auto u = [&](int v) { return MulDiv(v, p->dpi, 96); };
    for (int k = 0; k < n; k++) {
        auto& i = p->items[(size_t)k];
        if (i.first)
            top = 0;
        if (i.id == d.itemID && abs(d.rcItem.top - top) < best) {
            best = abs(d.rcItem.top - top);
            at = k;
        }
        top += i.height + (i.first ? u(5) : 0);
    }
    if (at < 0)
        return false;
    StyleWindow(*p, d.hDC);
    auto& i = p->items[(size_t)at];
    int w = d.rcItem.right - d.rcItem.left, h = d.rcItem.bottom - d.rcItem.top;
    float s = p->dpi / 96.f;
    Layer l(w, h);
    int y0 = i.first ? u(5) : 0, y1 = h - (i.last ? u(5) : 0), cy = (y0 + y1) / 2;
    if (i.type & MFT_SEPARATOR) {
        int t = std::max(1, (int)s);
        for (int y = cy - t / 2; y < cy - t / 2 + t; y++)
            for (int x = u(14); x < w - u(14); x++)
                l.Over(x, y, p->dark ? 0xFFFFFF : 0x000000, p->dark ? .15f : .12f);
    } else {
        bool off = d.itemState & (ODS_GRAYED | ODS_DISABLED), sel = d.itemState & ODS_SELECTED && !off;
        if (sel)
            l.Round((float)u(5), (float)y0, (float)(w - u(5)), (float)y1, 6 * s, AccentColor(), 1);
        UINT32 ink = sel ? 0xFFFFFF : p->dark ? 0xF2F3F5 : 0x1A1C20;
        float a = off ? .34f : 1;
        auto& f = Fonts(p->dpi);
        int x = u(14);
        if (p->checks) {
            if (i.checked && i.radio)
                l.Round(x + 3 * s, cy - 3 * s, x + 9 * s, cy + 3 * s, 3 * s, ink, a);
            else if (i.checked)
                l.Text(f.small, L"\uE73E", 1, {x - u(2), y0, x + u(14), y1}, DT_CENTER, ink, a);
            x += u(18);
        }
        if (p->images) {
            if (i.image && !(i.checked && i.image != HBMMENU_CALLBACK && !i.glyph && p->checks && i.text.empty()))
                DrawImage(l, owner, d, i, x, cy, u(16), a);
            else if (i.glyph)
                l.Text(f.icon, i.glyph, 1, {x - u(2), y0, x + u(18), y1}, DT_CENTER, ink, a * (sel ? 1 : .86f));
            x += u(25);
        }
        RECT t{x, y0, w - u(12), y1 - u(1)};
        l.Text(f.text, i.text.c_str(), (int)i.text.size(), t, DT_LEFT, ink, a);
        if (i.accel >= 0 && !(d.itemState & ODS_NOACCEL)) {
            int a0 = MenuTextWidth(f.text, i.text.substr(0, (size_t)i.accel)), a1 = MenuTextWidth(f.text, i.text.substr(0, (size_t)i.accel + 1));
            for (int q = x + a0; q < x + a1; q++)
                l.Over(q, cy + u(8), ink, a);
        }
        if (!i.keys.empty())
            l.Text(f.text, i.keys.c_str(), (int)i.keys.size(), {x, y0, w - u(16), y1 - u(1)}, DT_RIGHT, ink, a * (sel ? .9f : .5f));
        else if (i.sub)
            l.Text(f.small, L"\uE76C", 1, {w - u(28), y0, w - u(12), y1}, DT_CENTER, ink, a * (sel ? 1 : .7f));
    }
    BitBlt(d.hDC, d.rcItem.left, d.rcItem.top, w, h, l.dc, 0, 0, SRCCOPY);
    // Impede que o Windows desenhe a própria seta de submenu por cima.
    ExcludeClipRect(d.hDC, d.rcItem.left, d.rcItem.top, d.rcItem.right, d.rcItem.bottom);
    return true;
}

// Itens owner-draw perdem o atalho pela letra sublinhada: refaz a busca aqui.
static LRESULT MenuChar(HMENU menu, WCHAR ch) {
    auto* p = FindPopup(menu);
    if (!p || p->native || !ch)
        return 0;
    auto up = [](WCHAR c) { return (WCHAR)(ULONG_PTR)CharUpperW((PWSTR)(ULONG_PTR)c); };
    int n = (int)p->items.size(), cur = -1;
    for (int k = 0; k < n; k++)
        if (GetMenuState(menu, (UINT)k, MF_BYPOSITION) & MF_HILITE)
            cur = k;
    for (int pass = 0; pass < 2; pass++) {
        std::vector<int> hit;
        for (int k = 0; k < n; k++) {
            auto& i = p->items[(size_t)k];
            if (i.text.empty() || (pass && i.accel >= 0))
                continue;
            size_t c = pass ? 0 : i.accel < 0 ? std::wstring::npos : (size_t)i.accel;
            if (c < i.text.size() && up(i.text[c]) == up(ch))
                hit.push_back(k);
        }
        if (hit.empty())
            continue;
        int to = hit[0];
        for (int k : hit)
            if (k > cur) {
                to = k;
                break;
            }
        return MAKELRESULT(to, hit.size() == 1 ? MNC_EXECUTE : MNC_SELECT);
    }
    return 0;
}

// Chamada de dentro de um subclasse da janela dona do menu.
static bool MenuMessage(HWND h, UINT m, WPARAM w, LPARAM l, LRESULT* r) {
    switch (m) {
        case WM_INITMENUPOPUP:
            if (!g_set.menus || g_unloading || GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_LAYOUTRTL)
                return false;
            *r = DefSubclassProc(h, m, w, l);
            OpenMenu(h, (HMENU)w);
            return true;
        case WM_UNINITMENUPOPUP:
            CloseMenu((HMENU)w);
            return false;
        case WM_MEASUREITEM:
            *r = TRUE;
            return ((MEASUREITEMSTRUCT*)l)->CtlType == ODT_MENU && Measure(*(MEASUREITEMSTRUCT*)l);
        case WM_DRAWITEM:
            *r = TRUE;
            return ((DRAWITEMSTRUCT*)l)->CtlType == ODT_MENU && Draw(h, *(DRAWITEMSTRUCT*)l);
        case WM_MENUCHAR:
            *r = MenuChar((HMENU)l, LOWORD(w));
            return *r != 0;
        case WM_ENTERIDLE:
            // Alguns menus ganham itens depois de abertos.
            if (w == MSGF_MENU)
                if (auto* p = LastPopup(); p && !p->native && GetMenuItemCount(p->menu) != (int)p->items.size())
                    Convert(*p);
            return false;
    }
    return false;
}

static LRESULT CALLBACK OwnerProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) {
    InCall in;
    LRESULT r;
    return MenuMessage(h, m, w, l, &r) ? r : DefSubclassProc(h, m, w, l);
}

static bool HasFrame(HWND h) {
    std::lock_guard g(g_lock);
    for (auto* f : g_frames)
        if (f->hwnd == h)
            return true;
    return false;
}

// As janelas comuns já têm um subclasse. As demais, como as de ícones da bandeja,
// ganham um só enquanto o menu está aberto.
// GetWindowSubclass não existe na versão dos controles usada por programas antigos.
constexpr WCHAR kOwnerProp[] = L"MacUI.MenuOwner";

struct OwnerScope {
    HWND h = nullptr;
    OwnerScope(HWND owner, UINT flags) {
        if (g_set.menus && !g_unloading && owner && !(flags & TPM_NONOTIFY) && GetWindowThreadProcessId(owner, nullptr) == GetCurrentThreadId() && !HasFrame(owner) &&
            !GetPropW(owner, kOwnerProp) && SetWindowSubclass(owner, OwnerProc, 1, 0)) {
            h = owner;
            SetPropW(h, kOwnerProp, (HANDLE)1);
        }
    }
    ~OwnerScope() {
        if (h) {
            RemoveWindowSubclass(h, OwnerProc, 1);
            RemovePropW(h, kOwnerProp);
        }
    }
};

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
TrackPopupMenuEx_t TrackPopupMenuEx_Original;
BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y, HWND owner, LPTPMPARAMS p) {
    InCall in;
    OwnerScope s(owner, flags);
    return TrackPopupMenuEx_Original(menu, flags, x, y, owner, p);
}

using TrackPopupMenu_t = decltype(&TrackPopupMenu);
TrackPopupMenu_t TrackPopupMenu_Original;
BOOL WINAPI TrackPopupMenu_Hook(HMENU menu, UINT flags, int x, int y, int reserved, HWND owner, const RECT* rc) {
    InCall in;
    OwnerScope s(owner, flags);
    return TrackPopupMenu_Original(menu, flags, x, y, reserved, owner, rc);
}

////////////////////////////////////////////////////////////////////////////////
// Barras de menus clássicas, na cor da barra de título

struct UahMenu {
    HMENU menu;
    HDC dc;
    DWORD flags;
};
struct UahDrawItem {
    DRAWITEMSTRUCT dis;
    UahMenu um;
    int position;
};

static bool MenuBarMessage(Frame& f, UINT m, WPARAM w, LPARAM l, LRESULT* r) {
    if (!f.styled || f.custom || m < 0x91 || m > 0x92 || !l)
        return false;
    HWND h = f.hwnd;
    int dpi = Dpi(h);
    COLORREF bar = BarColor(h, true);
    bool dark = GetRValue(bar) + GetGValue(bar) + GetBValue(bar) < 384;
    if (m == 0x91) {  // WM_UAHDRAWMENU
        auto* u = (UahMenu*)l;
        MENUBARINFO mi{sizeof mi};
        RECT win;
        if (!GetMenuBarInfo(h, OBJID_MENU, 0, &mi) || !GetWindowRect(h, &win))
            return false;
        RECT rc = mi.rcBar;
        OffsetRect(&rc, -win.left, -win.top);
        rc.bottom += 1;
        HBRUSH b = CreateSolidBrush(bar);
        FillRect(u->dc, &rc, b);
        DeleteObject(b);
        *r = TRUE;
        return true;
    }
    auto* u = (UahDrawItem*)l;  // WM_UAHDRAWMENUITEM
    WCHAR text[256]{};
    MENUITEMINFOW mi{sizeof mi};
    mi.fMask = MIIM_STRING | MIIM_FTYPE | MIIM_BITMAP;
    mi.dwTypeData = text;
    mi.cch = 256;
    if (!GetMenuItemInfoW(u->um.menu, (UINT)u->position, TRUE, &mi) || !text[0] || mi.hbmpItem || mi.fType & MFT_OWNERDRAW)
        return false;
    UINT st = u->dis.itemState;
    RECT rc = u->dis.rcItem;
    int cw = rc.right - rc.left, ch = rc.bottom - rc.top;
    Layer t(cw, ch);
    if (!t.px)
        return false;
    UINT32 back = 0xFF000000 | GetRValue(bar) << 16 | GetGValue(bar) << 8 | GetBValue(bar);
    std::fill_n(t.px, t.w * t.h, back);
    float s = dpi / 96.f;
    if (st & (ODS_SELECTED | ODS_HOTLIGHT))
        t.Round(1 * s, 1 * s, cw - 1 * s, ch - 1 * s, 5 * s, dark ? 0xFFFFFF : 0x000000, st & ODS_SELECTED ? .14f : .08f);
    std::wstring clean;
    int accel = -1;
    for (PCWSTR p = text; *p; p++) {
        if (*p == L'&' && *++p != L'&')
            accel = (int)clean.size();
        if (!*p)
            break;
        clean += *p;
    }
    UINT32 ink = dark ? 0xEDEEF1 : 0x1A1C20;
    float a = st & (ODS_GRAYED | ODS_DISABLED) ? .36f : st & ODS_INACTIVE ? .55f : 1;
    auto& f2 = Fonts(dpi);
    t.Text(f2.text, clean.c_str(), (int)clean.size(), {0, 0, cw, ch}, DT_CENTER, ink, a);
    if (accel >= 0 && !(st & ODS_NOACCEL)) {
        int full = MenuTextWidth(f2.text, clean), x = (cw - full) / 2;
        int a0 = MenuTextWidth(f2.text, clean.substr(0, (size_t)accel)), a1 = MenuTextWidth(f2.text, clean.substr(0, (size_t)accel + 1));
        for (int q = x + a0; q < x + a1; q++)
            t.Over(q, ch / 2 + MulDiv(8, dpi, 96), ink, a);
    }
    BitBlt(u->um.dc, rc.left, rc.top, cw, ch, t.dc, 0, 0, SRCCOPY);
    *r = TRUE;
    return true;
}

// O Windows deixa uma linha clara entre a barra de menus e o conteúdo.
static void CoverMenuLine(Frame& f) {
    if (!f.styled || f.custom || !GetMenu(f.hwnd))
        return;
    MENUBARINFO mi{sizeof mi};
    RECT win;
    if (!GetMenuBarInfo(f.hwnd, OBJID_MENU, 0, &mi) || !GetWindowRect(f.hwnd, &win) || IsRectEmpty(&mi.rcBar))
        return;
    RECT rc{mi.rcBar.left - win.left, mi.rcBar.bottom - win.top, mi.rcBar.right - win.left, mi.rcBar.bottom - win.top + 1};
    HDC dc = GetWindowDC(f.hwnd);
    HBRUSH b = CreateSolidBrush(BarColor(f.hwnd, true));
    FillRect(dc, &rc, b);
    DeleteObject(b);
    ReleaseDC(f.hwnd, dc);
}
