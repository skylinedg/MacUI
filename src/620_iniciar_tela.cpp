////////////////////////////////////////////////////////////////////////////////
// Interface do Iniciar

static void SizeSpot() {
    if (!N.p.Open() || !N.spot)
        return;
    size_t n = N.q.s.empty() ? 0 : std::min<size_t>(Results().size(), 9);
    float h = 58 + (n ? n * 46.f + 17 : 0);
    if (h != N.p.h)
        N.p.Place(kSpotW, h, N.p.x, N.p.y);
}

// O menu tem a altura do conteúdo, até o espaço livre acima do Dock.
// Linhas necessárias para `n` itens, com `per` em cada uma.
static int LinesFor(size_t n, int per) { return ((int)n + per - 1) / per; }

static float StartHeight(float& below) {
    const Screen at = N.p.Open() ? N.p.at : g_at;
    float mh = (at.mon.bottom - at.mon.top) / at.scale, above = (BarOn(at) ? S.barHeight : 0) + 10.f;
    below = S.dock && SameScreen(at, D.at) ? (DockHeight() + DockMargin()) / at.scale + 12 : 14;
    float h = 104 + LinesFor(N.pins.size(), 6) * kCellH + 16 + 58;
    if (!N.recent.empty())
        h += 32 + LinesFor(N.recent.size(), 2) * 50.f;
    return ceilf(std::min(std::clamp(h, kStartMin, kStartMax), mh - below - above));
}

static void SizeStart() {
    if (!N.p.Open() || N.spot || N.all)
        return;
    float below, h = StartHeight(below);
    if (h != N.p.h)
        N.p.Place(kStartW, h, N.p.x, N.p.at.mon.bottom - (int)((below + h) * N.p.at.scale));
}

static void AppMenu(AppPtr a) {
    bool pinned = std::find(N.pins.begin(), N.pins.end(), a) != N.pins.end();
    bool dock = false;
    for (auto& i : D.items)
        dock |= i->key == a->key && i->pinned;
    Menu m{{Tr(L"Abrir", L"Open"), L"", [a] { LaunchApp(a); }},
           {Tr(L"Executar como Administrador", L"Run as Administrator"), L"", [a] { LaunchApp(a, L"runas"); }},
           {},
           {Tr(L"Manter no Iniciar", L"Keep in Start"), L"", [a, pinned] {
                if (pinned)
                    std::erase(N.pins, a);
                else
                    N.pins.push_back(a);
                StorePins();
                SizeStart();
                N.p.Paint();
            }, true, pinned},
           {Tr(L"Manter no Dock", L"Keep in Dock"), L"", [a, dock] { PinToDock(a->key, !dock); }, S.dock, dock}};
    if (pinned && !N.all && N.pins.front() != a)
        m.push_back({Tr(L"Mover para o Início", L"Move to Front"), L"", [a] {
                         std::erase(N.pins, a);
                         N.pins.insert(N.pins.begin(), a);
                         StorePins();
                         N.p.Paint();
                     }});
    m.push_back({});
    m.push_back({Tr(L"Desinstalar…", L"Uninstall…"), L"", [] { Launch(L"ms-settings:appsfeatures"); }});
    POINT pt;
    GetCursorPos(&pt);
    OpenPopup(m, pt.x, pt.y, 2000, false);
}

////////////////////////////////////////////////////////////////////////////////
// Ações sobre um arquivo

static BOOL CALLBACK AnyVisible(HWND h, LPARAM found) {
    if (!IsWindowVisible(h))
        return TRUE;
    *(bool*)found = true;
    return FALSE;
}

// Várias ações do shell (compactar, propriedades, mover) continuam depois da
// chamada: a thread fica até ninguém mais precisar dela.
static void ShellJob(std::function<void()> job) {
    std::thread([job] {
        if (FAILED(OleInitialize(nullptr)))
            return;
        long refs = 0;
        {
            com_ptr<IUnknown> ref;
            if (SUCCEEDED(SHCreateThreadRef(&refs, ref.put())))
                SHSetThreadRef(ref.get());
            job();
            SHSetThreadRef(nullptr);
        }
        auto open = [] {
            bool any = false;
            EnumThreadWindows(GetCurrentThreadId(), AnyVisible, (LPARAM)&any);
            return any;
        };
        ULONGLONG settle = GetTickCount64() + 2000;  // tempo para a janela aparecer
        while (refs > 0 || GetTickCount64() < settle || open()) {
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 200, QS_ALLINPUT);
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
        OleUninitialize();
    }).detach();
}

static HGLOBAL GlobalCopy(const void* data, size_t bytes) {
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (g) {
        memcpy(GlobalLock(g), data, bytes);
        GlobalUnlock(g);
    }
    return g;
}

