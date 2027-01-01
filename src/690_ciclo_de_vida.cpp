////////////////////////////////////////////////////////////////////////////////
// Ciclo de vida

static void CALLBACK WinEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD);

HWINEVENTHOOK g_moveHook;
DWORD g_moveThread;

// Só interessa o movimento da janela ativa. Escutar o de todo o sistema acordaria esta
// thread a cada passo do mouse, que também conta como um objeto em movimento.
static void WatchMoves(HWND h) {
    DWORD pid = 0, tid = h ? GetWindowThreadProcessId(h, &pid) : 0;
    if (pid == GetCurrentProcessId())
        tid = 0;
    if (tid == g_moveThread)
        return;
    if (g_moveHook)
        UnhookWinEvent(g_moveHook);
    g_moveHook = tid ? SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, WinEvent, pid, tid, WINEVENT_OUTOFCONTEXT) : nullptr;
    g_moveThread = g_moveHook ? tid : 0;
}

HWND g_lastForeground;

// Tela cheia: a janela cobre o monitor inteiro e não é só uma maximizada.
static bool Covers(HWND h, const RECT& mon) {
    RECT r;
    if (!h || IsDesktop(h) || !IsWindowVisible(h) || IsIconic(h) || IsCloaked(h) || !GetWindowRect(h, &r))
        return false;
    LONG st = GetWindowLongW(h, GWL_STYLE), ex = GetWindowLongW(h, GWL_EXSTYLE);
    std::wstring c = ClassOf(h);
    return r.left <= mon.left && r.top <= mon.top && r.right >= mon.right && r.bottom >= mon.bottom &&
           !(IsZoomed(h) && (st & WS_CAPTION) == WS_CAPTION) && !(ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) &&
           c != L"Windows.UI.Core.CoreWindow" && c != L"XamlExplorerHostIslandWindow";
}

// `h`: a janela em foco, se não for nossa. Em cada tela, some o que há do MacUI sob um app em
// tela cheia. Com mais de um monitor, ele continua valendo enquanto a pessoa usa outra tela.
static void CheckFullscreen(HWND h) {
    RECT r{};
    const bool app = h && !IsDesktop(h) && GetWindowRect(h, &r);
    const size_t on = app ? ScreenIndexAt({(r.left + r.right) / 2, (r.top + r.bottom) / 2}) : g_screens.size();
    std::map<std::wstring, HWND> covering;
    g_focusFull = false;
    for (size_t i = 0; i < g_screens.size(); i++) {
        const Screen& s = g_screens[i];
        if (Covers(h, s.mon)) {
            covering[s.name] = h;
            g_focusFull = true;
        } else if (g_screens.size() > 1 && i != on) {
            if (auto was = g_covering.find(s.name); was != g_covering.end() && Covers(was->second, s.mon))
                covering[s.name] = was->second;
        }
    }
    if (covering == g_covering)
        return;
    const bool stopped = AllCovered(), primary = g_fullscreen;
    g_covering = std::move(covering);
    g_fullscreen = Covered(g_screens[0]);
    if (stopped && !AllCovered())  // parado enquanto nenhuma barra estava à mostra
        UpdateStatus();
    for (BarWin* b : Bars())
        ShowWindow(b->win.hwnd, Covered(b->at) ? SW_HIDE : SW_SHOWNOACTIVATE);
    if (g_fullscreen != primary) {
        NoticeVisibility();
        IslandUpdate(false);
    }
}

static void UpdateForeground() {
    HWND h = GetForegroundWindow();
    g_lastForeground = h;
    WatchMoves(h);
    DWORD pid = 0;
    if (h)
        GetWindowThreadProcessId(h, &pid);
    bool ours = pid == GetCurrentProcessId(), flyout = false;
    if (h && !ours) {
        std::wstring c = ClassOf(h);
        bool shellUi = c == L"Shell_TrayWnd" || c == L"XamlExplorerHostIslandWindow" || c == L"Windows.UI.Core.CoreWindow";
        // Sem outra janela, o foco pode cair em uma janela interna do Explorer.
        DWORD shell = 0;
        GetWindowThreadProcessId(GetShellWindow(), &shell);
        if (!shellUi)
            g_fg = pid == shell && c != L"#32770" && !IsAppWindow(h) ? nullptr : h;
        if (c == L"Windows.UI.Core.CoreWindow") {
            std::wstring exe = Lower(PathFindFileNameW(ProcessPath(pid).c_str()));
            flyout = exe == L"searchhost.exe" || exe == L"startmenuexperiencehost.exe" || exe == L"shellexperiencehost.exe" || exe == L"shellhost.exe";
        }
    }
    if (g_flyoutOpen && !flyout)  // a central de notificações pode ter sido limpa
        SetTimer(g_ctl, TIMER_BADGE, 500, nullptr);
    g_flyoutOpen = flyout;
    std::wstring name = L"Windows";
    if (ours && h && h == A.win.hwnd)
        g_fg = nullptr;
    else if (TargetReady())
        if (auto a = ResolveWindow(g_fg))
            name = a->name;
    if (name.size() > 32)
        name = name.substr(0, 31) + L"…";
    if (name != B.app) {
        B.app = name;
        PaintBar();
    }

    CheckFullscreen(ours ? nullptr : h);
    UpdateDockVisibility();
    ShowCorners();
}

