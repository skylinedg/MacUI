////////////////////////////////////////////////////////////////////////////////
// Menus suspensos

struct MenuItem {
    std::wstring text, accel;
    std::function<void()> act;
    bool enabled = true, checked = false;
    bool Sep() const { return text.empty(); }
};
using Menu = std::vector<MenuItem>;

struct Popup {
    GlassWin win;
    Menu items;
    int hot = -1;
    int id = -1;
    RECT rc{};
    HHOOK mouse{}, key{};
    ULONGLONG closedAt = 0;
    int closedId = -1;
    Screen at;  // a tela em que o menu está
} P;

std::vector<std::function<void()>> g_queue;

static void RunLater(std::function<void()> f) {
    g_queue.push_back(std::move(f));
    PostMessageW(g_ctl, WM_APP_RUN, 0, 0);
}

constexpr float kMenuRow = 26, kMenuSep = 11, kMenuPad = 6;

static void PaintBar();
static void UpdateDockVisibility();
static void IslandYield(bool volumeToo);
static void PeekClose();

static void ClosePopup() {
    if (!P.win.hwnd)
        return;
    if (P.mouse)
        UnhookWindowsHookEx(P.mouse);
    if (P.key)
        UnhookWindowsHookEx(P.key);
    P.mouse = P.key = nullptr;
    P.closedId = P.id;
    P.closedAt = GetTickCount64();
    P.id = P.hot = -1;
    P.win.Destroy();
    P.items.clear();
    PaintBar();
    UpdateDockVisibility();
}

static void PaintPopup() {
    float w = (P.rc.right - P.rc.left) / P.at.scale, h = (P.rc.bottom - P.rc.top) / P.at.scale;
    P.win.Paint(P.rc.right - P.rc.left, P.rc.bottom - P.rc.top, [&](Canvas& c) {
        float y = kMenuPad;
        for (int i = 0; i < (int)P.items.size(); i++) {
            auto& m = P.items[i];
            if (m.Sep()) {
                c.dc->FillRectangle({16, y + kMenuSep / 2, w - 16, y + kMenuSep / 2 + 1}, c.Brush(T.line).get());
                y += kMenuSep;
                continue;
            }
            bool hot = i == P.hot && m.enabled;
            if (hot)
                c.Fill({kMenuPad, y, w - kMenuPad, y + kMenuRow}, 6, C(AccentColor(), g_hc.on ? 1.f : .92f));
            auto col = hot ? OnAccent() : m.enabled ? T.text : T.gray;
            if (m.checked)
                c.Icon(L"\uE73E", {kMenuPad + 2, y, kMenuPad + 20, y + kMenuRow}, 10, col);
            c.Text(m.text, {kMenuPad + 21, y, w - 18, y + kMenuRow - 1}, 13.5f, col);
            if (!m.accel.empty())
                c.Text(m.accel, {20, y, w - kMenuPad - 11, y + kMenuRow - 1}, 12.5f, hot ? OnAccent(.85f) : m.enabled ? T.dim : T.gray, 400, DWRITE_TEXT_ALIGNMENT_TRAILING);
            y += kMenuRow;
        }
        c.Edge(w, h);
    }, P.at.scale);
}

static int PopupHit(int py) {
    float y = kMenuPad, v = py / P.at.scale;
    for (int i = 0; i < (int)P.items.size(); i++) {
        float h = P.items[i].Sep() ? kMenuSep : kMenuRow;
        if (v >= y && v < y + h)
            return P.items[i].Sep() || !P.items[i].enabled ? -1 : i;
        y += h;
    }
    return -1;
}

static void PopupInvoke(int i) {
    if (i < 0 || i >= (int)P.items.size() || !P.items[i].enabled)
        return;
    auto act = P.items[i].act;
    ClosePopup();
    if (act)
        RunLater(act);
}

