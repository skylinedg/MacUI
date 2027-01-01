////////////////////////////////////////////////////////////////////////////////
// Menu Iniciar e busca

struct Recent {
    std::wstring name, path, when;
    std::shared_ptr<IconImage> icon;
    std::wstring link;  // o atalho em Recentes, para poder tirar da lista
};
struct Hit {
    AppPtr app;                 // quando for um app
    std::wstring title, kind, target;
    PCWSTR glyph = nullptr;
    std::shared_ptr<IconImage> icon;
    std::wstring copy;       // contas e conversões: o que Enter copia
    PCWSTR group = nullptr;  // o título do grupo, quando não é o de costume
};
struct IconMsg {
    AppPtr app;
    std::shared_ptr<IconImage> icon;
    int size;
};
struct FileMsg {
    int gen;
    std::vector<Hit> hits;
};
enum { DATA_ICON, DATA_PINS, DATA_RECENT, DATA_FILES, DATA_APPS };

struct Start {
    Panel p;
    TextField q;
    bool spot = false, all = false;
    float scroll = 0, target = 0, limit = 0;
    int sel = -1;                 // item selecionado pelo teclado
    float selY = 0;
    double scrolledAt = 0;  // o último quadro da rolagem
    std::vector<AppPtr> pins, apps;
    std::vector<Recent> recent;
    std::vector<Hit> hits, files;
    std::shared_ptr<IconImage> face;
    std::wstring user;
    ULONGLONG closedAt = 0;
    std::wstring closedOn;  // em que tela estava
} N;

std::atomic<int> g_searchGen;
// Os ícones do Dock e do Iniciar são lidos por uma fila com até duas threads, para um que
// demore não segurar os outros. Elas saem depois de um tempo sem pedidos.
struct IconJob {
    AppPtr app;
    int size;
};
std::mutex g_iconLock;
std::condition_variable g_iconReady;
std::deque<IconJob> g_iconQueue;
int g_iconThreads;  // com g_iconLock


constexpr float kStartW = 668, kStartMin = 560, kStartMax = 860, kCell = 104, kCellH = 97, kSpotW = 620;

static bool StartOpen() { return N.p.Open(); }
static bool PanelsOpen() { return StartOpen() || Q.p.Open() || g_alert.Open(); }
static HWND StartWindow() { return N.p.win.hwnd; }
static bool StartOn(const Screen& s) { return StartOpen() && SameScreen(N.p.at, s); }
static void LaunchApp(const AppPtr& a, PCWSTR verb = nullptr);

// Os widgets saem de cena enquanto um painel ocupa o lugar deles.
static void UpdateWidgetVisibility() {
    static float shown[2] = {1, 1};
    static HWND last[2];
    GlassWin* w[] = {&W1, &W2};
    for (int i = 0; i < 2; i++) {
        if (!w[i]->hwnd)
            continue;
        if (last[i] != w[i]->hwnd) {
            last[i] = w[i]->hwnd;
            shown[i] = 1;
        }
        RECT r, x;
        GetWindowRect(w[i]->hwnd, &r);
        bool covered = false;
        for (Panel* p : {&N.p, &Q.p, &g_osd}) {
            RECT b = p->Bounds();
            covered |= p->Open() && IntersectRect(&x, &r, &b);
        }
        float to = covered ? 0.f : 1.f;
        if (to == shown[i])
            continue;
        shown[i] = to;
        if (ReduceMotion()) {
            w[i]->root.Opacity(to);
            continue;
        }
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(1, to);
        a.Duration(std::chrono::milliseconds(covered ? 120 : 220));
        w[i]->root.StartAnimation(L"Opacity", a);
    }
}

// Sem acentos e em minúsculas, para a busca.
static std::wstring Fold(const std::wstring& s) {
    WCHAR b[512];
    int n = FoldStringW(MAP_COMPOSITE, s.c_str(), (int)std::min<size_t>(s.size(), 250), b, 512);
    std::wstring r(b, (size_t)std::max(n, 0));
    std::erase_if(r, [](WCHAR c) { return c >= 0x300 && c < 0x370; });
    return Lower(r);
}

static void IconThread() {
    ComThread com;
    for (;;) {
        IconJob job;
        {
            std::unique_lock l(g_iconLock);
            if (!g_iconReady.wait_for(l, std::chrono::seconds(10), [] { return !g_iconQueue.empty(); })) {
                g_iconThreads--;
                return;
            }
            job = std::move(g_iconQueue.front());
            g_iconQueue.pop_front();
        }
        if (g_stopping)
            return;
        std::shared_ptr<IconImage> icon;
        try {
            icon = g_calls.icon(*job.app, job.size);
        } catch (...) {
        }
        // A referência vai junto: o app só pode ser desfeito na thread da interface.
        auto* m = new IconMsg{std::move(job.app), std::move(icon), job.size};
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_ICON, (LPARAM)m))
            delete m;
    }
}

