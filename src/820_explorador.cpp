////////////////////////////////////////////////////////////////////////////////
// Explorador de Arquivos no estilo Finder
//
// As abas, a barra de endereço e a barra de comandos do Explorador ficam em uma única
// janela filha, que é ocultada. No lugar dela entra uma barra própria, e o conteúdo
// da pasta sobe para ocupar o espaço que sobrou.

constexpr float kBarH = 52, kTabsH = 34, kStatusH = 26;
constexpr WCHAR kFinderClass[] = L"MacUI.Finder";

std::recursive_mutex g_drawLock;  // cada janela do Explorador tem a própria thread

enum FinderAction { FA_CLOSE = 1, FA_MIN, FA_ZOOM, FA_BACK, FA_FORWARD, FA_TITLE, FA_ICONS, FA_LIST, FA_COLUMNS, FA_GALLERY, FA_SORT, FA_NEWFOLDER, FA_SHARE, FA_MORE, FA_SEARCH, FA_CLEAR, FA_NEWTAB, FA_ENTER, FA_TAB = 100, FA_TABCLOSE = 200 };

struct Finder {
    HWND top{}, bar{}, tab{}, tip{};
    std::vector<HWND> tabs;
    std::map<HWND, HWND> panes;  // painel de navegação de cada aba
    std::vector<std::pair<Rect, int>> regs;
    std::wstring title, info, path, home, query;  // home: pasta em que a busca começou
    int hot = 0, down = 0, view = 0, side = 0;
    bool back = false, forward = false, active = true, selection = false, results = false, gone = false;
    int field = 0;  // 0 nenhum, 1 caminho, 2 busca
    TextField text;
    HHOOK hook{};
    POINT press{};
};

constexpr UINT_PTR kRedrawTimer = 3;

struct FinderLook {
    bool dark;
    UINT32 side, content;
    D2D1_COLOR_F ink, dim, faint, hover, fill, line;
};

static FinderLook Look() {
    if (g_hc.on) {  // o fundo e o texto do tema; os realces viram contornos (Canvas::Plate)
        const UINT32 back = g_hc.window;
        const auto ink = C(g_hc.text), none = C(back, 0);
        return {Luminance(back) < .18f, back, back, ink, ink, C(g_hc.gray), none, none, ink};
    }
    if (AppsDark())
        return {true, 0x232428, 0x191919, C(0xFFFFFF, .92f), C(0xFFFFFF, .52f), C(0xFFFFFF, .24f), C(0xFFFFFF, .09f), C(0xFFFFFF, .10f), C(0xFFFFFF, .09f)};
    return {false, 0xEFF0F4, 0xFFFFFF, C(0x16181D, .94f), C(0x16181D, .54f), C(0x16181D, .26f), C(0x16181D, .07f), C(0x16181D, .065f), C(0x000000, .09f)};
}

static float FinderScale(const Finder& f) { return Dpi(f.top) / 96.f; }
static float FinderHeight(const Finder& f) { return kBarH + (f.tabs.size() > 1 ? kTabsH : 0); }

// Desenha em uma camada opaca e copia para a janela.
static void Present(HDC dc, int w, int h, float scale, const std::function<void(Canvas&)>& f) {
    if (w <= 0 || h <= 0)
        return;
    std::lock_guard l(g_drawLock);
    try {
        if (!G) {
            auto g = std::make_unique<Gfx>();
            g->Init(StrSetting(L"font"), false);
            G = std::move(g);
        }
        Layer t(w, h);
        if (!t.px)
            return;
        G->DrawOn(t.dc, w, h, scale, f);
        GdiFlush();
        for (int i = 0; i < w * h; i++)  // a moldura do Explorador é translúcida
            t.px[i] |= 0xFF000000;
        BitBlt(dc, 0, 0, w, h, t.dc, 0, 0, SRCCOPY);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Explorador: %08X", (int)e.code());
    }
}

static HWND FindDeep(HWND root, PCWSTR cls) {
    if (HWND h = FindWindowExW(root, nullptr, cls, nullptr))
        return h;
    for (HWND h = nullptr; (h = FindWindowExW(root, h, nullptr, nullptr));) {
        if (HWND r = FindDeep(h, cls))
            return r;
    }
    return nullptr;
}

// Painel de navegação de uma aba. A procura percorre todas as janelas dela, então a
// resposta fica guardada enquanto valer.
static HWND NavPane(Finder& f, HWND tab) {
    if (!tab)
        return nullptr;
    HWND& ns = f.panes[tab];
    if (!ns || !IsChild(tab, ns))
        ns = FindDeep(tab, L"NamespaceTreeControl");
    return ns;
}

////////////////////////////////////////////////////////////////////////////////
// Navegação

static com_ptr<IShellBrowser> Browser(const Finder& f) {
    com_ptr<IShellBrowser> b;
    if (f.tab && IsWindow(f.tab))
        b.copy_from((IShellBrowser*)SendMessageW(f.tab, WM_USER + 7, 0, 0));  // CWM_GETISHELLBROWSER
    return b;
}

static com_ptr<IShellView> View(const Finder& f) {
    com_ptr<IShellView> v;
    if (auto b = Browser(f))
        b->QueryActiveShellView(v.put());
    return v;
}

static void FinderClick(Finder& f, int id);
static void LayoutFinder(Finder& f);

static bool Browse(const Finder& f, const std::wstring& where) {
    PIDLIST_ABSOLUTE id = nullptr;
    auto b = Browser(f);
    if (!b || where.empty() || FAILED(SHParseDisplayName(where.c_str(), nullptr, &id, 0, nullptr)) || !id)
        return false;
    HRESULT hr = b->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    CoTaskMemFree(id);
    return SUCCEEDED(hr);
}

// Abre uma pasta de busca do Windows. Aceita os mesmos filtros do Explorador, como
// "tipo:imagem" ou "tamanho:>1MB".
static HRESULT Search(const Finder& f, const std::wstring& query, const std::wstring& where) {
    com_ptr<ISearchFolderItemFactory> folder;
    PIDLIST_ABSOLUTE id = nullptr;
    auto b = Browser(f);
    HRESULT hr = b ? Ui::SearchFolder(query, where, folder) : E_FAIL;
    if (SUCCEEDED(hr)) {
        folder->SetDisplayName(Tr(L"Resultados da Busca", L"Search Results"));
        hr = folder->GetIDList(&id);
    }
    if (SUCCEEDED(hr))
        hr = b->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    CoTaskMemFree(id);
    return hr;
}

static void InvokeVerb(const Finder& f, const char* verb, UINT scope) {
    com_ptr<IContextMenu> m;
    auto v = View(f);
    if (!v || FAILED(v->GetItemObject(scope, __uuidof(IContextMenu), m.put_void())))
        return;
    HMENU h = CreatePopupMenu();
    m->QueryContextMenu(h, 0, 1, 0x7FFF, CMF_NORMAL);
    CMINVOKECOMMANDINFO ci{sizeof ci};
    ci.hwnd = f.top;
    ci.lpVerb = verb;
    ci.nShow = SW_SHOWNORMAL;
    m->InvokeCommand(&ci);
    DestroyMenu(h);
}

static void FocusView(const Finder& f) {
    if (auto v = View(f)) {
        HWND h = nullptr;
        if (SUCCEEDED(v->GetWindow(&h)) && h)
            SetFocus(h);
    }
}

static void Chord(const Finder& f, std::initializer_list<WORD> keys) {
    FocusView(f);
    Ui::SendChord(keys);
}

static void PaintFinder(Finder& f) {
    if (f.bar)
        InvalidateRect(f.bar, nullptr, FALSE);
}