static void SetClipboard(std::initializer_list<std::pair<UINT, HGLOBAL>> formats) {
    bool open = false;
    for (int i = 0; i < 10 && !(open = OpenClipboard(g_ctl)); i++)
        Sleep(20);  // outro programa pode estar usando
    if (open)
        EmptyClipboard();
    for (auto& [format, data] : formats)
        if (!open || !SetClipboardData(format, data))
            GlobalFree(data);
    if (open)
        CloseClipboard();
}

// Do jeito que o Explorador faz: a lista de arquivos e a intenção de copiar ou mover.
static void CopyFileToClipboard(const std::wstring& path, bool cut) {
    std::vector<BYTE> drop(sizeof(DROPFILES) + (path.size() + 2) * sizeof(WCHAR));
    auto* d = (DROPFILES*)drop.data();
    d->pFiles = sizeof(DROPFILES);
    d->fWide = TRUE;
    memcpy(d + 1, path.c_str(), path.size() * sizeof(WCHAR));
    DWORD effect = cut ? DROPEFFECT_MOVE : DROPEFFECT_COPY | DROPEFFECT_LINK;
    SetClipboard({{CF_HDROP, GlobalCopy(drop.data(), drop.size())}, {RegisterClipboardFormatW(CFSTR_PREFERREDDROPEFFECT), GlobalCopy(&effect, sizeof effect)}});
}

static void CopyTextToClipboard(const std::wstring& text) {
    SetClipboard({{CF_UNICODETEXT, GlobalCopy(text.c_str(), (text.size() + 1) * sizeof(WCHAR))}});
}

static void CopyPathToClipboard(const std::wstring& path) { CopyTextToClipboard(L"\"" + path + L"\""); }

static com_ptr<IShellItem> ItemOf(const std::wstring& path) {
    com_ptr<IShellItem> it;
    SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(it.put()));
    return it;
}

// A mesma "Pasta compactada" do menu Enviar para: cria o .zip ao lado do arquivo.
static void CompressFile(const std::wstring& path) {
    ShellJob([path] {
        static const CLSID zipFolder = {0x888DCA60, 0xFC0A, 0x11CF, {0x8F, 0x0F, 0x00, 0xC0, 0x4F, 0xD7, 0xD0, 0x62}};
        auto item = ItemOf(path);
        com_ptr<IDataObject> data;
        com_ptr<IDropTarget> zip;
        if (!item || FAILED(item->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(data.put()))) ||
            FAILED(CoCreateInstance(zipFolder, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(zip.put()))))
            return;
        DWORD effect = DROPEFFECT_COPY;
        if (SUCCEEDED(zip->DragEnter(data.get(), MK_LBUTTON, {}, &effect))) {
            effect = DROPEFFECT_COPY;
            zip->Drop(data.get(), MK_LBUTTON, {}, &effect);
        }
    });
}

static void RecycleFile(const std::wstring& path) {
    ShellJob([path] {
        com_ptr<IFileOperation> op;
        auto item = ItemOf(path);
        if (!item || FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(op.put()))))
            return;
        // Avisa antes se o arquivo não couber na Lixeira e fosse apagado de vez.
        op->SetOperationFlags(FOFX_RECYCLEONDELETE | FOF_ALLOWUNDO | FOF_WANTNUKEWARNING);
        if (SUCCEEDED(op->DeleteItem(item.get(), nullptr)))
            op->PerformOperations();
    });
}

// A tela de compartilhamento do Windows, a mesma do Explorador.
static void ShareFile(const std::wstring& path) {
    namespace dt = winrt::Windows::ApplicationModel::DataTransfer;
    static HWND owner;
    static dt::DataTransferManager manager{nullptr};
    static winrt::event_token token;
    try {
        if (owner) {
            manager.DataRequested(token);
            DestroyWindow(owner);
        }
        // A tela se abre sobre uma janela nossa; esta fica invisível no centro.
        owner = CreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", L"", WS_POPUP, (g_at.mon.left + g_at.mon.right) / 2, (g_at.mon.top + g_at.mon.bottom) / 2, 1, 1, nullptr, nullptr, g_inst, nullptr);
        ShowWindow(owner, SW_SHOW);
        SetForegroundWindow(owner);
        auto interop = winrt::get_activation_factory<dt::DataTransferManager, IShareInterop>();
        manager = nullptr;
        winrt::check_hresult(interop->GetForWindow(owner, winrt::guid_of<dt::IDataTransferManager>(), winrt::put_abi(manager)));
        token = manager.DataRequested([path](auto&&, dt::DataRequestedEventArgs const& args) {
            auto request = args.Request();
            request.Data().Properties().Title(PathFindFileNameW(path.c_str()));
            auto deferral = request.GetDeferral();
            winrt::Windows::Storage::StorageFile::GetFileFromPathAsync(path).Completed([request, deferral](auto&& op, auto status) {
                try {
                    if (status == winrt::Windows::Foundation::AsyncStatus::Completed) {
                        auto items = winrt::single_threaded_vector<winrt::Windows::Storage::IStorageItem>();
                        items.Append(op.GetResults());
                        request.Data().SetStorageItems(items);
                    } else {
                        request.FailWithDisplayText(Tr(L"Não foi possível abrir o arquivo.", L"The file could not be opened."));
                    }
                } catch (...) {
                }
                deferral.Complete();
            });
        });
        winrt::check_hresult(interop->ShowShareUIForWindow(owner));
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Compartilhar falhou: %08x", (unsigned)e.code());
    }
}

