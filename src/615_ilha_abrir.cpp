////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o clique leva a quem está tocando
//
// A fonte da mídia é a identidade que o app deu ao Windows. A janela dele é procurada entre as
// abertas, sem abrir outra; no navegador, a aba é procurada pela interface de acessibilidade, a
// mesma dos leitores de tela. A passagem é uma placa que sai da ilha, cresce até a janela e some,
// animada pelo compositor.

constexpr int kFlightMs = 420;

// Uma janela que pode ser a de quem está tocando.
struct PlayerWindow {
    HWND hwnd{};
    std::wstring own, app, exe, title;  // identidade da janela ou do processo, a do app, programa e título
};

static PlayerWindow ReadPlayerWindow(HWND h) {
    PlayerWindow w;
    w.hwnd = h;
    w.title = TitleOf(h);
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    const std::wstring path = ProcessPath(pid, &w.own);
    w.exe = path.substr(path.rfind(L'\\') + 1);
    com_ptr<IPropertyStore> ps;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(ps.put())))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(kPropAumid, &v)) && v.vt == VT_LPWSTR)
            w.own = v.pwszVal;  // a identidade da janela vale mais que a do processo
        PropVariantClear(&v);
    }
    if (AppPtr a = ResolveWindow(h))
        w.app = a->aumid;
    return w;
}

static PlayerWindow (*g_playerWindow)(HWND) = ReadPlayerWindow;

static bool IsBrowser(const std::wstring& exe) {
    const std::wstring e = Lower(exe);
    for (PCWSTR b : {L"chrome.exe", L"msedge.exe", L"firefox.exe", L"brave.exe", L"opera.exe", L"vivaldi.exe", L"helium.exe", L"chromium.exe",
                     L"zen.exe", L"librewolf.exe", L"waterfox.exe", L"thorium.exe", L"arc.exe", L"browser.exe"})
        if (e == b)
            return true;
    return false;
}

static bool Mentions(const std::wstring& text, const std::wstring& what) {
    return what.size() >= 2 && Fold(text).find(Fold(what)) != std::wstring::npos;
}

// A janela de quem toca `source`, ou -1. Pesa a identidade, depois o programa e o título; no
// empate, vale a que está mais à frente.
static int PickPlayer(const std::vector<PlayerWindow>& windows, const std::wstring& source, const std::wstring& title) {
    const std::wstring s = Lower(source);
    int best = -1, most = 0;
    for (int i = 0; i < (int)windows.size() && !s.empty(); i++) {
        const PlayerWindow& w = windows[i];
        const std::wstring exe = Lower(w.exe);
        int score = Lower(w.own) == s || Lower(w.app) == s ? 4 : exe == s || exe == s + L".exe" ? 2 : 0;
        if (Mentions(w.title, title))
            score += score ? 3 : IsBrowser(w.exe) ? 1 : 0;  // um navegador com outra identidade
        if (score > most)
            best = i, most = score;
    }
    return best;
}

// A aba que está tocando, ou -1. O navegador marca no nome da aba a que tem som.
static int PickTab(const std::vector<std::wstring>& tabs, const std::wstring& title, const std::wstring& artist) {
    int best = -1, most = 0;
    for (int i = 0; i < (int)tabs.size(); i++) {
        const std::wstring name = Fold(tabs[i]);
        int score = Mentions(tabs[i], title) ? 4 : 0;
        for (PCWSTR mark : {L"audio playing", L"playing audio", L"reproducao de audio", L"reproduzindo audio", L"audio em reproducao",
                            L"reproduccion de audio", L"reproduciendo audio"})
            if (name.find(mark) != std::wstring::npos) {
                score += 2;
                break;
            }
        score += Mentions(tabs[i], artist);
        if (score > most)
            best = i, most = score;
    }
    return best;
}