static void ReadFinder(Finder& f) {
    std::wstring title, info, path;
    int view = f.view;
    bool back = false, forward = false, selection = false;
    auto v = View(f);
    if (auto fv = v ? v.try_as<IFolderView2>() : nullptr) {
        com_ptr<IShellItem> it;
        PWSTR s = nullptr;
        if (SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(it.put())))) {
            if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &s)))
                title = s;
            CoTaskMemFree(s);
            s = nullptr;
            if (SUCCEEDED(it->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &s)))
                path = s;
            CoTaskMemFree(s);
        }
        int n = 0, sel = 0, size = 0;
        FOLDERVIEWMODE mode = FVM_AUTO;
        fv->ItemCount(SVGIO_ALLVIEW, &n);
        fv->ItemCount(SVGIO_SELECTION, &sel);
        fv->GetViewModeAndIconSize(&mode, &size);
        selection = sel > 0;
        info = sel ? std::to_wstring(sel) + Tr(L" de ", L" of ") + std::to_wstring(n) + (n == 1 ? Tr(L" selecionado", L" selected") : Tr(L" selecionados", L" selected")) : n == 0 ? Tr(L"Nenhum item", L"No items") : std::to_wstring(n) + (n == 1 ? Tr(L" item", L" item") : Tr(L" itens", L" items"));
        view = mode == FVM_DETAILS ? FA_LIST : mode == FVM_LIST || mode == FVM_SMALLICON ? FA_COLUMNS : mode == FVM_ICON && size > 160 ? FA_GALLERY : mode == FVM_ICON || mode == FVM_TILE ? FA_ICONS : 0;
    }
    if (title.empty()) {
        WCHAR t[260]{};
        InternalGetWindowText(f.top, t, 260);
        title = t;
        if (size_t p = title.rfind(L" - "); p != title.npos)
            title.resize(p);
    }
    if (path.find(L"search-ms:") != path.npos) {
        f.results = true;
    } else if (f.results) {
        f.results = false;
        f.home.clear();
    }
    if (f.results)
        title = Tr(L"Resultados da Busca", L"Search Results");
    if (auto b = Browser(f)) {
        static const GUID sid = {0x7EBFDD80, 0xAD18, 0x11D3, {0xA4, 0xC5, 0x00, 0xC0, 0x4F, 0x72, 0xD6, 0xB8}};
        com_ptr<ITravelLogStg> log;
        auto sp = b.try_as<IServiceProvider>();
        DWORD n = 0, p = 0;
        if (sp && SUCCEEDED(sp->QueryService(sid, __uuidof(ITravelLogStg), log.put_void()))) {
            log->GetCount(0x10 /*TLEF_RELATIVE_BACK*/, &p);
            log->GetCount(0x20 /*TLEF_RELATIVE_FORE*/, &n);
        }
        back = p > 0;
        forward = n > 0;
    }
    int side = 0;
    if (HWND tree = NavPane(f, f.tab); tree && IsWindowVisible(tree)) {
        RECT r;
        GetWindowRect(GetParent(tree), &r);
        MapWindowPoints(nullptr, f.top, (POINT*)&r, 2);
        side = r.right;
    }
    if (title == f.title && info == f.info && path == f.path && view == f.view && back == f.back && forward == f.forward && side == f.side && selection == f.selection)
        return;
    f.title = title;
    f.info = info;
    f.path = path;
    f.view = view;
    f.back = back;
    f.forward = forward;
    f.side = side;
    f.selection = selection;
    PaintFinder(f);
}

////////////////////////////////////////////////////////////////////////////////
// Barra

static void DrawFinder(Finder& f, Canvas& c, float W, float H) {
    auto k = Look();
    f.regs.clear();
    auto add = [&](Rect r, int id) { f.regs.push_back({r, id}); };
    auto hot = [&](int id) { return f.hot == id; };
    float side = std::min(f.side / FinderScale(f), W);
    c.dc->Clear(C(k.content));
    c.dc->FillRectangle({0, 0, side, H}, c.Brush(C(k.side)).get());

    int light = f.hot >= FA_CLOSE && f.hot <= FA_ZOOM ? f.hot - 1 : -1;
    const bool atRight = !g_set.left;
    const float lights = atRight ? W - 61 : 21;
    DrawTrafficLights(c, lights, 26, f.active, light, f.down && f.down == f.hot ? f.down - 1 : -1, k.dark, true, IsZoomed(f.top), atRight);
    for (int i = 0; i < 3; i++) {
        const float x0 = lights - 10 + LightSlot(i, atRight) * 20.f;
        add({x0, 15, x0 + 20, 37}, FA_CLOSE + i);
    }

    auto ink = f.active ? k.ink : k.dim;
    float x = std::max(side, atRight ? 0.f : 78.f) + 12;
    // Voltar e avançar
    c.Plate({x, 11, x + 66, 41}, 15, k.fill);
    for (int i = 0; i < 2; i++) {
        bool on = i ? f.forward : f.back;
        Rect r{x + i * 33.f, 11, x + 33 + i * 33.f, 41};
        if (on && hot(FA_BACK + i))
            c.Plate({r.left + 2, r.top + 2, r.right - 2, r.bottom - 2}, 13, k.hover, true);
        c.Icon(i ? L"\uE76C" : L"\uE76B", r, 13, on ? ink : k.faint);
        if (on)
            add(r, FA_BACK + i);
    }
    c.dc->FillRectangle({x + 33, 18, x + 34, 34}, c.Brush(k.line).get());
    x += 80;

    // Da direita para a esquerda: busca, mais, compartilhar, nova pasta, ordem, modos
    float right = atRight ? W - 80 : W - 12, room = right + 12 - x;
    bool wide = room > 640, editing = f.field == 1;  // o caminho em edição ocupa o lugar dos botões
    float sw = wide ? 190 : 34;
    if (f.field == 2)
        sw = std::max(sw, 190.f);
    Rect sr{right - sw, 11, right, 41};
    c.Plate(sr, 15, hot(FA_SEARCH) && sw < 40 ? k.hover : k.fill, hot(FA_SEARCH) && sw < 40);
    bool typing = f.field == 2, results = !f.home.empty();
    if (typing)
        c.Stroke({sr.left + 1, sr.top + 1, sr.right - 1, sr.bottom - 1}, 14, C(AccentColor(), .8f), 2);
    c.Icon(L"\uE721", {sr.left + 2, sr.top, sr.left + 32, sr.bottom}, 13, sw < 40 ? ink : k.dim);
    add(sr, FA_SEARCH);
    if (sw > 40) {
        Rect tr{sr.left + 32, sr.top, sr.right - (typing || results ? 28 : 10), sr.bottom - 1};
        if (typing)
            c.Clip(tr, 0, [&] { f.text.Draw(c, tr, 13, Tr(L"Buscar", L"Search"), true, k.ink, k.dim); });
        else if (results)
            c.Text(f.query, tr, 13, ink);
        else
            c.Text(Tr(L"Buscar", L"Search"), tr, 13, k.dim);
        if (results || (typing && !f.text.s.empty())) {
            c.Dot(sr.right - 16, 26, 7.5f, k.dim);
            c.Icon(L"\uE711", {sr.right - 24, 18, sr.right - 8, 34}, 7.5f, C(k.content));
            add({sr.right - 28, 11, sr.right, 41}, FA_CLEAR);
        }
    }
    right = sr.left - 10;
    const struct {
        int id;
        PCWSTR glyph;
        float need;
        bool on;
    } tools[] = {{FA_MORE, L"\uE712", 0, true}, {FA_SHARE, L"\uE72D", 560, f.selection}, {FA_NEWFOLDER, L"\uE8F4", 500, true}, {FA_SORT, L"\uE8CB", 440, true}};
    for (auto& t : tools) {
        if (editing || room < t.need)
            continue;
        Rect r{right - 34, 11, right, 41};
        if (t.on && hot(t.id))
            c.Plate(r, 15, k.hover, true);
        c.Icon(t.glyph, r, 16, t.on ? ink : k.faint);
        if (t.on)
            add(r, t.id);
        right -= 37;
    }
    if (room > 380 && !editing) {
        const PCWSTR g[] = {L"\uE8A9", L"\uE8FD", nullptr, L"\uE8B9"};
        right -= 6;
        Rect box{right - 136, 11, right, 41};
        c.Plate(box, 15, k.fill);
        for (int i = 0; i < 4; i++) {
            Rect r{box.left + i * 34, 11, box.left + (i + 1) * 34, 41};
            const bool chosen = f.view == FA_ICONS + i;
            const auto mark = chosen && g_hc.on ? OnAccent() : ink;
            if (chosen)
                c.Fill({r.left + 2, r.top + 2, r.right - 2, r.bottom - 2}, 13, g_hc.on ? C(AccentColor()) : k.dark ? C(0xFFFFFF, .16f) : C(0xFFFFFF));
            else if (hot(FA_ICONS + i))
                c.Plate({r.left + 2, r.top + 2, r.right - 2, r.bottom - 2}, 13, k.hover, true);
            if (g[i]) {
                c.Icon(g[i], r, 15, mark);
            } else {
                float x0 = r.left + 9.5f, y0 = 19.5f;
                c.Stroke({x0, y0, x0 + 15, y0 + 13}, 2.5f, mark, 1.15f);
                for (float d : {5.f, 10.f})
                    c.Line(x0 + d, y0, x0 + d, y0 + 13, mark, 1.15f);
            }
            add(r, FA_ICONS + i);
        }
        right = box.left - 14;
    }

    // Título ou edição do caminho
    if (editing) {
        Rect r{x - 6, 11, right, 41};
        c.Plate(r, 9, k.fill);
        c.Stroke({r.left + 1, r.top + 1, r.right - 1, r.bottom - 1}, 8, C(AccentColor(), .8f), 2);
        Rect tr{r.left + 11, r.top, r.right - 10, r.bottom - 1};
        c.Clip(tr, 0, [&] { f.text.Draw(c, tr, 13, Tr(L"Ir para a pasta…", L"Go to folder…"), true, k.ink, k.dim); });
    } else if (right - x > 40) {
        float tw = std::min(TextWidth(f.title, 15, 700), right - x);
        if (hot(FA_TITLE))
            c.Plate({x - 8, 7, x + std::max(tw, 60.f) + 10, 45}, 9, k.hover, true);
        c.Text(f.title, {x, 9, right, 29}, 15, ink, 700);
        c.Text(f.info, {x, 27, right, 43}, 11, k.dim);
        add({x - 8, 7, x + std::max(tw, 60.f) + 10, 45}, FA_TITLE);
    }

    if (f.tabs.size() < 2)
        return;
    // Abas
    c.dc->FillRectangle({0, kBarH, W, H}, c.Brush(C(k.side)).get());
    float n = (float)f.tabs.size(), w = (W - 16 - 34) / n;
    for (size_t i = 0; i < f.tabs.size(); i++) {
        Rect r{8 + i * w + 2, kBarH + 3, 8 + (i + 1) * w - 2, H - 5};
        bool cur = f.tabs[i] == f.tab, over = hot(FA_TAB + (int)i) || hot(FA_TABCLOSE + (int)i);
        c.Plate(r, 13, cur ? (k.dark ? C(0xFFFFFF, .15f) : C(0xFFFFFF)) : over ? k.hover : k.fill, cur || over);
        WCHAR t[260]{};
        InternalGetWindowText(f.tabs[i], t, 260);
        c.Center(t, {r.left + 26, r.top, r.right - 26, r.bottom - 1}, 12, cur ? k.ink : k.dim, cur ? 600 : 400);
        add(r, FA_TAB + (int)i);
        if (over) {
            Rect x2{r.left + 4, r.top + 3, r.left + 24, r.bottom - 3};
            if (hot(FA_TABCLOSE + (int)i))
                c.Plate(x2, 10, k.hover, true);
            c.Icon(L"\uE711", x2, 8, k.ink);
            add(x2, FA_TABCLOSE + (int)i);
        }
    }
    Rect plus{W - 38, kBarH + 3, W - 10, H - 5};
    if (hot(FA_NEWTAB))
        c.Plate(plus, 13, k.hover, true);
    c.Icon(L"\uE710", plus, 12, k.ink);
    add(plus, FA_NEWTAB);
}