static void CALLBACK WinEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    if (obj != OBJID_WINDOW || child != CHILDID_SELF || !h)
        return;
    if (ev == EVENT_OBJECT_LOCATIONCHANGE) {
        if (h == GetForegroundWindow())
            SetTimer(g_ctl, TIMER_GUARD, 60, nullptr);
        return;
    }
    if (ev == EVENT_OBJECT_SHOW && TaskbarHiddenByUs() && h == TaskbarWindow()) {
        ShowTaskbars(false);
        return;
    }
    bool known = std::find(g_appWindows.begin(), g_appWindows.end(), h) != g_appWindows.end();
    // Um app encerrado à força não oculta as janelas antes, e uma já destruída não tem mais pai.
    if (!(known && ev == EVENT_OBJECT_DESTROY) && GetAncestor(h, GA_PARENT) != GetDesktopWindow())
        return;
    if (ev == EVENT_OBJECT_NAMECHANGE && D.win.hwnd) {
        // O título só importa quando faz a janela entrar no Dock ou sair dele, ou enquanto
        // o app ainda pode definir a identidade dela.
        auto r = g_resolved.find(h);
        if (known == IsAppWindow(h) && (!known || (r != g_resolved.end() && r->second.settled)))
            return;
    }
    if (ev == EVENT_SYSTEM_FOREGROUND)
        SetTimer(g_ctl, TIMER_GUARD, 10, nullptr);
    // Não reinicia a contagem: títulos animados adiariam a atualização para sempre.
    if (!g_refreshPending) {
        g_refreshPending = true;
        SetTimer(g_ctl, TIMER_WINDOWS, 200, nullptr);
    }
}

static void DestroyUi() {
    ClosePopup();
    ClosePanels();
    DestroyCorners();
    if (g_weatherStop) {
        SetEvent(g_weatherStop);  // a thread fecha o evento ao terminar
        g_weatherStop = nullptr;
    }
    A.win.Destroy();
    W1.Destroy();
    W2.Destroy();
    DestroyDock();
    DestroyIsland();
    for (BarWin* b : Bars())
        DestroyBar(*b);
    g_otherBars.clear();
    B = Bar();
    G.reset();
}

static void CreateUi() {
    g_screens = ListScreens(TaskbarWindow());
    g_mon = g_screens[0].mon;
    g_scale = g_screens[0].scale;
    g_at = g_screens[0];
    D.at = DockScreen();
    LoadTheme();
    G = std::make_unique<Gfx>();
    G->Init(S.font, true);
    if (S.menuBar) {
        CreateBar(B, g_screens[0]);
        for (size_t i = 1; S.barAllScreens && i < g_screens.size(); i++) {
            g_otherBars.push_back(std::make_unique<BarWin>());
            CreateBar(*g_otherBars.back(), g_screens[i]);
        }
    }
    if (S.weather)
        CreateWidget(W1, 0);
    if (S.calendar)
        CreateWidget(W2, S.weather ? 1 : 0);
    PaintWidgets();
    CheckSchedule();  // antes de a consulta do clima começar, para a resposta dela contar como mudança
    if (S.weather) {
        static std::wstring city;
        if (city != S.city) {
            std::lock_guard l(g_weatherLock);
            g_weather = {};
            city = S.city;
        }
        g_weatherStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        std::thread(WeatherThread, S.city, g_ctl, g_weatherStop).detach();
    }
    if (S.dock && !g_appsPending) {  // na partida, o Dock espera a lista de apps
        CreateDock();
        CheckTrash(true);  // o Dock novo ainda não sabe se há itens
    }
    CreateCorners();
    LoadStartPins();
    UpdateStatus();
    CreateIsland();  // depois da barra, para ficar por cima dela
    ArmClock();
    UpdateForeground();
}