// O menu de contexto de um arquivo; `link` é o atalho em Recentes, se houver.
static void FileMenu(const std::wstring& path, const std::wstring& link) {
    auto close = [](std::function<void()> f) {
        return [f] {
            CloseStart();
            f();
        };
    };
    Menu m{{Tr(L"Abrir", L"Open"), L"", [path] { Launch(path); }},
           {Tr(L"Abrir Com…", L"Open With…"), L"", close([path] {
                ShellJob([path] {
                    OPENASINFO info{path.c_str(), nullptr, OAIF_EXEC | OAIF_ALLOW_REGISTRATION};
                    SHOpenWithDialog(nullptr, &info);
                });
            })},
           {},
           {Tr(L"Copiar", L"Copy"), L"", close([path] { CopyFileToClipboard(path, false); })},
           {Tr(L"Recortar", L"Cut"), L"", close([path] { CopyFileToClipboard(path, true); })},
           {Tr(L"Copiar como Caminho", L"Copy as Path"), L"", close([path] { CopyPathToClipboard(path); })},
           {},
           {Tr(L"Compartilhar…", L"Share…"), L"", close([path] { ShareFile(path); })},
           {Tr(L"Compactar em ZIP", L"Compress to ZIP"), L"", close([path] { CompressFile(path); }), !std::wstring_view(PathFindExtensionW(path.c_str())).ends_with(L".zip")},
           {},
           {Tr(L"Mostrar no Explorador", L"Show in File Explorer"), L"", close([path] { Open(L"explorer.exe", (L"/select,\"" + path + L"\"").c_str()); })},
           {Tr(L"Propriedades", L"Properties"), L"", close([path] { ShellJob([path] { SHObjectProperties(nullptr, SHOP_FILEPATH, path.c_str(), nullptr); }); })},
           {}};
    if (!link.empty())
        m.push_back({Tr(L"Remover dos Recentes", L"Remove from Recent"), L"", [link] {
                         DeleteFileW(link.c_str());
                         std::erase_if(N.recent, [&](const Recent& r) { return r.link == link; });
                         SizeStart();
                         N.p.Paint();
                     }});
    m.push_back({Tr(L"Mover para a Lixeira", L"Move to Recycle Bin"), L"", close([path] { RecycleFile(path); })});
    POINT pt;
    GetCursorPos(&pt);
    OpenPopup(m, pt.x, pt.y, 2002, false);
}

static void AppCell(Canvas& c, const AppPtr& a, float x, float y, bool sel) {
    Panel& p = N.p;
    Rect r{x + 3, y + 1, x + kCell - 3, y + kCellH - 3};
    if (sel)
        c.Plate(r, 13, p.Down(r) ? T.off : T.hover, true);
    else
        p.Light(r, 13, true);
    float t = 56, tx = x + (kCell - t) / 2;
    AppTile(c, a, {tx, y + 8, tx + t, y + 8 + t});
    c.Center(a->name, {x + 7, y + 67, x + kCell - 7, y + 88}, 12, T.text);
    p.Add(r, [a] { LaunchApp(a); }, {}, [a] { AppMenu(a); });
}