static void SetField(Finder& f, int which) {
    f.field = which;
    f.text = {};
    if (which) {
        if (which == 1) {
            f.text.Set(f.path);
            f.text.anchor = 0;
        } else if (!f.home.empty()) {
            f.text.Set(f.query);
            f.text.anchor = 0;
        }
        SetFocus(f.bar);
        SetTimer(f.bar, 2, 530, nullptr);
    } else {
        KillTimer(f.bar, 2);
        if (GetFocus() == f.bar)
            FocusView(f);
    }
    PaintFinder(f);
}

static void ClearSearch(Finder& f) {
    std::wstring h = f.home;
    f.home.clear();
    SetField(f, 0);
    if (!h.empty())
        Browse(f, h);
}

static void RunSearch(Finder& f) {
    std::wstring q = f.text.s, where = f.home.empty() ? f.path : f.home;
    if (q.empty()) {
        ClearSearch(f);
        return;
    }
    if (HRESULT hr = Search(f, q, where); SUCCEEDED(hr)) {
        f.home = where;
        f.query = q;
    } else {
        Wh_Log(L"Busca: %08X", (int)hr);
        MessageBeep(MB_ICONWARNING);
    }
}

static void GoToPath(Finder& f) {
    std::wstring t = f.text.s;
    while (!t.empty() && (t.back() == L' ' || t.back() == L'"'))
        t.pop_back();
    while (!t.empty() && (t.front() == L' ' || t.front() == L'"'))
        t.erase(0, 1);
    WCHAR full[MAX_PATH * 4]{};
    ExpandEnvironmentStringsW(t.c_str(), full, MAX_PATH * 4);
    SetField(f, 0);
    DWORD at = GetFileAttributesW(full);
    bool file = at != INVALID_FILE_ATTRIBUTES && !(at & FILE_ATTRIBUTE_DIRECTORY);
    if (t.empty() || (!file && Browse(f, full)))
        return;
    if ((INT_PTR)ShellExecuteW(f.top, nullptr, full, nullptr, nullptr, SW_SHOWNORMAL) <= 32)
        MessageBeep(MB_ICONWARNING);
}

////////////////////////////////////////////////////////////////////////////////
// Comandos

static const PROPERTYKEY kColName = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 10};
static const PROPERTYKEY kColDate = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 14};
static const PROPERTYKEY kColType = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 4};
static const PROPERTYKEY kColSize = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 12};

static bool SameKey(const PROPERTYKEY& a, const PROPERTYKEY& b) { return IsEqualGUID(a.fmtid, b.fmtid) && a.pid == b.pid; }

static UINT BarMenu(const Finder& f, HMENU m, int region) {
    Rect r{};
    for (auto& i : f.regs)
        if (i.second == region)
            r = i.first;
    float s = FinderScale(f);
    POINT p{(LONG)(r.left * s), (LONG)((r.bottom + 5) * s)};
    ClientToScreen(f.bar, &p);
    UINT id = (UINT)TrackPopupMenuEx(m, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN, p.x, p.y, f.top, nullptr);
    DestroyMenu(m);
    return id;
}