static void AskIcon(const AppPtr& a, int size) {
    {
        std::lock_guard l(g_iconLock);
        // Os do Dock, que está à vista, passam à frente dos do Iniciar.
        auto at = size == kDockIconPx ? std::find_if(g_iconQueue.begin(), g_iconQueue.end(), [](const IconJob& j) { return j.size != kDockIconPx; })
                                      : g_iconQueue.end();
        g_iconQueue.insert(at, {a, size});
        if (g_iconThreads < 2) {
            g_iconThreads++;
            std::thread(IconThread).detach();
        }
    }
    g_iconReady.notify_one();
}

static IconImage* SmallIcon(const AppPtr& a) {
    if (a->small)
        return a->small.get();
    if (a->icon)
        return a->icon.get();
    if (!a->asked) {
        a->asked = true;
        AskIcon(a, kStartIconPx);
    }
    return nullptr;
}

// Desenha o bloco de um app em qualquer área.
static void AppTile(Canvas& c, const AppPtr& a, Rect r) {
    D2D1_MATRIX_3X2_F old;
    c.dc->GetTransform(&old);
    float k = (r.right - r.left) / 100;
    c.dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(r.left, r.top) * *(D2D1::Matrix3x2F*)&old);
    if (!DrawKnownApp(c, a->key)) {
        IconImage* im = SmallIcon(a);
        if (im)
            DrawAppTile(c, im);
        else
            c.Plate(kTile, kTileR, T.off);
    }
    c.dc->SetTransform(old);
}

static void CloseStart() {
    if (!N.p.Open())
        return;
    g_searchGen++;
    ClosePopup();
    N.closedOn = N.p.at.name;
    N.p.Close();
    N.closedAt = GetTickCount64();
    PaintBar();
    UpdateDockVisibility();
    UpdateWidgetVisibility();
}

static void Launch(const std::wstring& what, PCWSTR verb = nullptr) {
    CloseStart();
    Open(what, nullptr, verb);
}

////////////////////////////////////////////////////////////////////////////////
// Dados do menu

static void StorePins() {
    std::vector<std::wstring> v;
    for (auto& a : N.pins)
        v.push_back(a->aumid.empty() ? a->parse : a->aumid);
    StoreList(L"startPins", v);
}

// Lê os fixados do Iniciar original, na primeira vez, pelo comando oficial de
// exportação do layout. Os apps que estavam em pastas aparecem soltos.
static void ImportPins() {
    std::thread([] {
        ComThread com;
        WCHAR tmp[MAX_PATH], win[MAX_PATH];
        GetTempPathW(MAX_PATH, tmp);
        GetWindowsDirectoryW(win, MAX_PATH);
        std::wstring file = std::wstring(tmp) + L"macui-start.json", ps = std::wstring(win) + L"\\Sysnative\\WindowsPowerShell\\v1.0\\powershell.exe";
        if (!PathFileExistsW(ps.c_str()))  // já é um processo de 64 bits
            ps = std::wstring(win) + L"\\System32\\WindowsPowerShell\\v1.0\\powershell.exe";
        std::wstring quoted;  // o nome do usuário pode ter um apóstrofo
        for (WCHAR c : file)
            quoted += c == L'\'' ? L"''" : std::wstring(1, c);
        std::wstring cmd = L"\"" + ps + L"\" -NoProfile -NonInteractive -Command \"Export-StartLayout -Path '" + quoted + L"'\"";
        STARTUPINFOW si{sizeof si};
        PROCESS_INFORMATION pi{};
        std::string json;
        if (CreateProcessW(ps.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 20000);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            HANDLE f = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
            if (f != INVALID_HANDLE_VALUE) {
                DWORD n = 0;
                json.resize(std::min<DWORD>(GetFileSize(f, nullptr), 1 << 20));
                ReadFile(f, json.data(), (DWORD)json.size(), &n, nullptr);
                json.resize(n);
                CloseHandle(f);
                DeleteFileW(file.c_str());
            }
        }
        auto* out = new std::vector<std::wstring>;
        for (size_t i = 0; (i = json.find("\":\"", i)) != json.npos;) {
            size_t k = json.rfind('"', i - 1);
            std::string key = json.substr(k + 1, i - k - 1), val;
            for (i += 3; i < json.size() && json[i] != '"'; i++) {
                if (json[i] == '\\' && i + 1 < json.size())
                    i++;
                val += json[i];
            }
            std::wstring w((size_t)MultiByteToWideChar(CP_UTF8, 0, val.c_str(), (int)val.size(), nullptr, 0), 0);
            MultiByteToWideChar(CP_UTF8, 0, val.c_str(), (int)val.size(), w.data(), (int)w.size());
            if (key == "packagedAppId") {
                out->push_back(w);
            } else if (key == "desktopAppLink") {
                WCHAR path[MAX_PATH]{};
                ExpandEnvironmentStringsW(w.c_str(), path, MAX_PATH);
                com_ptr<IShellItem2> it;
                if (FAILED(SHCreateItemFromParsingName(path, nullptr, IID_PPV_ARGS(it.put()))))
                    continue;
                std::wstring t = PropStr(it.get(), kPropAumid);
                out->push_back(t.empty() ? PropStr(it.get(), kPropTarget) : t);
            }
        }
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_PINS, (LPARAM)out))
            delete out;
    }).detach();
}