static LRESULT PopupProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            int i = PopupHit(GET_Y_LPARAM(l));
            if (i != P.hot) {
                P.hot = i;
                PaintPopup();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (P.hot != -1) {
                P.hot = -1;
                PaintPopup();
            }
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
            PopupInvoke(PopupHit(GET_Y_LPARAM(l)));
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static LRESULT CALLBACK PopupMouseHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && (w == WM_LBUTTONDOWN || w == WM_RBUTTONDOWN || w == WM_MBUTTONDOWN)) {
        auto* e = (MSLLHOOKSTRUCT*)l;
        if (P.win.hwnd && !PtInRect(&P.rc, e->pt))
            RunLater(ClosePopup);
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static LRESULT CALLBACK PopupKeyHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && P.win.hwnd && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN)) {
        DWORD vk = ((KBDLLHOOKSTRUCT*)l)->vkCode;
        if (vk == VK_ESCAPE) {
            RunLater(ClosePopup);
            return 1;
        }
        if (vk == VK_RETURN) {
            RunLater([i = P.hot] { i < 0 ? ClosePopup() : PopupInvoke(i); });
            return 1;
        }
        if (vk == VK_DOWN || vk == VK_UP) {
            RunLater([d = vk == VK_DOWN ? 1 : -1] {
                int n = (int)P.items.size();
                if (!P.win.hwnd || !n)
                    return;
                int i = P.hot < 0 && d < 0 ? 0 : P.hot;
                for (int k = 0; k < n; k++) {
                    i = ((i + d) % n + n) % n;
                    if (!P.items[i].Sep() && P.items[i].enabled)
                        break;
                }
                P.hot = i;
                PaintPopup();
            });
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Abre abaixo de (x, y) ou, com `above`, centralizado acima desse ponto.
static void OpenPopup(Menu items, int x, int y, int id, bool above) {
    ClosePopup();
    IslandYield(false);
    PeekClose();
    // Remove separadores repetidos ou nas pontas.
    for (size_t i = 0; i < items.size();) {
        if (items[i].Sep() && (i == 0 || i + 1 == items.size() || items[i - 1].Sep()))
            items.erase(items.begin() + i);
        else
            i++;
    }
    float w = 180, h = kMenuPad * 2;
    for (auto& m : items) {
        h += m.Sep() ? kMenuSep : kMenuRow;
        float tw = TextWidth(m.text, 13.5f) + 60 + (m.accel.empty() ? 0 : TextWidth(m.accel, 12.5f) + 24);
        w = std::max(w, std::min(tw, 380.f));
    }
    // O menu abre na tela do ponto, na escala dela; o que ele abrir, também.
    P.at = g_at = ScreenAt({x, y});
    const RECT mon = P.at.mon;
    int pw = (int)ceilf(w * P.at.scale), ph = (int)ceilf(h * P.at.scale), m = (int)(6 * P.at.scale);
    if (above) {
        x -= pw / 2;
        y -= ph;
    }
    x = std::clamp(x, (int)mon.left + m, std::max((int)mon.left + m, (int)mon.right - pw - m));
    y = std::clamp(y, (int)mon.top, std::max((int)mon.top, (int)mon.bottom - ph));
    P.rc = {x, y, x + pw, y + ph};
    P.items = std::move(items);
    P.id = id;
    HWND wnd = MakeWindow(L"MacUI.Menu", SafeProc<PopupProc>, kOverlayEx, WS_POPUP, P.rc);
    DWORD round = 2 /*DWMWCP_ROUND*/;
    DwmSetWindowAttribute(wnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    P.win.Attach(wnd);
    P.win.SetTint(T.menu);
    P.win.SetGlass(0, 0, (float)pw, (float)ph, 0);
    PaintPopup();
    SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    P.mouse = SetWindowsHookExW(WH_MOUSE_LL, PopupMouseHook, g_inst, 0);
    P.key = SetWindowsHookExW(WH_KEYBOARD_LL, PopupKeyHook, g_inst, 0);
    PaintBar();
}

// O clique que fecha um menu não deve reabri-lo logo em seguida.
static bool JustClosed(int id) {
    return P.closedId == id && GetTickCount64() - P.closedAt < 250;
}

////////////////////////////////////////////////////////////////////////////////
// Janela "Sobre o Windows"

struct About {
    GlassWin win;
    int hot = -1;
    bool active = true;
    std::vector<std::pair<std::wstring, std::wstring>> rows;
    std::wstring model, version;
} A;
constexpr float kAboutW = 529, kAboutH = 470;

static std::wstring Replace(std::wstring s, std::wstring_view a, std::wstring_view b) {
    for (size_t i; (i = s.find(a)) != s.npos;)
        s.replace(i, a.size(), b);
    return s;
}

static std::wstring CpuName() {
    std::wstring s = RegStringLM(L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"ProcessorNameString");
    for (auto t : {L"(R)", L"(TM)", L" CPU", L" Processor"})
        s = Replace(s, t, L"");
    if (size_t i = s.find(L" @"); i != s.npos)
        s.resize(i);
    if (size_t i = s.find(L"Gen "); i != s.npos && i < 8)
        s.erase(0, i + 4);
    s = Replace(s, L"  ", L" ");
    StrTrimW(s.data(), L" ");
    return s.c_str();
}

static std::wstring GpuName() {
    com_ptr<IDXGIFactory1> f;
    std::wstring best;
    SIZE_T mem = 0;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(f.put()))))
        return best;
    com_ptr<IDXGIAdapter1> a;
    for (UINT i = 0; f->EnumAdapters1(i, a.put()) == S_OK; i++) {
        DXGI_ADAPTER_DESC1 d;
        if (SUCCEEDED(a->GetDesc1(&d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) && (best.empty() || d.DedicatedVideoMemory > mem)) {
            best = d.Description;
            mem = d.DedicatedVideoMemory;
        }
        a = nullptr;
    }
    return Replace(Replace(Replace(best, L"(R)", L""), L"(TM)", L""), L" GPU", L"");
}

static std::wstring DiskName() {
    WCHAR win[MAX_PATH];
    GetWindowsDirectoryW(win, MAX_PATH);
    WCHAR vol[] = L"\\\\.\\C:";
    vol[4] = win[0];
    DWORD n;
    std::wstring r;
    HANDLE h = CreateFileW(vol, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return r;
    STORAGE_DEVICE_NUMBER num{};
    BOOL ok = DeviceIoControl(h, IOCTL_STORAGE_GET_DEVICE_NUMBER, nullptr, 0, &num, sizeof num, &n, nullptr);
    CloseHandle(h);
    if (!ok)
        return r;
    h = CreateFileW((L"\\\\.\\PhysicalDrive" + std::to_wstring(num.DeviceNumber)).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return r;
    BYTE geo[256]{};
    if (DeviceIoControl(h, IOCTL_DISK_GET_DRIVE_GEOMETRY_EX, nullptr, 0, geo, sizeof geo, &n, nullptr)) {
        double gb = double(((DISK_GEOMETRY_EX*)geo)->DiskSize.QuadPart) / 1e9;
        STORAGE_PROPERTY_QUERY q{StorageDeviceSeekPenaltyProperty, PropertyStandardQuery};
        DEVICE_SEEK_PENALTY_DESCRIPTOR sp{};
        bool ssd = DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof q, &sp, sizeof sp, &n, nullptr) && !sp.IncursSeekPenalty;
        WCHAR b[64];
        if (gb >= 950)
            swprintf_s(b, L"%.*f TB", fabs(gb / 1000 - round(gb / 1000)) < .06 ? 0 : 1, gb / 1000);
        else
            swprintf_s(b, L"%.0f GB", gb);
        r = FillIn(ssd ? Tr(L"SSD de {0}", L"{0} SSD") : Tr(L"Disco de {0}", L"{0} Hard Drive"), b);
    }
    CloseHandle(h);
    return r;
}

static std::wstring WindowsVersion() {
    PCWSTR k = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    DWORD ubr = 0, cb = 4;
    RegGetValueW(HKEY_LOCAL_MACHINE, k, L"UBR", RRF_RT_REG_DWORD | RRF_SUBKEY_WOW6464KEY, nullptr, &ubr, &cb);
    return Tr(L"Versão ", L"Version ") + RegStringLM(k, L"DisplayVersion") + Tr(L" (Compilação ", L" (Build ") + RegStringLM(k, L"CurrentBuild") + L"." + std::to_wstring(ubr) + L")";
}

static void LoadAboutInfo() {
    PCWSTR bios = L"HARDWARE\\DESCRIPTION\\System\\BIOS";
    A.model = S.aboutModel;
    if (A.model.empty()) {
        std::wstring man = RegStringLM(bios, L"SystemManufacturer"), prod = RegStringLM(bios, L"SystemProductName");
        A.model = Lower(prod).starts_with(Lower(man)) ? prod : man + L" " + prod;
    }
    A.version = S.aboutVersion.empty() ? WindowsVersion() : S.aboutVersion;
    ULONGLONG kb = 0;
    GetPhysicallyInstalledSystemMemory(&kb);
    A.rows = {{Tr(L"Processador:", L"Processor:"), CpuName()},
              {Tr(L"Memória:", L"Memory:"), std::to_wstring((kb + (1 << 19)) >> 20) + L" GB RAM"},
              {Tr(L"Gráficos:", L"Graphics:"), GpuName()},
              {Tr(L"Armazenamento:", L"Storage:"), DiskName()}};
}

constexpr Rect kAboutBtn[2] = {{85, 418, 270, 445}, {280, 418, 443, 445}};

static void PaintAbout() {
    float s = GetDpiForWindow(A.win.hwnd) / 96.f;
    A.win.Paint((int)(kAboutW * s), (int)(kAboutH * s), [&](Canvas& c) {
        // Reflexos em tom pastel, como na referência.
        if (!T.dark && !g_hc.on) {
            auto g = c.Gradient({0, 40}, {kAboutW, kAboutH}, {{0, C(0xFFFFFF, .85f)}, {.22f, C(0xDDE3F4, .55f)}, {.45f, C(0xD9D3EC, .5f)}, {.62f, C(0xF3EFF3, .6f)}, {.8f, C(0xD6E4F3, .55f)}, {1, C(0xE0DCEE, .6f)}});
            c.dc->FillRectangle({0, 0, kAboutW, kAboutH}, g.get());
        }
        if (!g_hc.on)
            c.dc->FillRectangle({0, 0, kAboutW, 36}, c.Brush(T.dark ? C(0xFFFFFF, .05f) : C(0xFFFFFF, .55f)).get());
        c.dc->FillRectangle({0, 36, kAboutW, 37}, c.Brush(Ink(C(0x000000, .07f))).get());
        DrawTrafficLights(c, S.buttonsLeft ? 20 : kAboutW - 60, 18, A.active, A.hot >= 0 && A.hot < 3 ? A.hot : -1, -1, T.dark, false, false, !S.buttonsLeft);
        c.Center(Tr(L"Sobre o Windows", L"About Windows"), {80, 0, kAboutW - 80, 36}, 14, T.text, 600);

        float mid = kAboutW / 2;
        Rect logo{mid - 61, 66, mid + 61, 188};
        for (int i = 6; i > 0 && !g_hc.on; i--)
            c.Fill({logo.left - i, logo.top + 2.f, logo.right + i, logo.bottom + 2.f + i}, 22.f + i, C(0x3C4670, .018f));
        DrawPanes(c, logo, 5, 22, 3, [&](ID2D1Geometry* g, Rect p, int i) {
            if (g_hc.on)
                return c.dc->FillGeometry(g, c.Brush(T.text).get());
            auto b = c.Gradient({p.left, p.top}, {p.right, p.bottom}, {{0, C(0xFFFFFF, .95f)}, {.55f, C(i & 1 ? 0xE2E6F4 : 0xE9E9F5, .92f)}, {1, C(0xD3D8EA, .92f)}});
            c.dc->FillGeometry(g, b.get());
            c.dc->DrawGeometry(g, c.Brush(C(0xFFFFFF)).get(), 1.4f);
        });
        c.Center(L"Windows", {20, 200, kAboutW - 20, 232}, 24, T.text, 700);
        c.Center(A.model, {20, 229, kAboutW - 20, 253}, 17, T.text, 600);
        c.Center(A.version, {20, 254, kAboutW - 20, 275}, 14, T.text);
        c.Center(S.aboutTagline, {20, 275, kAboutW - 20, 296}, 14, T.text);
        float y = 312;
        for (auto& r : A.rows) {
            c.Text(r.first, {20, y, 183, y + 21}, 14, T.text, 600, DWRITE_TEXT_ALIGNMENT_TRAILING);
            c.Text(r.second, {191, y, kAboutW - 14, y + 21}, 14, T.text);
            y += 21.4f;
        }
        PCWSTR label[] = {Tr(L"Atualização de Software…", L"Software Update…"), Tr(L"Relatório do Sistema…", L"System Report…")};
        for (int i = 0; i < 2; i++) {
            Rect r = kAboutBtn[i];
            if (!g_hc.on)
                c.Fill({r.left, r.top + 1, r.right, r.bottom + 1}, 6, C(0x000000, .12f));
            c.Plate(r, 6, T.dark ? A.hot == 10 + i ? C(0x6B6F78) : C(0x5B5E66) : A.hot == 10 + i ? C(0xF2F4F8) : C(0xFFFFFF), A.hot == 10 + i);
            c.Center(label[i], r, 13.5f, T.text);
        }
        c.Edge(kAboutW, kAboutH);
    }, s);
}

static int AboutHit(HWND h, POINT p) {
    float s = GetDpiForWindow(h) / 96.f, x = p.x / s, y = p.y / s;
    const float first = S.buttonsLeft ? 10 : kAboutW - 70;
    if (y > 8 && y < 28 && x > first && x < first + 60)
        return LightAt(std::min(2, (int)((x - first) / 20)), !S.buttonsLeft);
    for (int i = 0; i < 2; i++) {
        auto& r = kAboutBtn[i];
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom)
            return 10 + i;
    }
    return -1;
}

static LRESULT AboutProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_NCCALCSIZE:
            if (w)
                return 0;
            break;
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ScreenToClient(h, &p);
            return AboutHit(h, p) >= 0 ? HTCLIENT : p.y < 36 * (int)GetDpiForWindow(h) / 96 ? HTCAPTION : HTCLIENT;
        }
        case WM_NCACTIVATE:
            A.active = w;
            if (A.win.hwnd)
                PaintAbout();
            return TRUE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            int i = AboutHit(h, {GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            if (i != A.hot) {
                A.hot = i;
                PaintAbout();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            A.hot = -1;
            PaintAbout();
            return 0;
        case WM_LBUTTONUP:
            switch (AboutHit(h, {GET_X_LPARAM(l), GET_Y_LPARAM(l)})) {
                case 0:
                    PostMessageW(h, WM_CLOSE, 0, 0);
                    break;
                case 1:
                    ShowWindow(h, SW_MINIMIZE);
                    break;
                case 10:
                    Open(L"ms-settings:windowsupdate");
                    break;
                case 11:
                    Open(L"msinfo32.exe");
                    break;
            }
            return 0;
        case WM_KEYDOWN:
            if (w == VK_ESCAPE)
                PostMessageW(h, WM_CLOSE, 0, 0);
            return 0;
        case WM_DPICHANGED: {
            RECT* r = (RECT*)l;
            SetWindowPos(h, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            A.win.SetGlass(0, 0, (float)(r->right - r->left), (float)(r->bottom - r->top), 0);
            PaintAbout();
            return 0;
        }
        case WM_CLOSE:
            A.win.Destroy();
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void OpenAbout() {
    if (A.win.hwnd) {
        ActivateWindow(A.win.hwnd);
        return;
    }
    LoadAboutInfo();
    const RECT mon = g_at.mon;
    int w = (int)(kAboutW * g_at.scale), h = (int)(kAboutH * g_at.scale);
    int x = (mon.left + mon.right - w) / 2, y = mon.top + (int)((mon.bottom - mon.top - h) * .4f);
    HWND wnd = MakeWindow(L"MacUI.About", SafeProc<AboutProc>, WS_EX_NOREDIRECTIONBITMAP | WS_EX_APPWINDOW,
                          WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, {x, y, x + w, y + h});
    SetWindowTextW(wnd, Tr(L"Sobre o Windows", L"About Windows"));
    A.win.Attach(wnd);
    A.win.SetTint(T.about);
    A.win.SetGlass(0, 0, (float)w, (float)h, 0);
    PaintAbout();
    SetWindowPos(wnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    ShowWindow(wnd, SW_SHOW);
    SetForegroundWindow(wnd);
}