static void HitRow(Canvas& c, const Hit& h, Rect r, bool sel) {
    Panel& p = N.p;
    if (sel)
        c.Fill(r, 11, C(AccentColor()));
    else
        p.Light(r, 11);
    auto col = sel ? OnAccent() : T.text;
    Rect ic{r.left + 9, r.top + 6, r.left + 41, r.bottom - 6};
    if (h.app)
        AppTile(c, h.app, ic);
    else if (h.icon)
        DrawBitmap(c, *h.icon, {ic.left + 2, ic.top + 2, ic.right - 2, ic.bottom - 2});
    else if (h.glyph) {
        if (!g_hc.on)  // com contraste, só o desenho
            c.Fill({ic.left + 1, ic.top + 1, ic.right - 1, ic.bottom - 1}, 7.5f, !h.copy.empty() ? C(0xFF9500) : h.kind == L"Web" ? C(0x34C759) : C(0x8E8E93));
        c.Icon(h.glyph, ic, 15.5f, g_hc.on ? col : C(0xFFFFFF));
    }
    c.Text(h.title, {r.left + 52, r.top, r.right - 82, r.bottom - 1}, 14, col, 500);
    c.Right(h.kind, {r.left, r.top, r.right - 14, r.bottom - 1}, 12, sel ? OnAccent(.8f) : T.dim);
    std::function<void()> context;
    DWORD at = h.app || h.kind == L"Web" ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(h.target.c_str());
    if (h.app)
        context = [a = h.app] { AppMenu(a); };
    else if (at != INVALID_FILE_ATTRIBUTES && !(at & FILE_ATTRIBUTE_DIRECTORY))
        context = [path = h.target] { FileMenu(path, L""); };
    p.Add(r, [h] { OpenHit(h); }, {}, context);
}

static void PowerMenu(float x, float y) {
    OpenPopup({{Tr(L"Bloquear", L"Lock"), L"Win+L", [] { CloseStart(); LockWorkStation(); }},
               {Tr(L"Repouso", L"Sleep"), L"", [] { CloseStart(); Suspend(); }},
               {},
               {Tr(L"Reiniciar…", L"Restart…"), L"", [] { ConfirmPower(true); }},
               {Tr(L"Desligar…", L"Shut Down…"), L"", [] { ConfirmPower(false); }},
               {},
               {Tr(L"Encerrar Sessão…", L"Sign Out…"), L"", ConfirmSignOut}},
              N.p.x + (int)(x * N.p.at.scale), N.p.y + (int)(y * N.p.at.scale), 2001, true);
}

static void Header(Canvas& c, float y, PCWSTR text) {
    c.Text(text, {30, y, 400, y + 26}, 13.5f, T.text, 700);
}

// A lista do Iniciar, como está na tela agora: os fixados e recentes, todos os apps ou o que a
// busca achou. Desenha o que cruzar a faixa entre `from` e `to` e devolve a altura total.
static float PaintList(Canvas& c, float W, float top, float x0, bool searching, float from, float to) {
    Panel& p = N.p;
    float y = top - N.scroll;
    auto visible = [&](float a, float b) { return b > from && a < to; };
    if (searching) {
        auto v = Results();
        PCWSTR group = nullptr;
        for (size_t i = 0; i < v.size(); i++) {
            PCWSTR g = v[i].group ? v[i].group : i == 0 && v[i].kind != L"Web" ? Tr(L"Melhor Resultado", L"Top Hit") : i < N.hits.size() ? Tr(L"Apps e Ajustes", L"Apps & Settings") : v[i].kind == L"Web" ? L"Web" : Tr(L"Arquivos", L"Files");
            if (!group || wcscmp(g, group)) {
                c.Text(g, {30, y + 4, W, y + 28}, 12, T.dim, 600);
                y += 30;
                group = g;
            }
            HitRow(c, v[i], {20, y, W - 20, y + 44}, (int)i == N.sel);
            y += 46;
        }
    } else if (N.all) {
        std::wstring letter;
        int col = 0;
        for (size_t i = 0; i < N.apps.size(); i++) {
            auto& a = N.apps[i];
            WCHAR ch = a->find.empty() ? L'#' : a->find[0];
            std::wstring l = IsCharAlphaW(ch) ? std::wstring(1, ch) : L"#";
            CharUpperBuffW(l.data(), 1);
            if (l != letter) {
                if (col)
                    y += kCellH;
                col = 0;
                letter = l;
                if (visible(y, y + 30)) {
                    c.Text(l, {30, y + 3, 80, y + 27}, 13, T.dim, 700);
                    c.HLine(50, W - 28, y + 15, T.line);
                }
                y += 30;
            } else if (col == 6) {
                y += kCellH;
                col = 0;
            }
            if (visible(y, y + kCellH))
                AppCell(c, a, x0 + col * kCell, y, (int)i == N.sel);
            if ((int)i == N.sel)
                N.selY = y + N.scroll - top;
            col++;
        }
        y += kCellH;
    } else {
        for (size_t i = 0; i < N.pins.size(); i++) {
            int row = (int)i / 6;
            float cy = y + row * kCellH;
            if (visible(cy, cy + kCellH))
                AppCell(c, N.pins[i], x0 + i % 6 * kCell, cy, (int)i == N.sel);
            if ((int)i == N.sel)
                N.selY = cy + N.scroll - top;
        }
        y += LinesFor(N.pins.size(), 6) * kCellH + 8;
        if (!N.recent.empty()) {
            Header(c, y, Tr(L"Recentes", L"Recent"));
            y += 32;
            for (size_t i = 0; i < N.recent.size(); i++) {
                auto& f = N.recent[i];
                float half = (W - 48) / 2;
                int column = (int)i % 2, row = (int)i / 2;
                Rect r{24 + column * half, y + row * 50.f, 24 + (column + 1) * half - 4, y + row * 50.f + 47};
                p.Light(r, 11);
                if (f.icon)
                    DrawBitmap(c, *f.icon, {r.left + 10, r.top + 8, r.left + 41, r.top + 39});
                c.Text(f.name, {r.left + 51, r.top + 6, r.right - 8, r.top + 25}, 13, T.text, 500);
                c.Text(f.when, {r.left + 51, r.top + 23, r.right - 8, r.top + 41}, 11.5f, T.dim);
                p.Add(r, [path = f.path] { Launch(path); }, {}, [path = f.path, link = f.link] { FileMenu(path, link); });
            }
            y += LinesFor(N.recent.size(), 2) * 50.f;
        }
        y += 8;
    }
    return y + N.scroll - top;
}