static void LoadStartPins() {
    N.apps.clear();
    for (auto& i : Db.byAumid)
        if (!i.second->name.empty())
            N.apps.push_back(i.second);
    for (auto& a : N.apps)
        if (a->find.empty())
            a->find = Fold(a->name);
    std::sort(N.apps.begin(), N.apps.end(), [](const AppPtr& a, const AppPtr& b) {
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT, LINGUISTIC_IGNORECASE | SORT_DIGITSASNUMBERS, a->name.c_str(), -1, b->name.c_str(), -1, nullptr, nullptr, 0) == CSTR_LESS_THAN;
    });
    N.pins.clear();
    auto add = [](AppPtr a) {
        if (a && std::find(N.pins.begin(), N.pins.end(), a) == N.pins.end())
            N.pins.push_back(a);
    };
    for (auto& t : StoredList(L"startPins"))
        add(AppFromToken(t));
    if (N.pins.empty())
        for (auto& t : S.dockApps)
            if (Lower(t) != L"start")
                add(AppFromToken(t));
    static bool asked = false;
    // Só com a lista de apps: sem ela, os fixados importados seriam descartados.
    if (S.startMenu && !asked && !Db.byAumid.empty() && !Wh_GetIntValue(L"startImported", 0)) {
        asked = true;
        ImportPins();
    }
}

static void LoadRecent() {
    if (!RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Start_TrackDocs", 1)) {
        N.recent.clear();
        return;
    }
    std::thread([] {
        ComThread com;
        WCHAR dir[MAX_PATH];
        auto* out = new std::vector<Recent>;
        std::vector<std::pair<ULONGLONG, std::wstring>> links;
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_RECENT, nullptr, 0, dir))) {
            WIN32_FIND_DATAW fd;
            HANDLE f = FindFirstFileW((std::wstring(dir) + L"\\*.lnk").c_str(), &fd);
            if (f != INVALID_HANDLE_VALUE) {
                do
                    links.push_back({(ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32 | fd.ftLastWriteTime.dwLowDateTime, std::wstring(dir) + L"\\" + fd.cFileName});
                while (FindNextFileW(f, &fd));
                FindClose(f);
            }
        }
        std::sort(links.rbegin(), links.rend());
        FILETIME nf;
        GetSystemTimeAsFileTime(&nf);
        ULONGLONG now = (ULONGLONG)nf.dwHighDateTime << 32 | nf.dwLowDateTime;
        for (size_t i = 0; i < links.size() && i < 40 && out->size() < 6; i++) {
            com_ptr<IShellLinkW> sl;
            WCHAR path[MAX_PATH]{};
            if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_ALL, IID_PPV_ARGS(sl.put()))) ||
                FAILED(sl.as<IPersistFile>()->Load(links[i].second.c_str(), STGM_READ)) || sl->GetPath(path, MAX_PATH, nullptr, SLGP_RAWPATH) != S_OK || !path[0] ||
                PathIsNetworkPathW(path))
                continue;
            DWORD at = GetFileAttributesW(path);
            if (at == INVALID_FILE_ATTRIBUTES || at & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN))
                continue;
            ULONGLONG min = (now - links[i].first) / 600000000ull;
            auto ago = [](ULONGLONG v, PCWSTR unit) { return FillIn(Tr(L"Há {0}{1}", L"{0}{1} ago"), std::to_wstring(v), unit); };
            std::wstring when = min < 2 ? Tr(L"Agora", L"Now") : min < 60 ? ago(min, L" min") : min < 1440 ? ago(min / 60, L" h") : min < 2880 ? Tr(L"Ontem", L"Yesterday") : ago(min / 1440, Tr(L" dias", L" days"));
            out->push_back({PathFindFileNameW(path), path, when, LoadIconImage(path, 64, true), links[i].second});
        }
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_RECENT, (LPARAM)out))
            delete out;
    }).detach();
}

static void LoadUser() {
    if (!N.user.empty())
        return;
    WCHAR b[256]{};
    ULONG n = 256;
    if (!GetUserNameExW(3 /*NameDisplay*/, b, &n) || !b[0]) {
        n = 256;
        GetUserNameW(b, &n);
    }
    N.user = b;
    // Foto da conta: o caminho fica no registro, por SID.
    std::wstring pic = RegStringLM((L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AccountPicture\\Users\\" + UserSid()).c_str(), L"Image96");
    com_ptr<IStream> st;
    if (!pic.empty() && SUCCEEDED(SHCreateStreamOnFileEx(pic.c_str(), STGM_READ, 0, FALSE, nullptr, st.put())))
        N.face = DecodeImage(st.get(), 96);
}