// Procura a aba nas janelas de um navegador e a escolhe. Devolve a janela dela. Só a moldura do
// navegador é percorrida: o conteúdo das páginas não é lido.
static HWND PlayerTab(const std::vector<HWND>& windows, const std::wstring& title, const std::wstring& artist) {
    com_ptr<IUIAutomation> ui;
    com_ptr<IUIAutomationCacheRequest> cache;
    com_ptr<IUIAutomationTreeWalker> walker;
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(ui.put()))) ||
        FAILED(ui->CreateCacheRequest(cache.put())) || FAILED(ui->get_ControlViewWalker(walker.put())))
        return nullptr;
    cache->AddProperty(UIA_NamePropertyId);
    cache->AddProperty(UIA_ControlTypePropertyId);
    std::vector<com_ptr<IUIAutomationElement>> tabs;
    std::vector<std::wstring> names;
    std::vector<HWND> owners;
    for (HWND h : windows) {
        std::deque<std::pair<com_ptr<IUIAutomationElement>, int>> queue;
        com_ptr<IUIAutomationElement> root;
        if (SUCCEEDED(ui->ElementFromHandleBuildCache(h, cache.get(), root.put())) && root)
            queue.push_back({root, 0});
        for (int seen = 0; !queue.empty() && seen < 1500 && !g_stopping;) {
            auto [parent, depth] = std::move(queue.front());
            queue.pop_front();
            com_ptr<IUIAutomationElement> child;
            walker->GetFirstChildElementBuildCache(parent.get(), cache.get(), child.put());
            while (child && seen < 1500) {
                seen++;
                CONTROLTYPEID type = 0;
                child->get_CachedControlType(&type);
                if (type == UIA_TabItemControlTypeId) {
                    BSTR name = nullptr;
                    child->get_CachedName(&name);
                    names.push_back(name ? name : L"");
                    SysFreeString(name);
                    tabs.push_back(child);
                    owners.push_back(h);
                } else if (type != UIA_DocumentControlTypeId && depth < 14) {
                    queue.push_back({child, depth + 1});
                }
                com_ptr<IUIAutomationElement> next;
                walker->GetNextSiblingElementBuildCache(child.get(), cache.get(), next.put());
                child = std::move(next);
            }
        }
    }
    const int i = PickTab(names, title, artist);
    if (i < 0)
        return nullptr;
    com_ptr<IUIAutomationSelectionItemPattern> select;
    com_ptr<IUIAutomationLegacyIAccessiblePattern> old;
    if (SUCCEEDED(tabs[i]->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_PPV_ARGS(select.put()))) && select)
        select->Select();
    else if (SUCCEEDED(tabs[i]->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId, IID_PPV_ARGS(old.put()))) && old)
        old->DoDefaultAction();
    return owners[i];
}

static HWND (*g_playerTab)(const std::vector<HWND>&, const std::wstring&, const std::wstring&) = PlayerTab;

////////////////////////////////////////////////////////////////////////////////
// A passagem

struct Flight {
    HWND hwnd{};
    wucd::DesktopWindowTarget target{nullptr};
    Surface icon;
} g_flight;

static void FlightEnd() {
    if (g_ctl)
        KillTimer(g_ctl, TIMER_FLIGHT);
    if (g_flight.target)
        g_flight.target.Close();
    HWND h = g_flight.hwnd;
    g_flight = Flight();
    if (h)
        DestroyWindow(h);
}

// Onde a janela vai aparecer. Minimizada, é onde o Windows vai restaurá-la.
static RECT PlayerRect(HWND h) {
    RECT r{};
    if (!IsIconic(h)) {
        if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)))
            GetWindowRect(h, &r);
        return r;
    }
    WINDOWPLACEMENT p{sizeof p};
    MONITORINFO m{sizeof m};
    if (!GetWindowPlacement(h, &p) || !GetMonitorInfoW(MonitorFromRect(&p.rcNormalPosition, MONITOR_DEFAULTTONEAREST), &m))
        return r;
    if (p.flags & WPF_RESTORETOMAXIMIZED)
        return m.rcWork;
    r = p.rcNormalPosition;  // em coordenadas da área de trabalho, sem as barras reservadas
    OffsetRect(&r, m.rcWork.left - m.rcMonitor.left, m.rcWork.top - m.rcMonitor.top);
    return r;
}