static void SortMenu(Finder& f) {
    auto v = View(f);
    auto fv = v ? v.try_as<IFolderView2>() : nullptr;
    if (!fv)
        return;
    const PROPERTYKEY* keys[] = {&kColName, &kColDate, &kColType, &kColSize};
    const PCWSTR names[] = {Tr(L"Nome", L"Name"), Tr(L"Data de Modificação", L"Date Modified"), Tr(L"Tipo", L"Type"), Tr(L"Tamanho", L"Size")};
    SORTCOLUMN sc{};
    PROPERTYKEY group{};
    BOOL up = TRUE;
    fv->GetSortColumns(&sc, 1);
    fv->GetGroupBy(&group, &up);
    HMENU m = CreatePopupMenu(), g = CreatePopupMenu();
    bool grouped = false;
    for (int i = 0; i < 4; i++) {
        AppendMenuW(m, SameKey(sc.propkey, *keys[i]) ? MF_CHECKED : 0, (UINT_PTR)(1 + i), names[i]);
        bool on = SameKey(group, *keys[i]);
        grouped |= on;
        AppendMenuW(g, on ? MF_CHECKED : 0, (UINT_PTR)(21 + i), names[i]);
    }
    InsertMenuW(g, 0, MF_BYPOSITION | (grouped ? 0 : MF_CHECKED), 20, Tr(L"Nenhum", L"None"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, sc.direction == SORT_ASCENDING ? MF_CHECKED : 0, 10, Tr(L"Crescente", L"Ascending"));
    AppendMenuW(m, sc.direction == SORT_DESCENDING ? MF_CHECKED : 0, 11, Tr(L"Decrescente", L"Descending"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_POPUP, (UINT_PTR)g, Tr(L"Agrupar por", L"Group By"));
    UINT id = BarMenu(f, m, FA_SORT);
    if (id >= 1 && id <= 4) {
        sc.propkey = *keys[id - 1];
        sc.direction = id == 1 || id == 3 ? SORT_ASCENDING : SORT_DESCENDING;
        fv->SetSortColumns(&sc, 1);
    } else if (id == 10 || id == 11) {
        sc.direction = id == 10 ? SORT_ASCENDING : SORT_DESCENDING;
        fv->SetSortColumns(&sc, 1);
    } else if (id >= 20 && id <= 24) {
        PROPERTYKEY none{};
        fv->SetGroupBy(id == 20 ? none : *keys[id - 21], TRUE);
    }
}

static void ShowOption(Finder& f, DWORD mask) {
    SHELLSTATEW s{};
    SHGetSetSettings(&s, mask, FALSE);
    if (mask == SSF_SHOWALLOBJECTS)
        s.fShowAllObjects = !s.fShowAllObjects;
    else
        s.fShowExtensions = !s.fShowExtensions;
    SHGetSetSettings(&s, mask, TRUE);
    if (auto v = View(f))
        v->Refresh();
}

static void MoreMenu(Finder& f) {
    SHELLSTATEW s{};
    SHGetSetSettings(&s, SSF_SHOWALLOBJECTS | SSF_SHOWEXTENSIONS, FALSE);
    UINT sel = f.selection ? 0 : MF_GRAYED;
    bool paste = IsClipboardFormatAvailable(CF_HDROP) || IsClipboardFormatAvailable(RegisterClipboardFormatW(L"Shell IDList Array"));
    HMENU m = CreatePopupMenu();
    auto add = [&](UINT id, PCWSTR t, UINT fl = 0) { AppendMenuW(m, id ? fl : MF_SEPARATOR, id, t); };
    add(1, Tr(L"Nova Pasta\tCtrl+Shift+N", L"New Folder\tCtrl+Shift+N"));
    add(2, Tr(L"Nova Aba\tCtrl+T", L"New Tab\tCtrl+T"));
    add(3, Tr(L"Nova Janela\tCtrl+N", L"New Window\tCtrl+N"));
    add(0, nullptr);
    add(4, Tr(L"Recortar\tCtrl+X", L"Cut\tCtrl+X"), sel);
    add(5, Tr(L"Copiar\tCtrl+C", L"Copy\tCtrl+C"), sel);
    add(6, Tr(L"Colar\tCtrl+V", L"Paste\tCtrl+V"), paste ? 0 : MF_GRAYED);
    add(7, Tr(L"Renomear\tF2", L"Rename\tF2"), sel);
    add(8, Tr(L"Excluir\tDel", L"Delete\tDel"), sel);
    add(9, Tr(L"Compartilhar…", L"Share…"), sel);
    add(0, nullptr);
    add(10, Tr(L"Selecionar Tudo\tCtrl+A", L"Select All\tCtrl+A"));
    add(11, Tr(L"Ir para a Pasta…\tCtrl+L", L"Go to Folder…\tCtrl+L"));
    add(12, Tr(L"Mostrar Visualização\tAlt+P", L"Show Preview\tAlt+P"));
    add(0, nullptr);
    add(13, Tr(L"Mostrar Itens Ocultos", L"Show Hidden Items"), s.fShowAllObjects ? MF_CHECKED : 0);
    add(14, Tr(L"Mostrar Extensões", L"Show Extensions"), s.fShowExtensions ? MF_CHECKED : 0);
    add(0, nullptr);
    add(15, Tr(L"Propriedades\tAlt+Enter", L"Properties\tAlt+Enter"));
    add(16, Tr(L"Opções do Explorador…", L"File Explorer Options…"));
    switch (BarMenu(f, m, FA_MORE)) {
        case 1:
            FinderClick(f, FA_NEWFOLDER);
            break;
        case 2:
            FinderClick(f, FA_NEWTAB);
            break;
        case 3:
            Chord(f, {VK_CONTROL, 'N'});
            break;
        case 4:
            InvokeVerb(f, "cut", SVGIO_SELECTION);
            break;
        case 5:
            InvokeVerb(f, "copy", SVGIO_SELECTION);
            break;
        case 6:
            InvokeVerb(f, "paste", SVGIO_BACKGROUND);
            break;
        case 7:
            Chord(f, {VK_F2});
            break;
        case 8:
            InvokeVerb(f, "delete", SVGIO_SELECTION);
            break;
        case 9:
            InvokeVerb(f, "Windows.ModernShare", SVGIO_SELECTION);
            break;
        case 10:
            Chord(f, {VK_CONTROL, 'A'});
            break;
        case 11:
            SetField(f, 1);
            break;
        case 12:
            Chord(f, {VK_MENU, 'P'});
            break;
        case 13:
            ShowOption(f, SSF_SHOWALLOBJECTS);
            break;
        case 14:
            ShowOption(f, SSF_SHOWEXTENSIONS);
            break;
        case 15:
            InvokeVerb(f, "properties", f.selection ? SVGIO_SELECTION : SVGIO_BACKGROUND);
            break;
        case 16:
            ShellExecuteW(f.top, nullptr, L"rundll32.exe", L"shell32.dll,Options_RunDLL 0", nullptr, SW_SHOWNORMAL);
            break;
    }
}

// Como no Finder, o título mostra as pastas acima da atual.
static void PathMenu(Finder& f) {
    auto v = View(f);
    auto fv = v ? v.try_as<IFolderView>() : nullptr;
    com_ptr<IShellItem> it;
    if (!fv || FAILED(fv->GetFolder(IID_PPV_ARGS(it.put()))))
        return;
    std::vector<std::wstring> paths;
    HMENU m = CreatePopupMenu();
    while (it && paths.size() < 20) {
        PWSTR n = nullptr, p = nullptr;
        if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &n)) && SUCCEEDED(it->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &p))) {
            paths.push_back(p);
            AppendMenuW(m, 0, paths.size(), n);
        }
        CoTaskMemFree(n);
        CoTaskMemFree(p);
        com_ptr<IShellItem> up;
        if (FAILED(it->GetParent(up.put())))
            break;
        it = up;
    }
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, 0, 100, Tr(L"Copiar Caminho", L"Copy Path"));
    AppendMenuW(m, 0, 101, Tr(L"Ir para a Pasta…\tCtrl+L", L"Go to Folder…\tCtrl+L"));
    UINT id = BarMenu(f, m, FA_TITLE);
    if (id > 1 && id <= paths.size())
        Browse(f, paths[id - 1]);
    else if (id == 101)
        SetField(f, 1);
    else if (id == 100) {
        TextField t;
        t.Set(f.path);
        t.anchor = 0;
        t.Copy();
    }
}