static void PaintStart(Canvas& c) {
    Panel& p = N.p;
    const float W = p.w, H = p.h;
    bool searching = !N.q.s.empty();
    if (N.spot) {
        c.Icon(L"\uE721", {14, 0, 50, 57}, 20, T.dim);
        N.q.Draw(c, {56, 0, W - 20, 57}, 21, Tr(L"Buscar", L"Search"), true, T.text, T.dim, &p.caretAt);
        if (searching) {
            c.HLine(0, W, 58, T.line);
            auto v = Results();
            float y = 67;
            for (size_t i = 0; i < v.size() && i < 9; i++, y += 46)
                HitRow(c, v[i], {9, y, W - 9, y + 44}, (int)i == N.sel);
        }
        return;
    }
    // Campo de busca
    Rect box{22, 20, W - 22, 58};
    c.Plate(box, 11, T.dark ? C(0xFFFFFF, .10f) : C(0xFFFFFF, .72f));
    c.Stroke({box.left + .5f, box.top + .5f, box.right - .5f, box.bottom - .5f}, 10.5f, searching ? C(AccentColor(), .75f) : T.line, searching ? 1.6f : 1);
    c.Icon(L"\uE721", {box.left + 6, box.top, box.left + 38, box.bottom}, 14.5f, T.dim);
    N.q.Draw(c, {box.left + 40, box.top, box.right - 40, box.bottom - 1}, 14.5f, Tr(L"Buscar apps, ajustes e arquivos", L"Search apps, settings and files"), true, T.text, T.dim,
             &p.caretAt);
    if (searching) {
        Rect x{box.right - 32, box.top + 7, box.right - 8, box.top + 31};
        c.Dot((x.left + x.right) / 2, (x.top + x.bottom) / 2, 8.5f, T.dim);
        c.Icon(L"\uE711", x, 8, Ground(T.dark ? C(0x22252C) : C(0xFFFFFF)));
        p.Add(x, [] { N.q.Set(L""); Search(); N.p.Paint(); });
    }
    const float foot = H - 58, x0 = (W - kCell * 6) / 2;
    float top = 70;
    // Título fixo acima da área rolável
    if (!searching) {
        Header(c, 72, N.all ? Tr(L"Todos os Apps", L"All Apps") : Tr(L"Fixados", L"Pinned"));
        std::wstring t = N.all ? Tr(L"Fixados", L"Pinned") : Tr(L"Todos os Apps", L"All Apps");
        float tw = TextWidth(t, 12.5f, 500) + 34;
        Rect b{W - 24 - tw, 72, W - 24, 98};
        c.Plate(b, 8, p.Hover(b) ? T.tileHot : T.off, p.Hover(b));
        if (N.all)
            c.Icon(L"\uE76B", {b.left + 5, b.top, b.left + 21, b.bottom}, 9.5f, T.text);
        else
            c.Icon(L"\uE76C", {b.right - 21, b.top, b.right - 5, b.bottom}, 9.5f, T.text);
        c.Text(t, {b.left + (N.all ? 23 : 11), b.top, b.right, b.bottom - 1}, 12.5f, T.text, 500);
        p.Add(b, [] { N.all = !N.all; N.scroll = N.target = 0; N.sel = -1; SizeStart(); N.p.Paint(); });
        top = 104;
    }
    // Área rolável
    p.Roll({0, top, W, foot}, N.scroll, N.limit, [W, top, x0, searching](Canvas& c, float from, float to) { return PaintList(c, W, top, x0, searching, from, to); });
    // Rodapé
    c.HLine(0, W, foot, T.line);
    float nw = std::min(TextWidth(N.user, 13.5f, 500), 260.f);
    Rect u{18, foot + 9, 18 + 48 + nw + 12, H - 9};
    p.Light(u, 11);
    Rect face{u.left + 6, foot + 14, u.left + 36, foot + 44};
    if (N.face)
        c.Clip(face, 15, [&] { DrawBitmap(c, *N.face, face, true); });
    else
        RoundIcon(c, face.left + 15, face.top + 15, 15, L"\uE77B", false);
    c.Text(N.user, {face.right + 10, foot, u.right, H - 1}, 13.5f, T.text, 500);
    p.Add(u, [] {
        OpenPopup({{Tr(L"Ajustes da Conta…", L"Account Settings…"), L"", [] { Launch(L"ms-settings:yourinfo"); }}, {}, {Tr(L"Bloquear", L"Lock"), L"Win+L", [] { CloseStart(); LockWorkStation(); }}, {Tr(L"Encerrar Sessão…", L"Sign Out…"), L"", ConfirmSignOut}},
                  N.p.x + (int)(110 * N.p.at.scale), N.p.y + (int)((N.p.h - 52) * N.p.at.scale), 2003, true);
    });
    const struct {
        PCWSTR glyph;
        void (*act)();
    } btn[] = {{L"\uE8B7", [] { Launch(L"shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}"); }}, {L"\uE713", [] { Launch(L"ms-settings:"); }}, {L"\uE7E8", [] { PowerMenu(N.p.w - 40, N.p.h - 52); }}};
    for (int i = 0; i < 3; i++) {
        Rect r{W - 138 + i * 40.f, foot + 11, W - 102 + i * 40.f, H - 11};
        p.Light(r, 10);
        c.Icon(btn[i].glyph, r, 16.5f, T.text);
        p.Add(r, btn[i].act);
    }
}