static void FlightStart(HWND to) {
    FlightEnd();
    const RECT from = I.hit, end = PlayerRect(to);
    if (IsRectEmpty(&from) || IsRectEmpty(&end))
        return;
    RECT all;
    UnionRect(&all, &from, &end);
    g_flight.hwnd = MakeWindow(L"MacUI.Flight", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, all);
    auto& c = G->comp;
    winrt::check_hresult(c.as<ICompDesktopInterop>()->CreateDesktopWindowTarget(g_flight.hwnd, TRUE, winrt::put_abi(g_flight.target)));
    using winrt::Windows::Foundation::Numerics::float2;
    using winrt::Windows::Foundation::Numerics::float3;
    const float2 size{(float)(all.right - all.left), (float)(all.bottom - all.top)};
    const float2 a{(float)(from.left - all.left), (float)(from.top - all.top)}, as{(float)(from.right - from.left), (float)(from.bottom - from.top)};
    const float2 b{(float)(end.left - all.left), (float)(end.top - all.top)}, bs{(float)(end.right - end.left), (float)(end.bottom - end.top)};
    auto ease = c.CreateCubicBezierEasingFunction({.22f, .8f}, {.2f, 1});
    const auto time = std::chrono::milliseconds(kFlightMs);
    auto move = [&](float2 first, float2 last) {
        auto k = c.CreateVector2KeyFrameAnimation();
        k.InsertKeyFrame(0, first);
        k.InsertKeyFrame(1, last, ease);
        k.Duration(time);
        return k;
    };
    auto root = c.CreateContainerVisual();
    auto plate = c.CreateSpriteVisual();
    plate.Size(size);
    // Sai preta como a ilha e chega na cor de uma janela.
    const D2D1_COLOR_F dark = Ground(C(0x000000)), light = Ground(C(T.dark ? 0x2B2D32 : 0xF6F7FA));
    auto color = [](D2D1_COLOR_F v) { return winrt::Windows::UI::Color{255, (BYTE)(v.r * 255), (BYTE)(v.g * 255), (BYTE)(v.b * 255)}; };
    auto brush = c.CreateColorBrush(color(dark));
    plate.Brush(brush);
    auto geo = c.CreateRoundedRectangleGeometry();
    plate.Clip(c.CreateGeometricClip(geo));
    root.Children().InsertAtTop(plate);

    const int px = (int)(72 * g_scale);
    auto icon = c.CreateSpriteVisual();
    if (AppPtr app = ResolveWindow(to)) {
        g_flight.icon.Draw(px, px, px / 100.f, [&](Canvas& cv) {
            if (!DrawKnownApp(cv, app->key))
                DrawAppTile(cv, app->icon.get());
        });
        icon.Brush(c.CreateSurfaceBrush(g_flight.icon.s));
        icon.Size({(float)px, (float)px});
        root.Children().InsertAtTop(icon);
    }
    g_flight.target.Root(root);

    geo.StartAnimation(L"Offset", move(a, b));
    geo.StartAnimation(L"Size", move(as, bs));
    const float round = std::min(as.y, bs.y) / 2, corner = 10 * g_scale;
    geo.StartAnimation(L"CornerRadius", move({round, round}, {corner, corner}));
    auto middle = c.CreateVector3KeyFrameAnimation();
    middle.InsertKeyFrame(0, float3{a.x + (as.x - px) / 2, a.y + (as.y - px) / 2, 0});
    middle.InsertKeyFrame(1, float3{b.x + (bs.x - px) / 2, b.y + (bs.y - px) / 2, 0}, ease);
    middle.Duration(time);
    icon.StartAnimation(L"Offset", middle);
    auto tone = c.CreateColorKeyFrameAnimation();
    tone.InsertKeyFrame(0, color(dark));
    tone.InsertKeyFrame(.5f, color(light));
    tone.Duration(time);
    brush.StartAnimation(L"Color", tone);
    auto fade = c.CreateScalarKeyFrameAnimation();
    fade.InsertKeyFrame(0, 1);
    fade.InsertKeyFrame(.55f, 1);
    fade.InsertKeyFrame(1, 0);
    fade.Duration(time);
    root.StartAnimation(L"Opacity", fade);
    ShowWindow(g_flight.hwnd, SW_SHOWNOACTIVATE);
    SetTimer(g_ctl, TIMER_FLIGHT, kFlightMs + 40, nullptr);
}

static void PlayerShow(HWND h) {
    if (!IsWindow(h))
        return;
    if (!ReduceMotion() && !g_fullscreen)
        FlightStart(h);
    ActivateWindow(h);
}

// O clique na ilha: leva à janela, ou à aba, de quem está tocando.
static void IslandOpenPlayer() {
    const std::wstring source = g_track.source, title = g_track.title, artist = g_track.artist;
    KillTimer(g_ctl, TIMER_ISLAND_HOVER);
    if (g_island.expanded) {
        g_island.Expand(false, GetTickCount64());
        IslandUpdate(false);
    }
    std::vector<PlayerWindow> windows;
    for (HWND h : ZOrderedAppWindows())
        windows.push_back(g_playerWindow(h));
    const int best = PickPlayer(windows, source, title);
    if (best < 0) {
        // Sem janela, o app está recolhido perto do relógio: pedir para abri-lo mostra a que ele
        // já tem. Um navegador não, porque abriria uma janela nova.
        AppPtr app = FindAumid(source);
        for (auto i = Db.byAumid.begin(); !app && i != Db.byAumid.end(); ++i)
            if (!_wcsicmp(PathFindFileNameW(i->second->target.c_str()), source.c_str()))
                app = i->second;
        if (app && !IsBrowser(PathFindFileNameW(app->target.c_str())))
            LaunchApp(app);
        return;
    }
    const HWND found = windows[best].hwnd;
    // O título da janela é o da aba à mostra: se não é ele, a música está em outra.
    if (!IsBrowser(windows[best].exe) || Mentions(windows[best].title, title))
        return PlayerShow(found);
    std::vector<HWND> browsers;
    for (auto& w : windows)
        if (Lower(w.exe) == Lower(windows[best].exe))
            browsers.push_back(w.hwnd);
    std::thread([browsers, title, artist, found] {
        HWND tab = nullptr;
        if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
            try {
                tab = g_playerTab(browsers, title, artist);
            } catch (...) {
                Wh_Log(L"A procura da aba falhou");
            }
            CoUninitialize();
        }
        NewsLater([show = tab ? tab : found] { PlayerShow(show); });
    }).detach();
}