static void SetView(Finder& f, int id) {
    auto v = View(f);
    auto fv = v ? v.try_as<IFolderView2>() : nullptr;
    if (!fv)
        return;
    const struct {
        FOLDERVIEWMODE mode;
        int size;
    } to[] = {{FVM_ICON, 96}, {FVM_DETAILS, 16}, {FVM_LIST, 16}, {FVM_ICON, 256}};
    auto& t = to[id - FA_ICONS];
    fv->SetViewModeAndIconSize(t.mode, t.size);
    ReadFinder(f);
}

// Comandos do próprio Explorador (tabela de atalhos do explorerframe.dll).
enum { CMD_CLOSETAB = 0xA021, CMD_NEWFOLDER = 0xA027, CMD_NEXTTAB = 0xA033, CMD_NEWTAB = 0xA21B, CMD_TAB1 = 0xA221 };

static void SelectTab(Finder& f, int i) {
    HWND want = f.tabs[(size_t)i];
    auto front = [&] { return FindWindowExW(f.top, nullptr, L"ShellTabWindowClass", nullptr); };
    if (i < 8)
        SendMessageW(front(), WM_COMMAND, (WPARAM)(CMD_TAB1 + i), 0);
    // A ordem pode ser outra, ou haver mais de oito abas: avança até chegar nela.
    for (size_t n = 0; n < f.tabs.size() && front() != want; n++)
        SendMessageW(front(), WM_COMMAND, CMD_NEXTTAB, 0);
    LayoutFinder(f);
}

static void FinderClick(Finder& f, int id) {
    switch (id) {
        case FA_CLOSE:
        case FA_MIN:
        case FA_ZOOM:
            Press(f.top, id - FA_CLOSE);
            break;
        case FA_BACK:
        case FA_FORWARD:
            if (auto b = Browser(f))
                b->BrowseObject(nullptr, SBSP_SAMEBROWSER | (id == FA_BACK ? SBSP_NAVIGATEBACK : SBSP_NAVIGATEFORWARD));
            break;
        case FA_TITLE:
            PathMenu(f);
            break;
        case FA_ICONS:
        case FA_LIST:
        case FA_COLUMNS:
        case FA_GALLERY:
            SetView(f, id);
            break;
        case FA_SORT:
            SortMenu(f);
            break;
        case FA_NEWFOLDER:
            FocusView(f);
            SendMessageW(f.tab, WM_COMMAND, CMD_NEWFOLDER, 0);
            break;
        case FA_SHARE:
            InvokeVerb(f, "Windows.ModernShare", SVGIO_SELECTION);
            break;
        case FA_MORE:
            MoreMenu(f);
            break;
        case FA_SEARCH:
            if (f.field != 2)
                SetField(f, 2);
            break;
        case FA_CLEAR:
            ClearSearch(f);
            break;
        case FA_ENTER:
            if (f.field)
                f.field == 2 ? RunSearch(f) : GoToPath(f);
            break;
        case FA_NEWTAB:
            SendMessageW(f.tab, WM_COMMAND, CMD_NEWTAB, 0);
            break;
        default:
            if (id >= FA_TABCLOSE && id - FA_TABCLOSE < (int)f.tabs.size())
                SendMessageW(f.tabs[(size_t)(id - FA_TABCLOSE)], WM_COMMAND, CMD_CLOSETAB, 0);
            else if (id >= FA_TAB && id - FA_TAB < (int)f.tabs.size())
                SelectTab(f, id - FA_TAB);
    }
}

static int FinderHit(const Finder& f, LPARAM l) {
    float s = FinderScale(f), x = GET_X_LPARAM(l) / s, y = GET_Y_LPARAM(l) / s;
    for (size_t i = f.regs.size(); i-- > 0;)
        if (Inside(f.regs[i].first, x, y))
            return f.regs[i].second;
    return 0;
}

static PCWSTR TipText(const Finder& f) {
    switch (f.hot) {
        case FA_BACK: return Tr(L"Voltar", L"Back");
        case FA_FORWARD: return Tr(L"Avançar", L"Forward");
        case FA_TITLE: return Tr(L"Mostrar o caminho", L"Show the path");
        case FA_ICONS: return Tr(L"Ícones", L"Icons");
        case FA_LIST: return Tr(L"Lista", L"List");
        case FA_COLUMNS: return Tr(L"Colunas", L"Columns");
        case FA_GALLERY: return Tr(L"Galeria", L"Gallery");
        case FA_SORT: return Tr(L"Ordenar e agrupar", L"Sort and group");
        case FA_NEWFOLDER: return Tr(L"Nova pasta", L"New folder");
        case FA_SHARE: return Tr(L"Compartilhar", L"Share");
        case FA_MORE: return Tr(L"Mais ações", L"More actions");
        case FA_NEWTAB: return Tr(L"Nova aba", L"New tab");
    }
    return L"";
}

static void AddTip(Finder& f) {
    f.tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0, f.bar, nullptr, g_inst, nullptr);
    if (AppsDark() && !g_hc.on)
        SetWindowTheme(f.tip, L"DarkMode_Explorer", nullptr);
    TTTOOLINFOW t{sizeof t};
    t.uFlags = TTF_SUBCLASS;
    t.hwnd = f.bar;
    t.uId = 1;
    t.lpszText = LPSTR_TEXTCALLBACKW;
    SendMessageW(f.tip, TTM_ADDTOOLW, 0, (LPARAM)&t);
}

// A área da dica acompanha o botão sob o cursor.
static void MoveTip(Finder& f) {
    TTTOOLINFOW t{sizeof t};
    t.hwnd = f.bar;
    t.uId = 1;
    float s = FinderScale(f);
    if (*TipText(f))
        for (auto& r : f.regs)
            if (r.second == f.hot)
                t.rect = {(LONG)(r.first.left * s), (LONG)(r.first.top * s), (LONG)(r.first.right * s), (LONG)(r.first.bottom * s)};
    SendMessageW(f.tip, TTM_POP, 0, 0);
    SendMessageW(f.tip, TTM_NEWTOOLRECTW, 0, (LPARAM)&t);
}

