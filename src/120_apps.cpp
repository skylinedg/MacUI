////////////////////////////////////////////////////////////////////////////////
// Apps e janelas

struct IconImage {
    int w = 0, h = 0;
    std::vector<UINT32> px;
    RECT box{};              // área com pixels visíveis
    bool fullBleed = false;  // o ícone já é um bloco cheio
    com_ptr<ID2D1Bitmap> bmp;
    int serial = 0;          // dispositivo ao qual `bmp` pertence
};

struct App {
    std::wstring key, name, parse, aumid;
    std::wstring file;                       // programa, quando o ícone deve vir dele
    std::wstring target;                     // programa que recebe um arquivo solto no Dock
    std::shared_ptr<IconImage> icon, small;  // 256 e 128 pixels
    std::wstring find;                       // nome normalizado para a busca
    bool asked = false;                      // o ícone de 128 pixels já foi pedido
    enum : char { NotAsked, Asked, NoIcon } dockIcon = NotAsked;  // o de 256, do Dock
};
using AppPtr = std::shared_ptr<App>;

struct AppDb {
    std::map<std::wstring, AppPtr> byAumid, byExe;
} Db;

static std::wstring PropStr(IShellItem2* it, const PROPERTYKEY& k) {
    PWSTR p = nullptr;
    std::wstring s;
    if (SUCCEEDED(it->GetString(k, &p)) && p)
        s = p;
    CoTaskMemFree(p);
    return s;
}

// O windhawk.exe é de 32 bits. Nele, a pasta de apps devolve um ícone genérico para
// os programas de 64 bits: o ícone precisa vir do próprio arquivo.
static std::wstring IconFile(const std::wstring& target) {
    static const auto env = [](PCWSTR n) {
        WCHAR b[MAX_PATH]{};
        GetEnvironmentVariableW(n, b, MAX_PATH);
        return std::wstring(b);
    };
    static const std::wstring x64 = env(L"ProgramW6432"), sys = env(L"windir") + L"\\System32\\", native = env(L"windir") + L"\\Sysnative\\";
    if (x64.empty() || target.empty())
        return L"";
    auto under = [&](const std::wstring& dir) { return target.size() > dir.size() && !_wcsnicmp(target.c_str(), dir.c_str(), dir.size()); };
    if (under(x64 + L"\\") && PathFileExistsW(target.c_str()))
        return target;
    if (under(sys) && !PathFileExistsW(target.c_str()))
        if (std::wstring q = native + target.substr(sys.size()); PathFileExistsW(q.c_str()))
            return q;
    return L"";
}

static AppPtr AppFromItem(IShellItem2* it, std::wstring aumid) {
    auto a = std::make_shared<App>();
    PWSTR n = nullptr;
    if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &n)) && n)
        a->name = n;
    CoTaskMemFree(n);
    a->aumid = aumid;
    a->key = Lower(aumid);
    a->parse = L"shell:AppsFolder\\" + aumid;
    if (a->key == L"microsoft.windows.explorer")
        a->name = Tr(L"Explorador", L"File Explorer");
    if (PropStr(it, kPropArgs).empty()) {  // com argumentos, o atalho tem ícone próprio
        a->target = PropStr(it, kPropTarget);
        a->file = IconFile(a->target);
    }
    return a;
}

static AppDb ReadApps() {
    AppDb Db;
    com_ptr<IShellItem> folder;
    com_ptr<IEnumShellItems> en;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT, nullptr, IID_PPV_ARGS(folder.put()))) ||
        FAILED(folder->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(en.put()))))
        return Db;
    com_ptr<IShellItem> it;
    while (en->Next(1, it.put(), nullptr) == S_OK) {
        if (auto i2 = it.try_as<IShellItem2>()) {
            std::wstring aumid = PropStr(i2.get(), kPropAumid);
            if (!aumid.empty()) {
                auto a = AppFromItem(i2.get(), aumid);
                Db.byAumid[a->key] = a;
                std::wstring exe = Lower(PropStr(i2.get(), kPropTarget));
                // Atalhos com argumentos (PWAs, por exemplo) não representam o exe.
                if (exe.ends_with(L".exe") && PropStr(i2.get(), kPropArgs).empty())
                    Db.byExe.try_emplace(exe, a);
            }
        }
        it = nullptr;
    }
    Wh_Log(L"%d apps", (int)Db.byAumid.size());
    return Db;
}

