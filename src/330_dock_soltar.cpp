////////////////////////////////////////////////////////////////////////////////
// Soltar arquivos no Dock
//
// Num app, abre os arquivos nele. Na Lixeira, manda para a Lixeira, e só se for possível
// recuperar: o que o Windows apagaria de vez é recusado.

static std::vector<std::wstring> DroppedFiles(IDataObject* d) {
    std::vector<std::wstring> v;
    FORMATETC f{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM s{};
    if (!d || FAILED(d->GetData(&f, &s)))
        return v;
    auto h = (HDROP)s.hGlobal;
    const UINT n = DragQueryFileW(h, 0xFFFFFFFF, nullptr, 0);
    for (UINT i = 0; i < n; i++) {
        std::wstring p(DragQueryFileW(h, i, nullptr, 0), 0);
        if (!p.empty() && DragQueryFileW(h, i, p.data(), (UINT)p.size() + 1))
            v.push_back(std::move(p));
    }
    ReleaseStgMedium(&s);
    return v;
}

// Só um disco fixo deste computador tem Lixeira com certeza: rede, pendrive e CD não têm, e
// o que já está na Lixeira seria apagado de vez.
static bool CanRecycle(const std::wstring& p) {
    if (p.size() < 4 || p[1] != L':' || p[2] != L'\\' || PathIsRootW(p.c_str()))
        return false;
    if (Lower(p).find(L"\\$recycle.bin") != std::wstring::npos)
        return false;
    const WCHAR root[] = {p[0], L':', L'\\', 0};
    return GetDriveTypeW(root) == DRIVE_FIXED;
}

// A pessoa pode ter mandado o Windows apagar direto, ou a Lixeira ser pequena demais.
struct BinLimit {
    bool nuke = false;
    ULONGLONG max = 0;  // bytes; 0: sem informação
};
static BinLimit BinOf(const std::wstring& path) {
    constexpr PCWSTR explorer = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\BitBucket",
                     policy = L"Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer";
    BinLimit b;
    b.nuke = RegDword(policy, L"NoRecycleFiles", 0) || RegDword(explorer, L"NukeOnDelete", 0);
    const WCHAR root[] = {path[0], L':', L'\\', 0};
    WCHAR volume[64]{};
    if (!GetVolumeNameForVolumeMountPointW(root, volume, 64))
        return b;
    std::wstring guid = volume;  // \\?\Volume{...}\ .
    const size_t from = guid.find(L'{'), to = guid.find(L'}');
    if (from == guid.npos || to == guid.npos)
        return b;
    const std::wstring key = std::wstring(explorer) + L"\\Volume\\" + guid.substr(from, to - from + 1);
    b.nuke |= RegDword(key.c_str(), L"NukeOnDelete", 0) != 0;
    b.max = (ULONGLONG)RegDword(key.c_str(), L"MaxCapacity", 0) << 20;
    return b;
}

// O tamanho de um arquivo ou de uma pasta inteira; para de contar ao passar de `limit`.
static ULONGLONG SizeUpTo(const std::wstring& path, ULONGLONG limit, int depth = 0) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a))
        return 0;
    ULONGLONG total = (ULONGLONG)a.nFileSizeHigh << 32 | a.nFileSizeLow;
    if (!(a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || (a.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) || depth > 64)
        return total;
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((path + L"\\*").c_str(), &f);
    if (h == INVALID_HANDLE_VALUE)
        return total;
    do {
        if (wcscmp(f.cFileName, L".") && wcscmp(f.cFileName, L".."))
            total += SizeUpTo(path + L"\\" + f.cFileName, limit, depth + 1);
    } while (total <= limit && FindNextFileW(h, &f));
    FindClose(h);
    return total;
}

// Cabe tudo na Lixeira? Na dúvida, não.
static bool FitsInBin(const std::vector<std::wstring>& files) {
    std::map<wchar_t, ULONGLONG> used;
    for (auto& p : files) {
        if (!CanRecycle(p))
            return false;
        const BinLimit b = BinOf(p);
        if (b.nuke)
            return false;
        if (b.max && (used[towupper(p[0])] += SizeUpTo(p, b.max)) > b.max)
            return false;
    }
    return !files.empty();
}