// Troca as cores sem recriar nada. Recriar a barra e o Dock devolveria e tomaria de
// novo o espaço deles na tela, o que redimensiona todas as janelas maximizadas.
static void ApplyTheme() {
    const UINT32 accent = AccentColor();
    const bool was = g_hc.on;
    LoadAccent();
    const bool contrast = LoadContrast();  // ligado, desligado ou com outras cores
    if (!G || (!contrast && T.system == SystemDark() && accent == AccentColor()))
        return;
    LoadTheme();
    for (BarWin* b : Bars())
        b->win.SetTint(T.bar);
    PaintBar();
    for (GlassWin* g : {&W1, &W2})
        if (g->hwnd)
            g->SetTint(T.widget);
    PaintWidgets();
    PeekClose();  // reabre nas cores novas
    if (D.win.hwnd) {
        D.win.SetTint(T.dock);
        PaintDockFrame();
        if (contrast)  // o selo, o separador e o bloco de espera têm cor própria
            for (auto& i : D.items)
                if (i->drawn)
                    DrawItem(*i);
        D.tipFor = -1;
        DockLayout();
    }
    for (Panel* p : {&N.p, &Q.p, &g_osd, &g_alert})
        if (p->Open()) {
            p->win.SetTint(T.panel);
            p->Place(p->w, p->h, p->x, p->y);  // a sombra também depende do modo
            p->Paint();
        }
    if (P.win.hwnd) {
        P.win.SetTint(T.menu);
        PaintPopup();
    }
    IslandTheme();
    if (contrast)
        IslandUpdate(true);
    if (A.win.hwnd) {
        A.win.SetTint(T.about);
        PaintAbout();
    }
    if (was && !g_hc.on)  // a aparência e o papel de parede ficaram esperando
        ApplyLook();
}

static void Rebuild() {
    KillTimer(g_ctl, TIMER_REBUILD);
    DestroyUi();
    try {
        CreateUi();
    } catch (const winrt::hresult_error& e) {
        OnGraphicsError(L"CreateUi", e.code());
    }
}

// O calendário e a previsão abertos, depois de chegarem dados ou a região mudar.
static void RepaintDates() {
    if (Q.p.Open() && (Q.page == PAGE_CALENDAR || Q.page == PAGE_WEATHER)) {
        PlaceControl();
        Q.p.Paint();
    }
}