static LRESULT CALLBACK FinderProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    InCall in;
    if (m == WM_NCCREATE)
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
    auto* p = (Finder*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!p)
        return DefWindowProcW(h, m, w, l);
    Finder& f = *p;
    switch (m) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT r;
            GetClientRect(h, &r);
            float s = FinderScale(f);
            Present(dc, r.right, r.bottom, s, [&](Canvas& c) { DrawFinder(f, c, r.right / s, r.bottom / s); });
            EndPaint(h, &ps);
            return 0;
        }
        case WM_TIMER:
            if (w == 1) {
                // Em segundo plano, a pasta muda pouco e ninguém está mexendo nela.
                SetTimer(h, 1, GetForegroundWindow() == f.top ? 350 : 1500, nullptr);
                if (!IsIconic(f.top)) {
                    LayoutFinder(f);
                    ReadFinder(f);
                }
            } else if (w == kRedrawTimer) {
                KillTimer(h, w);
                LayoutFinder(f);
                RedrawWindow(f.top, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            } else {
                f.text.blink = !f.text.blink;
                PaintFinder(f);
            }
            return 0;
        case WM_SETCURSOR: {
            POINT c;
            GetCursorPos(&c);
            ScreenToClient(h, &c);
            int hit = FinderHit(f, MAKELPARAM(c.x, c.y));
            bool edge = !hit && !IsZoomed(f.top) && c.y < MulDiv(5, Dpi(f.top), 96), beam = (hit == FA_SEARCH && f.field == 2) || (f.field == 1 && !hit && c.y < MulDiv(41, Dpi(f.top), 96) && c.x > f.side + MulDiv(90, Dpi(f.top), 96));
            SetCursor(LoadCursorW(nullptr, edge ? IDC_SIZENS : beam ? IDC_IBEAM : IDC_ARROW));
            return TRUE;
        }
        case WM_MOUSEMOVE: {
            int hit = FinderHit(f, l);
            if (hit != f.hot) {
                f.hot = hit;
                MoveTip(f);
                PaintFinder(f);
            }
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            return 0;
        }
        case WM_MOUSELEAVE:
            f.hot = 0;
            PaintFinder(f);
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            f.down = FinderHit(f, l);
            if (f.down) {
                SetCapture(h);
                PaintFinder(f);
                return 0;
            }
            if (f.field)
                SetField(f, 0);
            POINT c{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            bool edge = !IsZoomed(f.top) && c.y < MulDiv(5, Dpi(f.top), 96);
            ClientToScreen(h, &c);
            if (m == WM_LBUTTONDBLCLK)
                Press(f.top, 2);
            else
                SendMessageW(f.top, WM_NCLBUTTONDOWN, edge ? HTTOP : HTCAPTION, MAKELPARAM(c.x, c.y));
            return 0;
        }
        case WM_LBUTTONUP: {
            int was = f.down;
            f.down = 0;
            if (GetCapture() == h)
                ReleaseCapture();
            PaintFinder(f);
            if (was && FinderHit(f, l) == was) {
                if (was == FA_SEARCH)
                    FinderClick(f, was);  // já pode receber o que for digitado
                else
                    PostMessageW(h, WM_APP, (WPARAM)was, 0);
            }
            return 0;
        }
        case WM_MBUTTONUP:
            if (int id = FinderHit(f, l); id >= FA_TAB)
                PostMessageW(h, WM_APP, (WPARAM)(FA_TABCLOSE + id % 100), 0);
            return 0;
        case WM_RBUTTONUP: {
            POINT c{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ClientToScreen(h, &c);
            PostMessageW(f.top, 0x313 /*WM_POPUPSYSTEMMENU*/, 0, MAKELPARAM(c.x, c.y));
            return 0;
        }
        case WM_NOTIFY:
            if (auto* n = (NMTTDISPINFOW*)l; n->hdr.code == TTN_GETDISPINFOW)
                n->lpszText = (PWSTR)TipText(f);
            return 0;
        case WM_APP:
            FinderClick(f, (int)w);
            return 0;
        case WM_KILLFOCUS:
            if (f.field)
                SetField(f, 0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// O laço do Explorador trata os atalhos antes das janelas: o texto digitado na barra
// e os atalhos dela são capturados aqui.
static LRESULT CALLBACK FinderKeys(int code, WPARAM w, LPARAM l) {
    InCall in;
    auto* m = (MSG*)l;
    if (code != HC_ACTION || w != PM_REMOVE || m->message < WM_KEYFIRST || m->message > WM_KEYLAST)
        return CallNextHookEx(nullptr, code, w, l);
    HWND top = GetAncestor(m->hwnd, GA_ROOT);
    HWND bar = top ? FindWindowExW(top, nullptr, kFinderClass, nullptr) : nullptr;
    auto* f = bar ? (Finder*)GetWindowLongPtrW(bar, GWLP_USERDATA) : nullptr;
    if (!f)
        return CallNextHookEx(nullptr, code, w, l);
    bool ctrl = GetKeyState(VK_CONTROL) < 0, alt = GetKeyState(VK_MENU) < 0, shift = GetKeyState(VK_SHIFT) < 0;
    WPARAM k = m->wParam;
    if (m->message == WM_KEYDOWN || m->message == WM_SYSKEYDOWN) {
        int want = (ctrl && !shift && !alt && k == 'L') || (alt && !ctrl && k == 'D') || (!ctrl && !alt && k == VK_F4) ? 1 : (ctrl && !shift && !alt && (k == 'F' || k == 'E')) || (!ctrl && !alt && k == VK_F3) ? 2 : 0;
        if (want) {
            SetField(*f, want);
            m->message = WM_NULL;
            return 0;
        }
    }
    if (m->hwnd != bar || !f->field)
        return CallNextHookEx(nullptr, code, w, l);
    if (m->message == WM_KEYDOWN && k == VK_ESCAPE) {
        f->field == 2 ? ClearSearch(*f) : SetField(*f, 0);
    } else if (m->message == WM_KEYDOWN && k == VK_RETURN) {
        PostMessageW(bar, WM_APP, FA_ENTER, 0);
    } else if (m->message == WM_KEYDOWN || m->message == WM_CHAR) {
        if (m->message == WM_KEYDOWN && !(ctrl && !alt))
            TranslateMessage(m);
        f->text.Key(m->message, k);
        PaintFinder(*f);
    }
    if (m->message != WM_SYSKEYDOWN && m->message != WM_SYSKEYUP && m->message != WM_SYSCHAR)
        m->message = WM_NULL;
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Barra lateral

struct SideIcon {
    PCWSTR names, glyph;
};
static const SideIcon kSideIcons[] = {
    {L"|início|página inicial|home|", L"\uE80F"},
    {L"|galeria|gallery|", L"\uE8B9"},
    {L"|área de trabalho|desktop|", L"\uE7F4"},
    {L"|downloads|", L"\uE896"},
    {L"|documentos|documents|", L"\uE8A5"},
    {L"|imagens|pictures|", L"\uEB9F"},
    {L"|músicas|música|music|", L"\uE8D6"},
    {L"|vídeos|videos|", L"\uE8B2"},
    {L"|lixeira|recycle bin|", L"\uE74D"},
    {L"|este computador|this pc|", L"\uE977"},
    {L"|rede|network|", L"\uE774"},
    {L"|linux|", L"\uE756"},
    {L"|acesso rápido|quick access|favoritos|", L"\uE734"},
    {L"|bibliotecas|libraries|", L"\uE8F1"},
};

static PCWSTR SideGlyph(const std::wstring& name, bool plainFolder) {
    std::wstring n = L"|" + Lower(name) + L"|";
    for (auto& i : kSideIcons)
        if (wcsstr(i.names, n.c_str()))
            return i.glyph;
    if (name.size() > 4 && name[name.size() - 4] == L'(' && name[name.size() - 2] == L':')
        return L"\uEDA2";  // unidade de disco
    if (n.find(L"onedrive") != n.npos || n.find(L"google drive") != n.npos || n.find(L"dropbox") != n.npos || n.find(L"proton drive") != n.npos || n.find(L"icloud") != n.npos)
        return L"\uE753";
    return plainFolder ? L"\uE8B7" : nullptr;
}

static void PaintTree(HWND h, HDC out, HTREEITEM hover) {
    RECT cr;
    GetClientRect(h, &cr);
    HWND top = GetAncestor(h, GA_ROOT);
    float s = Dpi(top) / 96.f, W = cr.right / s;
    auto k = Look();
    static const int folderIcon = [] {
        SHFILEINFOW fi{};
        SHGetFileInfoW(L"x", FILE_ATTRIBUTE_DIRECTORY, &fi, sizeof fi, SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES);
        return fi.iIcon;
    }();
    struct Row {
        RECT rc, text;
        std::wstring name;
        UINT state;
        int image, kids;
        bool first;  // primeira de uma seção: a metade de cima fica livre
        HTREEITEM item;
    };
    std::vector<Row> rows;
    int unit = TreeView_GetItemHeight(h);
    for (HTREEITEM i = TreeView_GetFirstVisible(h); i; i = TreeView_GetNextVisible(h, i)) {
        Row r{};
        r.item = i;
        if (!TreeView_GetItemRect(h, i, &r.rc, FALSE) || r.rc.top > cr.bottom)
            break;
        TreeView_GetItemRect(h, i, &r.text, TRUE);
        WCHAR t[260]{};
        TVITEMW v{};
        v.mask = TVIF_TEXT | TVIF_STATE | TVIF_IMAGE | TVIF_CHILDREN | TVIF_HANDLE;
        v.hItem = i;
        v.stateMask = 0xFFFF;
        v.pszText = t;
        v.cchTextMax = 260;
        SendMessageW(h, TVM_GETITEMW, 0, (LPARAM)&v);
        r.name = t;
        r.state = v.state;
        r.image = v.iImage;
        r.kids = v.cChildren;
        r.first = r.rc.bottom - r.rc.top > unit * 3 / 2;
        rows.push_back(r);
    }
    int section = 0;
    for (HTREEITEM i = TreeView_GetRoot(h); i && !rows.empty() && i != rows[0].item; i = TreeView_GetNextVisible(h, i)) {
        TVITEMEXW v{};
        v.mask = TVIF_INTEGRAL | TVIF_HANDLE;
        v.hItem = i;
        SendMessageW(h, TVM_GETITEMW, 0, (LPARAM)&v);
        section += v.iIntegral > 1;
    }
    HIMAGELIST images = TreeView_GetImageList(h, TVSIL_NORMAL);
    Present(out, cr.right, cr.bottom, s, [&](Canvas& c) {
        c.dc->Clear(C(k.side));
        for (auto& r : rows) {
            float y0 = r.rc.top / s, y1 = r.rc.bottom / s, tx = r.text.left / s + 4;
            if (r.first) {
                y0 = y1 - unit / s;
                c.Text(section++ ? Tr(L"Locais", L"Locations") : Tr(L"Favoritos", L"Favorites"), {18, y0 - 22, W, y0 - 1}, 11.5f, k.dim, 600);
            }
            bool sel = r.state & TVIS_SELECTED, drop = r.state & TVIS_DROPHILITED;
            Rect pill{8, y0 + 1, W - 8, y1 - 1};
            const bool marked = g_hc.on && (sel || drop);  // o destaque cheio, com o texto que vai sobre ele
            if (marked)
                c.Fill(pill, 7, C(AccentColor()));
            else if (sel || drop)
                c.Fill(pill, 7, drop ? C(AccentColor(), .35f) : k.dark ? C(0xFFFFFF, .13f) : C(0x16181D, .10f));
            else if (r.item == hover)
                c.Plate(pill, 7, k.hover, true);
            PCWSTR g = SideGlyph(r.name, r.image == folderIcon);
            Rect ir{tx - 27, y0, tx - 5, y1};
            if (g) {
                c.Icon(g, ir, 15.5f, marked ? OnAccent() : C(AccentColor()));
            } else if (images) {
                int iw = 16, ih = 16;
                ImageList_GetIconSize(images, &iw, &ih);
                Layer t(iw, ih);
                ImageList_Draw(images, r.image, t.dc, 0, 0, ILD_TRANSPARENT);
                GdiFlush();
                com_ptr<ID2D1Bitmap> b;
                if (t.px)
                    c.dc->CreateBitmap({(UINT32)iw, (UINT32)ih}, t.px, (UINT32)iw * 4, D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)), b.put());
                float cx = (ir.left + ir.right) / 2, cy = (y0 + y1) / 2;
                if (b)
                    c.dc->DrawBitmap(b.get(), Rect{cx - 8, cy - 8, cx + 8, cy + 8});
            }
            c.Text(r.name, {tx, y0, W - 12, y1 - 1}, 13, marked ? OnAccent() : k.ink, sel ? 600 : 400);
            if (r.kids && (hover || r.state & TVIS_EXPANDED))
                c.Icon(r.state & TVIS_EXPANDED ? L"\uE70D" : L"\uE76C", {tx - 43, y0, tx - 27, y1}, 8, marked ? OnAccent() : k.dim);
        }
        SCROLLINFO si{sizeof si, SIF_ALL};
        if (hover && GetScrollInfo(h, SB_VERT, &si) && si.nMax >= (int)si.nPage && si.nPage) {
            float H = cr.bottom / s - 8, len = std::max(28.f, H * si.nPage / (si.nMax + 1)), at = (H - len) * si.nPos / std::max(1, si.nMax + 1 - (int)si.nPage);
            c.Fill({W - 7, 4 + at, W - 3, 4 + at + len}, 2, k.faint);
        }
    });
}

constexpr WCHAR kTreeProp[] = L"MacUI.Tree";

static LRESULT CALLBACK TreeProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR ref) {
    InCall in;
    auto& hover = *(HTREEITEM*)ref;
    switch (m) {
        case WM_ERASEBKGND:
            return 1;
        case WM_NCCALCSIZE:
            return 0;  // sem a barra de rolagem nativa: a posição aparece sobre a lista
        case WM_NCPAINT:
            return 0;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            PaintTree(h, dc, hover);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_PRINTCLIENT:
            PaintTree(h, (HDC)w, hover);
            return 0;
        case WM_MOUSEMOVE: {
            TVHITTESTINFO t{};
            t.pt = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            HTREEITEM i = TreeView_HitTest(h, &t);
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (i != hover) {
                hover = i;
                InvalidateRect(h, nullptr, FALSE);
            }
            TRACKMOUSEEVENT e{sizeof e, TME_LEAVE, h, 0};
            TrackMouseEvent(&e);
            return r;
        }
        case WM_MOUSELEAVE:
            hover = nullptr;
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_VSCROLL:
        case WM_MOUSEWHEEL:
        case WM_KEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case TVM_EXPAND:
        case TVM_SELECTITEM:
        case WM_SIZE: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            InvalidateRect(h, nullptr, FALSE);
            return r;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(h, TreeProc, id);
            RemovePropW(h, kTreeProp);
            delete &hover;
            break;
    }
    return DefSubclassProc(h, m, w, l);
}

////////////////////////////////////////////////////////////////////////////////
// Posição das partes

static void ContentRect(const Finder& f, RECT* r) {
    GetClientRect(f.top, r);
    float s = FinderScale(f);
    if (IsZoomed(f.top)) {  // a borda superior fica fora da tela
        MONITORINFO mi{sizeof mi};
        POINT p{0, 0};
        ClientToScreen(f.top, &p);
        GetMonitorInfoW(MonitorFromWindow(f.top, MONITOR_DEFAULTTONEAREST), &mi);
        r->top = std::max(0L, mi.rcWork.top - p.y);
    }
    r->top += (int)(FinderHeight(f) * s + .5f);
    // A barra de status do Explorador fica abaixo da borda da janela: a contagem de
    // itens já aparece sob o título.
    if (RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"ShowStatusBar", 1))
        r->bottom += (int)(kStatusH * s + .5f);
}