// Um quadro da rolagem do Iniciar. Devolve se ela continua.
static bool StartScrollFrame() {
    N.target = std::clamp(N.target, 0.f, N.limit);  // a lista pode ter encolhido
    if (!N.p.Open() || N.scroll == N.target)
        return false;
    double now = Millis();
    float dt = (float)std::clamp((now - N.scrolledAt) / 1000, 0., .05);
    N.scrolledAt = now;
    float next = N.scroll + (N.target - N.scroll) * (1 - expf(-dt * 25));
    // Em pixels inteiros: a folha movida e um desenho novo caem no mesmo lugar.
    next = roundf(next * N.p.at.scale) / N.p.at.scale;
    if (next == N.scroll)
        next += (N.target > N.scroll ? 1 : -1) / N.p.at.scale;
    N.scroll = fabsf(N.target - next) < 1 || (N.target - next) * (N.target - N.scroll) < 0 ? N.target : next;
    N.p.Scrolled();
    return N.scroll != N.target;
}

static void ScrollTo(float v) {
    bool moving = N.scroll != N.target;
    N.target = std::clamp(v, 0.f, N.limit);
    if (!N.p.Open() || N.scroll == N.target)
        return;
    if (ReduceMotion() || !StartFrames()) {
        N.scroll = N.target;
        N.p.Paint();
    } else if (!moving) {
        N.scrolledAt = Millis();
    }
}