static LRESULT ControlProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_msgTaskbarCreated && m) {  // o Explorer reiniciou
        ApplySystemChanges();
        SetTimer(h, TIMER_REBUILD, 1500, nullptr);
        return 0;
    }
    switch (m) {
        case WM_TIMER:
            switch (w) {
                case TIMER_STATUS: {
                    static int tick = 0;
                    tick++;
                    if (TaskbarHiddenByUs())
                        if (HWND t = TaskbarWindow(); t && IsWindowVisible(t))
                            ShowTaskbars(false);
                    // O aviso se perdeu, ou o app em tela cheia de outra tela saiu dela sem estar
                    // em foco (o Windows só avisa dos movimentos da janela em foco).
                    if (GetForegroundWindow() != g_lastForeground || (g_screens.size() > 1 && !g_covering.empty()))
                        UpdateForeground();
                    if (tick % 6 == 0 && !AllCovered()) {
                        BadgeRefresh();  // lida no app, a notificação sai do número
                        UpdateStatus();
                        if (g_working && !K.watching)  // o Windows ainda não tinha respondido
                            IslandMediaRefresh();
                    }
                    if (tick % 3 == 1)
                        CheckTrash(false);
                    CheckSchedule();
                    if (tick % 3 == 2)  // enquanto o convite não foi visto, de 15 em 15 segundos
                        NoteInvite();
                    break;
                }
                case TIMER_CLOCK:
                    UpdateStatus(NEWS_CLOCK);
                    CheckSchedule();
                    CheckUpdate();
                    ArmClock();
                    break;
                case TIMER_NET:
                    UpdateStatus(NEWS_NETWORK);
                    LinkRefresh();  // a rede pode ser outra sem o tipo dela mudar
                    if (--g_netChecks <= 0)
                        KillTimer(h, TIMER_NET);
                    break;
                case TIMER_RECHECK:
                    KillTimer(h, TIMER_RECHECK);
                    UpdateStatus(NEWS_POWER | NEWS_NETWORK | NEWS_BLUETOOTH);
                    break;
                case TIMER_WINDOWS:
                    KillTimer(h, TIMER_WINDOWS);
                    g_refreshPending = false;
                    RefreshDock();
                    UpdateForeground();
                    break;
                case TIMER_GUARD:
                    KillTimer(h, TIMER_GUARD);
                    UpdateForeground();
                    break;
                case TIMER_SLIDE:
                    SlideStep();
                    break;
                case TIMER_REBUILD:
                    Rebuild();
                    break;
                case TIMER_BIN:
                    KillTimer(h, TIMER_BIN);
                    WatchTrash({});  // a consulta devolve as pastas, e as vigias voltam
                    CheckTrash(true);
                    break;
                case TIMER_APPS:
                    KillTimer(h, TIMER_APPS);
                    if (g_appsPending) {
                        Wh_Log(L"A lista de apps demora: o Dock entra sem ela");
                        AppsReady();
                    }
                    break;
                case TIMER_EDGE:
                    EdgeTimer();
                    break;
                case TIMER_CORNER:
                    CornerTimer();
                    break;
                case TIMER_PEEK:
                    PeekTimer();
                    break;
                case TIMER_PEEK_CLOSE:
                    PeekCloseTimer();
                    break;
                case TIMER_PEEK_ASK:
                    PeekAsked();
                    break;
                case TIMER_BADGE:
                    KillTimer(h, TIMER_BADGE);
                    BadgeRefresh();
                    break;
                case TIMER_OSD:
                    KillTimer(h, TIMER_OSD);
                    CloseOsd();
                    break;
                case TIMER_ISLAND:
                    KillTimer(h, TIMER_ISLAND);
                    IslandUpdate(false);
                    break;
                case TIMER_ISLAND_HOVER:
                    IslandHoverTimer();
                    break;
                case TIMER_ISLAND_SHAPE:
                    IslandFollow();
                    break;
                case TIMER_FLIGHT:
                    FlightEnd();
                    break;
                case TIMER_NOTICE:
                    KillTimer(h, TIMER_NOTICE);
                    NoticeFlush();
                    break;
                case TIMER_NOTE:
                    KillTimer(h, TIMER_NOTE);
                    g_noteDue = false;
                    NoteRefresh();
                    break;
                case TIMER_NOTE_AGAIN:
                    NoteAgain();
                    break;
                case TIMER_NOTE_WIPE:
                    IslandWipe();
                    break;
                case TIMER_INVITE:
                    InviteShown();
                    break;
                case TIMER_SYS:
                    if (Q.page == PAGE_BATTERY)
                        Q.p.Paint();
                    else
                        RefreshSystem(false);
                    break;
            }
            return 0;
        case WM_APP_FRAME: {
            g_framePosted = false;
            if (!(g_frameRun & 1))
                return 0;
            bool more = D.win.hwnd && DockFrame();
            if (!StartScrollFrame() && !more)
                StopFrames();
            return 0;
        }
        case WM_APP_RUN: {
            auto q = std::move(g_queue);
            g_queue.clear();
            for (auto& f : q)
                f();
            return 0;
        }
        case WM_APP_SYS:
            OnSystemState();
            return 0;
        case WM_APP_NEWS:
            RunNews();
            return 0;
        case WM_DEVICECHANGE:
            if ((w == DBT_DEVICEARRIVAL || w == DBT_DEVICEREMOVECOMPLETE) && l && ((DEV_BROADCAST_HDR*)l)->dbch_devicetype == DBT_DEVTYP_VOLUME) {
                auto* v = (DEV_BROADCAST_VOLUME*)l;
                if (!(v->dbcv_flags & DBTF_NET))
                    VolumesChanged(v->dbcv_unitmask, w == DBT_DEVICEARRIVAL);
            }
            return TRUE;
        case WM_APP_DONE:
            OnCommandDone((unsigned)w);
            return 0;
        case WM_APP_MEDIA:
            NoticeTaken(m);
            IslandMediaRefresh();
            return 0;
        case WM_APP_ISLAND: {
            std::optional<SysState> s;
            {
                std::lock_guard l(g_islandLock);
                s.swap(g_islandRead);
            }
            if (s && IslandOn()) {
                IslandMedia(*s);
                IslandUpdate(true);
            }
            return 0;
        }
        case WM_WTSSESSION_CHANGE:
            if (w == WTS_SESSION_LOCK || w == WTS_SESSION_UNLOCK) {
                g_locked = w == WTS_SESSION_LOCK;
                NoticeVisibility();
                IslandUpdate(false);
            }
            return 0;
        case WM_COPYDATA:  // a DLL pergunta se a ilha está mostrando um aviso do Windows
            if (auto cd = (const COPYDATASTRUCT*)l; cd && cd->dwData == Veil::kMagic && cd->cbData == sizeof(Veil::Ask)) {
                Veil::Ask a;
                memcpy(&a, cd->lpData, sizeof a);
                return VeilConfirm(a, GetTickCount64()) ? Veil::kYes : 0;
            }
            break;
        case WM_APP_SOUND:
            NoticeTaken(m);
            UpdateStatus(NEWS_VOLUME);
            return 0;
        case WM_APP_NET:
            NoticeTaken(m);
            UpdateStatus(NEWS_NETWORK);
            SetTimer(h, TIMER_NET, 2000, nullptr);
            return 0;
        case WM_APP_RADIO:
            NoticeTaken(m);
            Job(LANE_BT, [] { g_calls.watchRadio(true); });  // o adaptador é outro
            UpdateStatus(NEWS_BLUETOOTH);
            SetTimer(h, TIMER_RECHECK, 1500, nullptr);
            return 0;
        case WM_APP_BLUETOOTH:
            NoticeTaken(m);
            UpdateStatus(NEWS_BLUETOOTH);
            SetTimer(h, TIMER_RECHECK, 1500, nullptr);
            return 0;
        case WM_POWERBROADCAST:
            if (w == PBT_POWERSETTINGCHANGE) {
                auto* p = (POWERBROADCAST_SETTING*)l;
                if (IsEqualGUID(p->PowerSetting, kDisplayState)) {
                    g_screenOff = p->Data[0] == 0;
                    IslandWave();  // apagada, a onda não anima
                    static bool off;
                    if (p->Data[0] == 0) {
                        off = true;
                        NoticeSleep();
                    } else if (p->Data[0] == 1 && off) {
                        off = false;
                        Wake();
                    }
                } else if (IsEqualGUID(p->PowerSetting, kBrightness)) {
                    if (p->DataLength >= sizeof(DWORD))
                        BrightnessSeen((int)*(DWORD*)p->Data);
                } else {
                    PowerChanged();
                }
            } else if (w == PBT_APMPOWERSTATUSCHANGE) {
                PowerChanged();
            } else if (w == PBT_APMSUSPEND) {
                NoticeSleep();
            } else if (w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) {
                Wake();
            }
            return TRUE;
        case WM_TIMECHANGE:  // relógio acertado ou fuso trocado
            UpdateStatus(NEWS_CLOCK);
            ArmClock();
            CheckSchedule();
            return 0;
        case WM_APP_ICONS:
            OnStartData((int)w, l);
            return 0;
        case WM_APP_HOTKEY:
            OnHotkey((int)w);
            return 0;
        case WM_APP_WEATHER:
            PaintWidgets();
            CheckSchedule();  // o pôr do sol pode ter acabado de chegar
            RepaintDates();
            return 0;
        case WM_APP_REFRESH:
            RefreshDock();
            CheckTrash(true);
            return 0;
        case WM_APP_BIN:  // esvaziar são muitos avisos seguidos: consulta quando pararem
            SetTimer(h, TIMER_BIN, 300, nullptr);
            return 0;
        case WM_APP_BINS: {
            std::unique_ptr<std::vector<TrashBin>> bins((std::vector<TrashBin>*)l);
            if (D.win.hwnd)
                WatchTrash(*bins);
            return 0;
        }
        case WM_APP_TRASH:
            if (D.win.hwnd && D.trashFull != !!w) {
                D.trashFull = w;
                for (auto& i : D.items)
                    if (i->kind == Kind::Trash)
                        DrawItem(*i);
            }
            return 0;
        case WM_APP_REBUILD: {
            // Desfaz o que não foi mantido na nova configuração.
            bool hide = S.hideTaskbar;
            std::wstring look = S.appearance, wp = S.wallpaper;
            bool island = IslandOn();
            LoadSettings();
            if (hide && !S.hideTaskbar) {
                std::lock_guard lock(g_taskbarLock);
                RestoreTaskbar();
            }
            if (look != S.appearance || wp != S.wallpaper)
                RestoreLook();
            ApplyLook();
            ApplySystemChanges();
            if (island && !IslandOn())
                IslandForget();
            Rebuild();
            if (!island && IslandOn() && g_working)
                IslandMediaRefresh();
            if (g_working)
                SensesApply();
            return 0;
        }
        case WM_DISPLAYCHANGE:
            SetTimer(h, TIMER_REBUILD, 800, nullptr);
            return 0;
        case WM_SETTINGCHANGE:
            if (l && !wcscmp((PCWSTR)l, L"intl")) {  // formato de hora e de data, e a região
                UpdateStatus(NEWS_CLOCK);
                PaintWidgets();
                RepaintDates();
            } else if (w == SPI_SETHIGHCONTRAST || (l && !wcscmp((PCWSTR)l, L"ImmersiveColorSet"))) {  // o contraste, o modo ou a cor de destaque
                const bool mode = T.system != SystemDark();
                ApplyTheme();
                if (mode && S.wallpaper == L"bloom")
                    std::thread(ApplyLookWorker, -1, S.wallpaper).detach();
            }
            return 0;
        case WM_SYSCOLORCHANGE:  // um tema de contraste entrou, saiu ou mudou de cores
        case WM_THEMECHANGED:
            ApplyTheme();
            return 0;
        case WM_APP_STOP:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI UiThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    const bool ole = SUCCEEDED(OleInitialize(nullptr));  // para receber arquivos no Dock
    com_ptr<ABI::Windows::System::IDispatcherQueueController> dq;
    CreateDispatcherQueueController({sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE}, dq.put());

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_ctl = MakeWindow(L"MacUI.Control", SafeProc<ControlProc>, WS_EX_TOOLWINDOW, WS_POPUP, {});
    if (!g_ctl)
        return 1;

    // A lista de apps é lida em outra thread, enquanto a barra aparece. O Dock entra quando
    // ela chegar, e só então a barra de tarefas sai.
    g_appsPending = true;
    WatchApps();  // antes de ler: o que mudar durante a leitura conta
    ReloadApps();
    SetTimer(g_ctl, TIMER_APPS, 10000, nullptr);  // uma leitura presa não segura o Dock

    // No logon, o mod pode iniciar antes da barra de tarefas.
    for (int i = 0; i < 100 && !TaskbarWindow(); i++)
        Sleep(200);

    LoadSettings();
    // Antes de ocultar a barra de tarefas, para perceber se ela reaparecer.
    const UINT fl = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, WinEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, WinEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, WinEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEvent, 0, 0, fl),
    };
    ApplySystemChanges();
    Rebuild();
    LoadRecent();
    ApplyLook();

    // O relógio tem o próprio temporizador; o resto é avisado pelo Windows.
    SetCoalescableTimer(g_ctl, TIMER_STATUS, kGuardMs, nullptr, 1000);
    StartKeyboardHook();
    StartWorkers();
    StartBrightness();
    StartNotices();

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    StopKeyboardHook();
    StopAppWatch();
    WatchMoves(nullptr);
    for (auto k : hooks)
        if (k)
            UnhookWinEvent(k);
    g_stopping = true;
    StopWorkers();
    StopNotices();
    try {
        DestroyUi();
    } catch (...) {
    }
    {
        std::lock_guard lock(g_taskbarLock);
        RestoreTaskbar();
    }
    RestoreLook();
    if (ole)
        OleUninitialize();
    return 0;
}

}  // namespace Ui

namespace Win {
void StartHost();
void HostSettings();
void StopHost();
}  // namespace Win

BOOL WhTool_ModInit() {
    using namespace Ui;
    Wh_Log(L">");
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (PCWSTR)&UiThread, &g_inst);
    SetUnhandledExceptionFilter(CrashFilter);
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    if (g_thread)
        Win::StartHost();
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    using namespace Ui;
    Wh_Log(L">");
    if (g_ctl)
        PostMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    Win::HostSettings();
}

void WhTool_ModUninit() {
    using namespace Ui;
    Wh_Log(L">");
    Win::StopHost();
    for (int i = 0; i < 50 && !g_ctl; i++)  // desativado logo após iniciar
        Sleep(100);
    PostMessageW(g_ctl, WM_APP_STOP, 0, 0);
    if (WaitForSingleObject(g_thread, 15000) != WAIT_OBJECT_0) {
        // A interface travou: ainda assim devolve a barra de tarefas.
        g_stopping = true;
        RestoreTaskbar();
    }
}