// A última palavra é do Windows: se ele for apagar de vez em vez de mandar para a Lixeira, a
// operação é recusada antes de começar.
struct OnlyRecycle : winrt::implements<OnlyRecycle, IFileOperationProgressSink> {
    int refused = 0;
    HRESULT __stdcall PreDeleteItem(DWORD flags, IShellItem*) noexcept override {
        if (flags & TSF_DELETE_RECYCLE_IF_POSSIBLE)
            return S_OK;
        refused++;
        return E_ABORT;
    }
    HRESULT __stdcall StartOperations() noexcept override { return S_OK; }
    HRESULT __stdcall FinishOperations(HRESULT) noexcept override { return S_OK; }
    HRESULT __stdcall PreRenameItem(DWORD, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostRenameItem(DWORD, IShellItem*, LPCWSTR, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PreMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PreCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PostDeleteItem(DWORD, IShellItem*, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PreNewItem(DWORD, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostNewItem(DWORD, IShellItem*, LPCWSTR, LPCWSTR, DWORD, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall UpdateProgress(UINT, UINT) noexcept override { return S_OK; }
    HRESULT __stdcall ResetTimer() noexcept override { return S_OK; }
    HRESULT __stdcall PauseTimer() noexcept override { return S_OK; }
    HRESULT __stdcall ResumeTimer() noexcept override { return S_OK; }
};

// Roda na thread de uma ação do shell. Falso: nada (ou nem tudo) foi para a Lixeira.
static bool Recycle(const std::vector<std::wstring>& files) {
    if (!FitsInBin(files))
        return false;
    com_ptr<IFileOperation> op;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(op.put()))))
        return false;
    // Sem FOF_NOCONFIRMATION: nenhuma pergunta de apagar de vez é respondida sozinha.
    op->SetOperationFlags(FOF_ALLOWUNDO | FOFX_RECYCLEONDELETE | FOFX_ADDUNDORECORD | FOF_WANTNUKEWARNING | FOFX_EARLYFAILURE);
    auto sink = winrt::make_self<OnlyRecycle>();
    for (auto& p : files) {
        com_ptr<IShellItem> item;
        if (FAILED(SHCreateItemFromParsingName(p.c_str(), nullptr, IID_PPV_ARGS(item.put()))) || FAILED(op->DeleteItem(item.get(), sink.get())))
            return false;  // tudo ou nada
    }
    const HRESULT hr = op->PerformOperations();
    BOOL aborted = FALSE;
    op->GetAnyOperationsAborted(&aborted);
    // Interrompido pela própria pessoa não precisa de aviso.
    return !sink->refused && (SUCCEEDED(hr) || aborted);
}

static bool IsFolder(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

// O programa que recebe os arquivos. Interpretadores ficam de fora: soltar um roteiro neles
// o executaria.
static std::wstring ProgramFor(const App& a) {
    std::wstring p = !a.target.empty() ? a.target : a.parse, low = Lower(p);
    if (!low.ends_with(L".exe") || !PathFileExistsW(p.c_str()) && IconFile(p).empty())
        return L"";
    const std::wstring name = Lower(PathFindFileNameW(p.c_str()));
    for (PCWSTR x : {L"cmd.exe", L"powershell.exe", L"pwsh.exe", L"wscript.exe", L"cscript.exe", L"mshta.exe", L"rundll32.exe", L"regsvr32.exe",
                     L"msiexec.exe", L"conhost.exe", L"wsl.exe", L"bash.exe", L"explorer.exe", L"python.exe", L"pythonw.exe", L"py.exe",
                     L"node.exe", L"java.exe", L"javaw.exe"})
        if (name == x)
            return L"";
    std::wstring native = IconFile(p);
    return native.empty() ? p : native;
}

static std::wstring Quoted(const std::wstring& p) { return L"\"" + p + (p.ends_with(L"\\") ? L"\\" : L"") + L"\""; }

// Um app da Loja só abre os tipos que declarou.
static bool PackagedHandles(const std::wstring& aumid, const std::wstring& ext) {
    com_ptr<IEnumAssocHandlers> all;
    if (FAILED(SHAssocEnumHandlers(ext.c_str(), ASSOC_FILTER_NONE, all.put())))
        return false;
    com_ptr<IAssocHandler> h;
    ULONG got = 0;
    while (all->Next(1, h.put(), &got) == S_OK) {
        if (auto id = h.try_as<IObjectWithAppUserModelID>()) {
            PWSTR s = nullptr;
            bool same = SUCCEEDED(id->GetAppID(&s)) && s && !_wcsicmp(s, aumid.c_str());
            CoTaskMemFree(s);
            if (same)
                return true;
        }
        h = nullptr;
    }
    return false;
}

static void ActivateFiles(const std::wstring& aumid, const std::vector<std::wstring>& files) {
    ShellJob([aumid, files] {
        std::vector<PIDLIST_ABSOLUTE> ids;
        for (auto& f : files)
            if (PIDLIST_ABSOLUTE id = nullptr; SUCCEEDED(SHParseDisplayName(f.c_str(), nullptr, &id, 0, nullptr)))
                ids.push_back(id);
        com_ptr<IShellItemArray> items;
        com_ptr<IApplicationActivationManager> mgr;
        if (!ids.empty() && SUCCEEDED(SHCreateShellItemArrayFromIDLists((UINT)ids.size(), (PCIDLIST_ABSOLUTE_ARRAY)ids.data(), items.put())) &&
            SUCCEEDED(CoCreateInstance(CLSID_ApplicationActivationManager, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(mgr.put())))) {
            CoAllowSetForegroundWindow(mgr.get(), nullptr);
            DWORD pid = 0;
            if (HRESULT hr = mgr->ActivateForFile(aumid.c_str(), items.get(), L"open", &pid); FAILED(hr))
                Wh_Log(L"ActivateForFile: %08X", (int)hr);
        }
        for (auto id : ids)
            CoTaskMemFree(id);
    });
}

static bool IsPackaged(const App& a) { return a.aumid.find(L'!') != std::wstring::npos && a.target.empty(); }

// Dá para abrir estes arquivos neste app?
static bool CanOpenWith(const App& a, const std::vector<std::wstring>& files) {
    if (files.empty() || files.size() > 32)
        return false;
    size_t folders = 0, chars = 0;
    for (auto& f : files) {
        folders += IsFolder(f);
        chars += f.size() + 3;
    }
    if (a.key == L"microsoft.windows.explorer")  // pastas, ou um arquivo para mostrar onde está
        return files.size() == 1 || (folders == files.size() && folders <= 5);
    if (IsPackaged(a)) {
        std::set<std::wstring> types;
        for (auto& f : files) {
            const std::wstring ext = Lower(PathFindExtensionW(f.c_str()));
            if (ext.empty() || IsFolder(f))
                return false;
            types.insert(ext);
        }
        return std::all_of(types.begin(), types.end(), [&](const std::wstring& t) { return AppHandles(a.aumid, t); });
    }
    return chars < 30000 && !ProgramFor(a).empty();
}

static void OpenDropped(const App& a, const std::vector<std::wstring>& files) {
    CountUse(a.key);
    if (a.key == L"microsoft.windows.explorer") {
        for (auto& f : files)
            if (IsFolder(f))
                Open(f);
            else
                Open(L"explorer.exe", (L"/select," + Quoted(f)).c_str());
        return;
    }
    if (IsPackaged(a))
        return AppActivate(a.aumid, files);
    std::wstring args;
    for (auto& f : files)
        args += (args.empty() ? L"" : L" ") + Quoted(f);
    Open(ProgramFor(a), args.c_str());
}

// O que soltar aqui faria. `effect` fica DROPEFFECT_NONE quando nada.
enum class DropDo { None, Open, Trash };
struct DropPlan {
    DropDo what = DropDo::None;
    DWORD effect = DROPEFFECT_NONE;
    std::wstring hint;
};

// A Lixeira de cada disco destes arquivos guarda o que recebe? (O tamanho é contado depois,
// fora da interface.)
static bool BinKeeps(const std::vector<std::wstring>& files) {
    std::set<wchar_t> seen;
    return std::all_of(files.begin(), files.end(), [&](const std::wstring& f) {
        return CanRecycle(f) && (!seen.insert((wchar_t)towupper(f[0])).second || !BinOf(f).nuke);
    });
}

static DropPlan PlanDrop(const DockItem* it, DWORD allowed) {
    DropPlan p;
    if (!it || g_drop.files.empty())
        return p;
    if (it->kind == Kind::Trash) {
        // A origem precisa permitir mover: senão o arquivo não é da pessoa para tirar de lá.
        if (!g_drop.recyclable)
            g_drop.recyclable = BinKeeps(g_drop.files);
        if (!(allowed & DROPEFFECT_MOVE) || !*g_drop.recyclable) {
            p.hint = Tr(L"Não dá para mandar isto para a Lixeira", L"This cannot go to the Recycle Bin");
            return p;
        }
        return {DropDo::Trash, DROPEFFECT_MOVE, Tr(L"Mover para a Lixeira", L"Move to Recycle Bin")};
    }
    if (it->kind != Kind::App || !it->app)
        return p;
    const DWORD effect = allowed & DROPEFFECT_LINK ? DROPEFFECT_LINK : allowed & DROPEFFECT_COPY ? DROPEFFECT_COPY : DROPEFFECT_NONE;
    auto c = g_drop.can.find(it->key);
    if (c == g_drop.can.end())
        c = g_drop.can.emplace(it->key, CanOpenWith(*it->app, g_drop.files)).first;
    if (!effect || !c->second) {
        p.hint = it->app->name + Tr(L" não abre isto", L" cannot open this");
        return p;
    }
    return {DropDo::Open, effect, Tr(L"Abrir com ", L"Open with ") + it->app->name};
}

// Acompanha o arraste: amplia o ícone sob o mouse e diz o que soltar faria.
static DropPlan DropOver(POINTL pt, DWORD allowed) {
    D.mouseX = (float)(pt.x - D.at.mon.left);
    DockLayout();
    ItemPtr it = D.hot >= 0 && D.hot < (int)D.items.size() ? D.items[D.hot] : nullptr;
    DropPlan p = PlanDrop(it.get(), allowed);
    g_drop.hint = p.hint;
    PaintTip();
    return p;
}

static void DropEnter(std::vector<std::wstring> files) {
    DockDragCancel();
    PeekClose();
    g_drop = {};
    g_drop.files = std::move(files);
    D.inside = true;
    UpdateDockVisibility();
}

static void DropLeave() {
    g_drop = {};
    D.inside = false;
    D.tipFor = -1;
    UpdateDockVisibility();
    DockLayout();
}

// Devolve o efeito que o programa de origem deve ver.
static DWORD DropHere(POINTL pt, DWORD allowed) {
    DropPlan p = DropOver(pt, allowed);
    ItemPtr it = D.hot >= 0 && D.hot < (int)D.items.size() ? D.items[D.hot] : nullptr;
    const std::vector<std::wstring> files = g_drop.files;
    DropLeave();
    if (p.what == DropDo::Open) {
        Bounce(*it);
        OpenDropped(*it->app, files);
        return p.effect;
    }
    if (p.what == DropDo::Trash)
        FilesToBin(files);
    // Na Lixeira, quem tira o arquivo somos nós: a origem não apaga nada.
    return DROPEFFECT_NONE;
}

struct DockDropTarget : winrt::implements<DockDropTarget, IDropTarget> {
    com_ptr<IDropTargetHelper> image;  // a miniatura que o Windows desenha junto do mouse
    DockDropTarget() { CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(image.put())); }

    HRESULT __stdcall DragEnter(IDataObject* d, DWORD, POINTL pt, DWORD* effect) noexcept override {
        try {
            const DWORD allowed = *effect;
            *effect = DROPEFFECT_NONE;
            if (auto files = DroppedFiles(d); !files.empty()) {  // texto ou imagem soltos não são conosco
                DropEnter(std::move(files));
                *effect = DropOver(pt, allowed).effect;
            }
            if (image) {
                POINT p{pt.x, pt.y};
                image->DragEnter(D.hit, d, &p, *effect);
            }
        } catch (...) {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT __stdcall DragOver(DWORD, POINTL pt, DWORD* effect) noexcept override {
        try {
            *effect = g_drop.files.empty() ? DROPEFFECT_NONE : DropOver(pt, *effect).effect;
            if (image) {
                POINT p{pt.x, pt.y};
                image->DragOver(&p, *effect);
            }
        } catch (...) {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT __stdcall DragLeave() noexcept override {
        try {
            if (image)
                image->DragLeave();
            if (!g_drop.files.empty())
                DropLeave();
        } catch (...) {
        }
        return S_OK;
    }
    HRESULT __stdcall Drop(IDataObject* d, DWORD, POINTL pt, DWORD* effect) noexcept override {
        try {
            if (image) {
                POINT p{pt.x, pt.y};
                image->Drop(d, &p, *effect);
            }
            g_at = D.at;  // um aviso sobre o que foi solto abre na tela do Dock
            *effect = g_drop.files.empty() ? DROPEFFECT_NONE : DropHere(pt, *effect);
        } catch (...) {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
};

static LRESULT DockProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    // O ponto da mensagem, na tela.
    auto at = [&] {
        POINT p{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
        ClientToScreen(h, &p);
        return p;
    };
    // Encontra o item sob o cursor. Os cliques também passam por aqui, porque o Windows
    // pode avisar que o mouse saiu (quando uma janela abre ou se minimiza) sem ele se mover.
    auto locate = [&](POINT p) {
        TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
        TrackMouseEvent(&t);
        D.mouseX = (float)(p.x - D.at.mon.left);
        if (!D.inside) {
            D.inside = true;
            UpdateDockVisibility();
        }
        DockLayout();
    };
    if (m == WM_LBUTTONDOWN || m == WM_LBUTTONUP || m == WM_RBUTTONUP || m == WM_MBUTTONUP)
        g_at = D.at;  // o que o Dock abrir aparece na tela dele
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            const POINT p = at();
            if (g_drag.item && !(w & MK_LBUTTON))  // a soltura se perdeu
                DockDragCancel();
            if (!g_drag.on)
                locate(p);
            if (g_drag.item)
                DockDragMove(p);
            else
                PeekHover();
            return 0;
        }
        case WM_MOUSELEAVE: {
            if (g_drag.on)
                return 0;
            // Uma janela que abre pode causar um aviso falso: o mouse continua sobre o Dock.
            POINT p;
            if (GetCursorPos(&p) && WindowFromPoint(p) == h) {
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                return 0;
            }
            D.inside = false;
            PeekLeave();
            UpdateDockVisibility();
            DockLayout();
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {  // dois cliques seguidos: minimizar e restaurar
            const POINT p = at();
            DockDragCancel();
            locate(p);
            KillTimer(g_ctl, TIMER_PEEK);
            g_peek.wanted.clear();
            if (D.hot >= 0) {
                g_drag.item = D.items[D.hot];
                g_drag.from = p;
                SetCapture(h);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_drag.on) {
                DockDragMove(at());
                DockDropItem();
                return 0;
            }
            const POINT p = at();
            const ItemPtr pressed = g_drag.item;
            const bool here = PtInRect(&D.hitRect, p);
            DockDragEnd(false);
            if (pressed && here && D.hot >= 0 && D.items[D.hot] == pressed)
                DockClick(pressed);
            return 0;
        }
        case WM_CAPTURECHANGED:
            if ((HWND)l != h)
                DockDragCancel();
            return 0;
        case WM_RBUTTONDOWN:
            DockDragCancel();
            return 0;
        case WM_RBUTTONUP:
            if (D.hot >= 0 && !g_drag.item)
                DockMenu(D.items[D.hot]);
            return 0;
        case WM_MBUTTONUP:
            if (D.hot >= 0 && D.items[D.hot]->app) {
                CountUse(D.items[D.hot]->app->key);
                Open(D.items[D.hot]->app->parse);
            }
            return 0;
        case WM_APP_APPBAR:
            return 0;
        case WM_DPICHANGED:
            DpiChanged(D.at, w);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