static void StartKey(UINT m, WPARAM w) {
    if (m == WM_TIMER) {
        if (w == 1) {  // só a camada do cursor
            N.q.blink = !N.q.blink;
            N.p.Blink(N.q.blink);
            return;
        }
        N.p.Paint();
        return;
    }
    bool searching = !N.q.s.empty();
    int n = searching ? (int)Results().size() : (int)(N.spot ? 0 : N.all ? N.apps.size() : N.pins.size());
    if (m == WM_KEYDOWN) {
        switch (w) {
            case VK_ESCAPE:
                if (P.win.hwnd)
                    return;
                if (searching && !N.spot) {
                    N.q.Set(L"");
                    Search();
                    N.p.Paint();
                } else {
                    RunLater(CloseStart);
                }
                return;
            case VK_RETURN:
                if (P.win.hwnd)
                    return;
                if (searching && N.sel >= 0 && N.sel < n)
                    RunLater([h = Results()[(size_t)N.sel]] { OpenHit(h); });
                else if (!searching && N.sel >= 0 && N.sel < n)
                    RunLater([a = (N.all ? N.apps : N.pins)[(size_t)N.sel]] { LaunchApp(a); });
                return;
            case VK_TAB:
                if (!N.spot && !searching) {
                    N.all = !N.all;
                    N.scroll = N.target = 0;
                    N.sel = -1;
                    N.p.Paint();
                }
                return;
            case VK_PRIOR:
            case VK_NEXT:
                ScrollTo(N.target + (w == VK_NEXT ? 380 : -380));
                return;
            case VK_UP:
            case VK_DOWN:
            case VK_LEFT:
            case VK_RIGHT: {
                bool side = w == VK_LEFT || w == VK_RIGHT;
                if (P.win.hwnd || (searching && side) || !n)
                    break;
                int step = (w == VK_DOWN || w == VK_RIGHT ? 1 : -1) * (side || searching ? 1 : 6);
                N.sel = N.sel < 0 ? 0 : std::clamp(N.sel + step, 0, n - 1);
                N.p.Paint();
                if (!searching) {
                    float view = N.p.h - 58 - 104;
                    if (N.selY < N.target)
                        ScrollTo(N.selY);
                    else if (N.selY + kCellH > N.target + view)
                        ScrollTo(N.selY + kCellH - view);
                }
                return;
            }
        }
    }
    if (m != WM_KEYDOWN && m != WM_CHAR)
        return;
    std::wstring before = N.q.s;
    if (N.q.Key(m, w)) {
        if (N.q.s != before) {
            Search();
            SizeSpot();
        }
        N.p.Paint();
    }
}

// Programas instalados ou removidos depois do logon aparecem na próxima vez que o menu abrir.
// O Windows avisa quando um app é instalado ou removido: atalhos no menu Iniciar (programas) e
// a lista de pacotes do usuário (apps da Store). Com os avisos ligados, abrir o Iniciar só relê
// a lista quando algo mudou ou, por garantia, de cinco em cinco minutos.
struct AppSource {
    HANDLE handle = nullptr, wait = nullptr;  // o aviso de uma pasta, ou o evento de uma chave
    HKEY key = nullptr;
};
std::vector<AppSource*> g_appSources;
std::atomic<bool> g_appsChanged;

// Cada vigia avisa uma vez só. A releitura que o aviso provoca as refaz: uma pasta que sumisse
// ficaria avisando sem parar.
static void CALLBACK AppSourceChanged(void*, BOOLEAN) {
    g_appsChanged = true;
}

static void StopAppWatch() {
    for (auto* s : g_appSources) {
        if (s->wait)
            UnregisterWaitEx(s->wait, INVALID_HANDLE_VALUE);
        if (s->key)
            RegCloseKey(s->key), CloseHandle(s->handle);
        else
            FindCloseChangeNotification(s->handle);
        delete s;
    }
    g_appSources.clear();
}

static void WatchApps() {
    StopAppWatch();
    auto from = g_calls.sources();
    auto add = [](AppSource s) {
        auto* p = new AppSource(s);
        if (!RegisterWaitForSingleObject(&p->wait, p->handle, AppSourceChanged, nullptr, INFINITE, WT_EXECUTEONLYONCE))
            p->wait = nullptr;
        g_appSources.push_back(p);
    };
    for (auto& folder : from.folders)
        if (HANDLE h = FindFirstChangeNotificationW(folder.c_str(), TRUE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
            h != INVALID_HANDLE_VALUE)
            add({h});
    if (from.packages.empty())
        return;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, from.packages.c_str(), 0, KEY_NOTIFY, &key))
        return;
    HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!event || RegNotifyChangeKeyValue(key, TRUE, REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_THREAD_AGNOSTIC, event, TRUE)) {
        if (event)
            CloseHandle(event);
        RegCloseKey(key);
        return;
    }
    add({event, nullptr, key});
}

static void ReloadApps() {
    static ULONGLONG last = 0;
    ULONGLONG now = GetTickCount64();
    bool changed = g_appsChanged.exchange(false);
    if (last && !changed && now - last < (g_appSources.empty() ? 30000u : 300000u))
        return;
    last = now;
    if (changed)
        WatchApps();  // antes de ler: o que mudar durante a leitura conta
    std::thread([] {
        ComThread com;
        auto* out = new AppDb(g_calls.apps());
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_APPS, (LPARAM)out))
            delete out;
    }).detach();
}