// Junta uma leitura nova à atual. Os apps que continuam instalados mantêm o objeto, com
// os ícones já carregados. Devolve falso quando nada mudou.
static bool MergeApps(AppDb now) {
    if (now.byAumid.empty())  // a leitura falhou
        return false;
    auto gone = [&](const AppPtr& a) { return !a->aumid.empty() && !now.byAumid.contains(a->key); };
    size_t removed = std::erase_if(Db.byAumid, [&](auto& i) { return gone(i.second); });
    std::erase_if(Db.byExe, [&](auto& i) { return gone(i.second); });
    bool added = false;
    for (auto& i : now.byAumid)
        added |= Db.byAumid.insert(i).second;
    for (auto& i : now.byExe) {
        auto& a = Db.byExe[i.first];
        if (!a || a->aumid.empty())
            a = Db.byAumid[i.second->key];
    }
    return added || removed;
}

static AppPtr FindAumid(const std::wstring& aumid) {
    auto i = Db.byAumid.find(Lower(aumid));
    return i == Db.byAumid.end() ? nullptr : i->second;
}

static AppPtr AppFromExe(const std::wstring& path) {
    std::wstring low = Lower(path);
    if (auto i = Db.byExe.find(low); i != Db.byExe.end())
        return i->second;
    if (!PathFileExistsW(path.c_str()))
        return nullptr;
    auto a = std::make_shared<App>();
    a->key = low;
    a->parse = path;
    a->target = path;
    a->name = PathFindFileNameW(path.c_str());
    if (a->name.size() > 4)
        a->name.resize(a->name.size() - 4);
    com_ptr<IShellItem2> it;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(it.put())))) {
        static const PROPERTYKEY desc = {{0x0CEF7D53, 0xFA64, 0x11D1, {0xA2, 0x03, 0x00, 0x00, 0xF8, 0x1F, 0xED, 0xEE}}, 3};
        std::wstring d = PropStr(it.get(), desc);
        if (!d.empty())
            a->name = d;
    }
    Db.byExe[low] = a;
    return a;
}

static std::wstring ProcessPath(DWORD pid, std::wstring* aumid = nullptr) {
    std::wstring s;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR b[1024];
        DWORD n = 1024;
        if (QueryFullProcessImageNameW(p, 0, b, &n))
            s = b;
        UINT32 c = 1024;
        if (aumid && GetApplicationUserModelId(p, &c, b) == ERROR_SUCCESS)
            *aumid = b;
        CloseHandle(p);
    }
    return s;
}

static bool IsDesktop(HWND h) {
    auto c = ClassOf(h);
    return !h || c == L"Progman" || c == L"WorkerW";
}

static AppPtr IdentifyWindow(HWND h, DWORD pid) {
    com_ptr<IPropertyStore> ps;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(ps.put())))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        AppPtr a;
        if (SUCCEEDED(ps->GetValue(kPropAumid, &v)) && v.vt == VT_LPWSTR)
            a = FindAumid(v.pwszVal);
        PropVariantClear(&v);
        if (a)
            return a;
    }
    std::wstring aumid, path = ProcessPath(pid, &aumid);
    if (!aumid.empty())
        if (auto a = FindAumid(aumid))
            return a;
    if (path.empty())
        return nullptr;
    if (!_wcsicmp(PathFindFileNameW(path.c_str()), L"explorer.exe"))
        if (auto a = FindAumid(L"Microsoft.Windows.Explorer"))
            return a;
    return AppFromExe(path);
}

struct Resolved {
    DWORD pid = 0;
    AppPtr app;
    ULONGLONG since = 0;
    bool settled = false;
};
std::map<HWND, Resolved> g_resolved;  // só a thread da interface usa