// Uma aba arrastada para outra janela muda de dono: ele é procurado a cada vez.
static Finder* FinderOf(HWND tab) {
    HWND top = GetAncestor(tab, GA_PARENT);
    std::lock_guard l(g_lock);
    for (auto* f : g_frames)
        if (f->hwnd == top)
            return f->finder && !f->finder->gone ? f->finder : nullptr;
    return nullptr;
}

static LRESULT CALLBACK TabProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) {
    InCall in;
    if (m == WM_WINDOWPOSCHANGING) {
        LRESULT r = DefSubclassProc(h, m, w, l);
        auto* p = (WINDOWPOS*)l;
        if (Finder* f = !(p->flags & SWP_NOSIZE) || !(p->flags & SWP_NOMOVE) ? FinderOf(h) : nullptr) {
            RECT c;
            ContentRect(*f, &c);
            if (c.bottom > c.top) {
                p->x = c.left;
                p->y = c.top;
                p->cx = c.right - c.left;
                p->cy = c.bottom - c.top;
                p->flags &= ~(UINT)(SWP_NOSIZE | SWP_NOMOVE);
            }
        }
        return r;
    }
    if (m == WM_NCDESTROY)
        RemoveWindowSubclass(h, TabProc, id);
    return DefSubclassProc(h, m, w, l);
}