static void ToggleStart(bool spotlight) {
    if (N.p.Open()) {
        bool same = N.spot == spotlight && SameScreen(N.p.at, g_at);  // em outra tela, vem para esta
        CloseStart();
        if (same)
            return;
    } else if (N.closedOn == g_at.name && GetTickCount64() - N.closedAt < 220) {
        return;  // o mesmo clique acabou de fechar o menu
    }
    ClosePopup();
    CloseControl();
    IslandYield(false);
    g_alert.Close();
    LoadUser();
    ReloadApps();
    if (!spotlight)
        LoadRecent();
    N.spot = spotlight;
    N.all = false;
    N.scroll = N.target = 0;
    N.sel = -1;
    N.hits.clear();
    N.files.clear();
    N.q = {};
    N.p.paint = PaintStart;
    N.p.key = StartKey;
    N.p.wheel = [](float d) { ScrollTo(N.target - d * 96); };
    N.p.lost = [] {
        if (N.p.Open() && GetForegroundWindow() != N.p.win.hwnd)
            CloseStart();
    };
    const Screen at = g_at;
    float mw = (at.mon.right - at.mon.left) / at.scale, mh = (at.mon.bottom - at.mon.top) / at.scale;
    if (spotlight) {
        N.p.radius = 18;
        N.p.Show(kSpotW, 58, at.mon.left + (int)((mw - kSpotW) / 2 * at.scale), at.mon.top + (int)(mh * .2f * at.scale), true);
    } else {
        N.p.radius = 24;
        float below, h = StartHeight(below);
        N.p.Show(kStartW, h, at.mon.left + (int)((mw - kStartW) / 2 * at.scale), at.mon.bottom - (int)((below + h) * at.scale), true);
    }
    SetTimer(N.p.win.hwnd, 1, GetCaretBlinkTime() == INFINITE ? 530 : GetCaretBlinkTime(), nullptr);
    UpdateDockVisibility();
    UpdateWidgetVisibility();
}

static void UpdateForeground();

// A lista de apps chegou (ou demorou demais): entram o Dock e, com ele, a saída da barra de
// tarefas.
static void AppsReady() {
    g_appsPending = false;
    KillTimer(g_ctl, TIMER_APPS);
    g_resolved.clear();  // o que foi visto antes da lista só tinha o caminho do programa
    g_pinsData.clear();
    ApplySystemChanges();
    LoadStartPins();
    if (S.dock && G && !D.win.hwnd) {
        CreateDock();
        CheckTrash(true);
    }
    UpdateForeground();
    SizeStart();
    if (N.p.Open())
        N.p.Paint();
}

static void OnStartData(int kind, LPARAM l) {
    switch (kind) {
        case DATA_ICON: {
            std::unique_ptr<IconMsg> m((IconMsg*)l);
            if (m->size != kDockIconPx) {
                m->app->small = m->icon;
                if (Q.p.Open() && Q.page == PAGE_SOUND)  // o ícone de um app com som
                    Q.p.Paint();
                break;
            }
            m->app->dockIcon = m->icon ? App::NotAsked : App::NoIcon;
            m->app->icon = std::move(m->icon);
            for (auto& i : D.items)
                if (i->app == m->app)
                    DrawItem(*i);
            return;
        }
        case DATA_PINS: {
            std::unique_ptr<std::vector<std::wstring>> m((std::vector<std::wstring>*)l);
            Wh_SetIntValue(L"startImported", 1);
            if (m->empty() || !StoredList(L"startPins").empty())
                break;
            N.pins.clear();
            for (auto& t : *m)
                if (auto a = AppFromToken(t); a && std::find(N.pins.begin(), N.pins.end(), a) == N.pins.end())
                    N.pins.push_back(a);
            StorePins();
            Wh_Log(L"%d apps importados do Iniciar", (int)N.pins.size());
            break;
        }
        case DATA_RECENT: {
            std::unique_ptr<std::vector<Recent>> m((std::vector<Recent>*)l);
            N.recent = std::move(*m);
            break;
        }
        case DATA_FILES: {
            std::unique_ptr<FileMsg> m((FileMsg*)l);
            if (m->gen != g_searchGen)
                break;
            N.files = std::move(m->hits);
            SizeSpot();
            break;
        }
        case DATA_APPS: {
            std::unique_ptr<AppDb> m((AppDb*)l);
            bool changed = MergeApps(std::move(*m));
            if (g_appsPending) {  // a primeira leitura, na partida
                AppsReady();
                return;
            }
            if (!changed)
                return;
            g_resolved.clear();
            g_pinsData.clear();
            LoadStartPins();
            RefreshDock();
            break;
        }
    }
    SizeStart();
    if (N.p.Open())
        N.p.Paint();
}

static void ClosePanels() {
    CloseStart();
    CloseControl();
    CloseOsd();
    g_alert.Close();
    for (auto w : std::vector<GlassWin>(std::move(g_fading)))
        w.Destroy();
    g_fading.clear();
}