// Descobrir o app de uma janela consulta o shell e abre o processo dela. A resposta só muda
// nos primeiros segundos da janela, enquanto o app ainda pode definir a própria identidade.
static AppPtr ResolveWindow(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    auto& r = g_resolved[h];
    if (r.settled && r.pid == pid)
        return r.app;
    ULONGLONG now = GetTickCount64();
    if (r.pid != pid)
        r = {pid, nullptr, now};
    r.app = IdentifyWindow(h, pid);
    r.settled = r.app && now - r.since > 5000;
    return r.app;
}

static bool IsCloaked(HWND h) {
    DWORD c = 0;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &c, sizeof c);
    return c != 0;
}

static bool IsAppWindow(HWND h) {
    if (!IsWindowVisible(h))
        return false;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW)
        return false;
    if (!(ex & WS_EX_APPWINDOW) && (GetWindow(h, GW_OWNER) || (ex & WS_EX_NOACTIVATE)))
        return false;
    if (!GetWindowTextLengthW(h) || IsCloaked(h))
        return false;
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    // CoreWindow no nível superior é sempre do shell (Iniciar, busca, notificações).
    return pid != GetCurrentProcessId() && !IsDesktop(h) && ClassOf(h) != L"Windows.UI.Core.CoreWindow";
}

static std::wstring TitleOf(HWND h) {
    WCHAR b[256]{};
    InternalGetWindowText(h, b, 256);
    return b;
}

static void ActivateWindow(HWND h) {
    if (IsIconic(h))
        ShowWindowAsync(h, SW_RESTORE);
    SetForegroundWindow(h);
}

static std::shared_ptr<IconImage> LoadIconImage(const std::wstring& parse, int size = 256, bool thumb = false) {
    // Para apps empacotados, SIIGBF_ICONONLY devolve um ícone genérico em
    // processos de 32 bits, como o windhawk.exe. SIIGBF_SCALEUP não tem o problema.
    bool packaged = parse.find(L'!') != parse.npos;
    com_ptr<IShellItemImageFactory> f;
    HBITMAP bmp = nullptr;
    if (FAILED(SHCreateItemFromParsingName(parse.c_str(), nullptr, IID_PPV_ARGS(f.put()))) ||
        FAILED(f->GetImage({size, size}, thumb || packaged ? (SIIGBF)0x100 : SIIGBF_ICONONLY, &bmp)))
        return nullptr;
    BITMAP bm{};
    GetObjectW(bmp, sizeof bm, &bm);
    auto r = std::make_shared<IconImage>();
    r->w = bm.bmWidth;
    r->h = bm.bmHeight;
    r->px.resize((size_t)r->w * r->h);
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), r->w, -r->h, 1, 32, BI_RGB}};
    HDC dc = GetDC(nullptr);
    GetDIBits(dc, bmp, 0, (UINT)r->h, r->px.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    DeleteObject(bmp);

    RECT b{r->w, r->h, 0, 0};
    size_t solid = 0;
    for (int y = 0; y < r->h; y++)
        for (int x = 0; x < r->w; x++) {
            UINT a = r->px[(size_t)y * r->w + x] >> 24;
            if (a > 24) {
                b.left = std::min<LONG>(b.left, x);
                b.top = std::min<LONG>(b.top, y);
                b.right = std::max<LONG>(b.right, x + 1);
                b.bottom = std::max<LONG>(b.bottom, y + 1);
            }
            solid += a > 230;
        }
    if (b.right <= b.left)
        return nullptr;
    r->box = b;
    double area = double(b.right - b.left) * (b.bottom - b.top);
    double ratio = double(b.right - b.left) / (b.bottom - b.top);
    r->fullBleed = solid / area > .93 && ratio > .95 && ratio < 1.05;
    return r;
}

static std::shared_ptr<IconImage> LoadAppIcon(const App& a, int size) {
    auto r = a.file.empty() ? nullptr : LoadIconImage(a.file, size);
    return r ? r : LoadIconImage(a.parse, size);
}