// Mantém ocultas as partes da barra original.
static LRESULT CALLBACK HiddenProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) {
    InCall in;
    if (m == WM_WINDOWPOSCHANGING) {
        auto* p = (WINDOWPOS*)l;
        p->flags &= ~(UINT)SWP_SHOWWINDOW;
    } else if (m == WM_NCDESTROY) {
        RemoveWindowSubclass(h, HiddenProc, id);
    }
    return DefSubclassProc(h, m, w, l);
}

// A lista lateral cobre também a margem à esquerda dela.
static LRESULT CALLBACK SinkProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) {
    InCall in;
    if (m == WM_WINDOWPOSCHANGING) {
        auto* p = (WINDOWPOS*)l;
        if (!(p->flags & (SWP_NOSIZE | SWP_NOMOVE)) && p->x > 0 && p->x < 12) {
            p->cx += p->x;
            p->x = 0;
        }
    } else if (m == WM_NCDESTROY) {
        RemoveWindowSubclass(h, SinkProc, id);
    }
    return DefSubclassProc(h, m, w, l);
}

static void Subclass(HWND h, SUBCLASSPROC p, DWORD_PTR ref) {
    if (h)
        SetWindowSubclass(h, p, 7, ref);
}

static void Nudge(HWND h) {
    RECT r;
    GetWindowRect(h, &r);
    MapWindowPoints(nullptr, GetParent(h), (POINT*)&r, 2);
    SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void LayoutFinder(Finder& f) {
    if (f.gone || IsIconic(f.top))
        return;
    std::vector<HWND> found;
    HWND current = nullptr;
    for (HWND h = nullptr; (h = FindWindowExW(f.top, h, L"ShellTabWindowClass", nullptr));) {
        found.push_back(h);
        if (!current && IsWindowVisible(h))
            current = h;  // a aba ativa é a primeira na ordem das janelas
    }
    if (found.empty())
        return;
    size_t before = f.tabs.size();
    auto left = [&](HWND h) { return std::find(found.begin(), found.end(), h) == found.end(); };
    std::erase_if(f.tabs, left);
    std::erase_if(f.panes, [&](auto& i) { return left(i.first); });
    for (size_t i = found.size(); i-- > 0;)
        if (std::find(f.tabs.begin(), f.tabs.end(), found[i]) == f.tabs.end())
            f.tabs.push_back(found[i]);
    bool changed = before != f.tabs.size() || (current && current != f.tab);
    if (current)
        f.tab = current;
    if (!f.bar) {
        f.bar = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kFinderClass, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 1, 1, f.top, nullptr, g_inst, &f);
        if (!f.bar)
            return;
        f.hook = SetWindowsHookExW(WH_GETMESSAGE, FinderKeys, nullptr, GetCurrentThreadId());
        SetTimer(f.bar, 1, 350, nullptr);
        MARGINS none{};
        DwmExtendFrameIntoClientArea(f.top, &none);
        AddTip(f);
        changed = true;
    }
    for (PCWSTR c : {L"Microsoft.UI.Content.DesktopChildSiteBridge", L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS"})
        if (HWND h = FindWindowExW(f.top, nullptr, c, nullptr)) {
            Subclass(h, HiddenProc, 0);
            if (GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE)
                ShowWindow(h, SW_HIDE);
        }
    RECT c;
    ContentRect(f, &c);
    int bh = (int)(FinderHeight(f) * FinderScale(f) + .5f);
    RECT now;
    GetWindowRect(f.bar, &now);
    MapWindowPoints(nullptr, f.top, (POINT*)&now, 2);
    RECT want{c.left, c.top - bh, c.right, c.top};
    if (!EqualRect(&now, &want) || !IsWindowVisible(f.bar) || GetWindow(f.top, GW_CHILD) != f.bar) {
        SetWindowPos(f.bar, HWND_TOP, want.left, want.top, want.right - want.left, bh, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        PaintFinder(f);
    }
    for (HWND t : f.tabs) {
        Subclass(t, TabProc, 0);
        RECT r;
        GetWindowRect(t, &r);
        MapWindowPoints(nullptr, f.top, (POINT*)&r, 2);
        if (!EqualRect(&r, &c))
            Nudge(t);
        HWND ns = NavPane(f, t), tree = ns ? FindWindowExW(ns, nullptr, L"SysTreeView32", nullptr) : nullptr;
        if (tree && !GetPropW(tree, kTreeProp)) {
            auto* hot = new HTREEITEM{};
            SetPropW(tree, kTreeProp, hot);
            SetWindowSubclass(tree, TreeProc, 7, (DWORD_PTR)hot);
            Subclass(GetParent(ns), SinkProc, 0);
            Nudge(GetParent(ns));
            SetWindowPos(tree, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            InvalidateRect(tree, nullptr, FALSE);
        }
    }
    if (changed) {
        ReadFinder(f);
        PaintFinder(f);
    }
}

static void RemoveFinder(Finder& f) {
    f.gone = true;
    if (!f.bar)
        return;
    UnhookWindowsHookEx(f.hook);
    for (HWND t : f.tabs) {
        if (!IsWindow(t))
            continue;
        RemoveWindowSubclass(t, TabProc, 7);
        HWND ns = NavPane(f, t), tree = ns ? FindWindowExW(ns, nullptr, L"SysTreeView32", nullptr) : nullptr;
        if (HANDLE hot = tree ? RemovePropW(tree, kTreeProp) : nullptr) {
            RemoveWindowSubclass(tree, TreeProc, 7);
            delete (HTREEITEM*)hot;
            SetWindowPos(tree, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            InvalidateRect(tree, nullptr, TRUE);
        }
        if (ns)
            RemoveWindowSubclass(GetParent(ns), SinkProc, 7);
    }
    HWND bar = f.bar;
    f.bar = nullptr;
    SetWindowLongPtrW(bar, GWLP_USERDATA, 0);
    DestroyWindow(bar);
    for (PCWSTR c : {L"Microsoft.UI.Content.DesktopChildSiteBridge", L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS"})
        if (HWND h = FindWindowExW(f.top, nullptr, c, nullptr)) {
            RemoveWindowSubclass(h, HiddenProc, 7);
            ShowWindow(h, SW_SHOWNA);
        }
    // Um redimensionamento faz o Explorador recolocar cada parte no lugar original.
    RECT r;
    GetWindowRect(f.top, &r);
    if (IsZoomed(f.top)) {
        RECT c;
        GetClientRect(f.top, &c);
        SendMessageW(f.top, WM_SIZE, SIZE_MAXIMIZED, MAKELPARAM(c.right, c.bottom));
    } else {
        SetWindowPos(f.top, nullptr, 0, 0, r.right - r.left, r.bottom - r.top - 1, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        SetWindowPos(f.top, nullptr, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Mensagens da janela principal do Explorador. O original já foi chamado.
static void FinderMessage(Finder& f, UINT m, WPARAM w) {
    switch (m) {
        case WM_SHOWWINDOW:
        case WM_WINDOWPOSCHANGED:
            LayoutFinder(f);
            break;
        case WM_NCACTIVATE:
            f.active = w;
            if (f.bar && w)
                SetTimer(f.bar, 1, 30, nullptr);
            PaintFinder(f);
            break;
        case WM_SETTEXT:
            if (f.bar)
                ReadFinder(f);
            break;
        case WM_DPICHANGED:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
        case WM_SETTINGCHANGE:
            // Uma troca de tema gera vários avisos seguidos: redesenha uma vez só.
            LoadAccent();
            LoadContrast();
            if (f.bar)
                SetTimer(f.bar, kRedrawTimer, 30, nullptr);
            else
                LayoutFinder(f);
            break;
    }
}
