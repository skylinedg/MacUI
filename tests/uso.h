// Teste de uso: a thread da interface de verdade, em uma área de trabalho isolada, com
// teclado, aberturas e fechamentos repetidos, trocas de tema e de tela, e a saída.
//
// Para acrescentar uma verificação, use On() para rodar algo na thread da interface e
// Confere() para registrar o resultado.
#pragma once

#include <psapi.h>

namespace uso {

using namespace Ui;

inline DWORD g_tid;
inline int g_falhas;
inline constexpr UINT kRodar = WM_APP + 777;

inline void Confere(bool ok, const char* formato, ...) {
    va_list a;
    va_start(a, formato);
    char texto[300];
    vsnprintf(texto, sizeof texto, formato, a);
    va_end(a);
    if (!ok)
        g_falhas++;
    if (!ok || getenv("MACUI_LOG"))
        fprintf(stderr, "  %s  %s\n", ok ? "ok    " : "FALHOU", texto);
}

inline LRESULT CALLBACK Gancho(int code, WPARAM w, LPARAM l) {
    auto* m = (MSG*)l;
    if (code == HC_ACTION && w == PM_REMOVE && m->message == kRodar) {
        auto* f = (std::function<void()>*)m->lParam;
        m->message = WM_NULL;
        try {
            (*f)();
        } catch (const winrt::hresult_error& e) {
            Confere(false, "exceção %08lx na interface", (unsigned long)e.code().value);
        }
        SetEvent((HANDLE)m->wParam);
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Roda `f` na thread da interface e espera terminar.
inline void On(const char* nome, std::function<void()> f) {
    HANDLE e = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ULONGLONG t = GetTickCount64();
    PostThreadMessageW(g_tid, kRodar, (WPARAM)e, (LPARAM)&f);
    if (WaitForSingleObject(e, 15000)) {
        fprintf(stderr, "  TRAVOU em %s\n", nome);
        ExitProcess(3);
    }
    if (ULONGLONG d = GetTickCount64() - t; d > 1000 && getenv("MACUI_LOG"))
        fprintf(stderr, "  lento  %s %llu ms\n", nome, d);
    CloseHandle(e);
}

inline BOOL CALLBACK Contar(HWND h, LPARAM l) {
    if (IsWindowVisible(h))
        ++*(int*)l;
    return TRUE;
}
inline int Janelas() {
    int n = 0;
    EnumThreadWindows(g_tid, Contar, (LPARAM)&n);
    return n;
}

struct Recursos {
    size_t mb;
    DWORD gdi, user, handles;
    int janelas;
};
inline Recursos Medir() {
    PROCESS_MEMORY_COUNTERS_EX p{};
    p.cb = sizeof p;
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&p, sizeof p);
    DWORD h = 0;
    GetProcessHandleCount(GetCurrentProcess(), &h);
    return {p.PrivateUsage >> 20, GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS), GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS), h, Janelas()};
}

// A barra de tarefas e um app, de mentira, em uma thread própria.
inline HANDLE g_prontas;
inline DWORD WINAPI Falsas(void*) {
    WNDCLASSW w{};
    w.lpfnWndProc = DefWindowProcW;
    w.hInstance = GetModuleHandleW(nullptr);
    w.lpszClassName = L"Shell_TrayWnd";
    RegisterClassW(&w);
    CreateWindowExW(WS_EX_TOOLWINDOW, L"Shell_TrayWnd", L"", WS_POPUP | WS_VISIBLE, 0, 720, 1366, 48, nullptr, nullptr, w.hInstance, nullptr);
    w.lpszClassName = L"MacUI.Teste.App";
    RegisterClassW(&w);
    CreateWindowExW(0, L"MacUI.Teste.App", L"Documento de exemplo", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 200, 150, 600, 400, nullptr, nullptr, w.hInstance, nullptr);
    SetEvent(g_prontas);
    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0)
        DispatchMessageW(&m);
    return 0;
}

inline void Tecla(DWORD vk, bool solta = false) {
    On("tecla", [=] {
        if (solta)
            falso::S().teclas.erase((int)vk);
        KBDLLHOOKSTRUCT k{};
        k.vkCode = vk;
        KeyHook(HC_ACTION, solta ? WM_KEYUP : WM_KEYDOWN, (LPARAM)&k);
        // O Windows só atualiza o estado da tecla depois do gancho.
        if (!solta)
            falso::S().teclas.insert((int)vk);
    });
}

inline void Fechar() {
    On("fechar", [] {
        ClosePopup();
        CloseStart();
        CloseControl();
        CloseOsd();
        N.closedAt = Q.closedAt = 0;
    });
    Sleep(200);
    On("zerar", [] { N.closedAt = Q.closedAt = 0; });
}

inline void Espera(const char* nome, bool iniciar, bool busca, bool central) {
    Sleep(150);
    bool a = false, b = false, c = false;
    On("estado", [&] {
        a = N.p.Open() && !N.spot;
        b = N.p.Open() && N.spot;
        c = Q.p.Open();
    });
    Confere(a == iniciar && b == busca && c == central, "%s: Iniciar %d, busca %d, Central %d", nome, a, b, c);
    Fechar();
}

inline void Teclas() {
    Fechar();
    Tecla(VK_LWIN), Tecla(VK_LWIN, true), Espera("Win", 1, 0, 0);
    Tecla(VK_RWIN), Tecla(VK_RWIN, true), Espera("Win direita", 1, 0, 0);
    Tecla(VK_LWIN), Tecla('A'), Tecla('A', true), Tecla(VK_LWIN, true), Espera("Win+A", 0, 0, 1);
    Tecla(VK_LWIN), Tecla('S'), Tecla('S', true), Tecla(VK_LWIN, true), Espera("Win+S", 0, 1, 0);
    Tecla(VK_LWIN), Tecla('E'), Tecla('E', true), Tecla(VK_LWIN, true), Espera("Win+E fica com o Windows", 0, 0, 0);
    On("abre", [] { ToggleStart(false); });
    Sleep(150);
    Tecla(VK_LWIN), Tecla('A'), Tecla('A', true), Tecla(VK_LWIN, true), Espera("Iniciar aberto, Win+A", 0, 0, 1);
    On("abre", [] { ToggleControl(PAGE_MAIN, B_CONTROL); });
    Sleep(150);
    Tecla(VK_LWIN), Tecla('S'), Tecla('S', true), Tecla(VK_LWIN, true), Espera("Central aberta, Win+S", 0, 1, 0);
    On("abre", [] { ToggleStart(false); });
    Sleep(150);
    Tecla(VK_LWIN), Tecla(VK_LWIN, true), Espera("Win fecha o Iniciar", 0, 0, 0);
    // Bloqueio com Win+L: a soltura se perde. O toque seguinte ainda abre o menu do MacUI.
    Tecla(VK_LWIN), Tecla('L');
    On("bloqueio", [] {
        falso::S().teclas.clear();
        DesktopSwitched(nullptr, 0, nullptr, 0, 0, 0, 0);
    });
    Tecla(VK_LWIN), Tecla(VK_LWIN, true), Espera("Win depois de bloquear", 1, 0, 0);
}

// Espera, na thread da interface, até `pronto` valer. Devolve se valeu a tempo.
inline bool Ate(DWORD limite, std::function<bool()> pronto) {
    bool ok = false;
    for (ULONGLONG t = GetTickCount64(); !ok && GetTickCount64() - t < limite; Sleep(20))
        On("espera", [&] { ok = pronto(); });
    return ok;
}

// A ilha com as molas de verdade: o mouse ao redor dela chega ao que está atrás, o mouse
// parado abre o cartão, os botões mandam os comandos e a tela cheia a esconde.
inline void Ilha() {
    Fechar();
    Confere(Ate(2000, [] { return I.view == IslandView::Compact; }), "a música tocando não apareceu na ilha");
    Confere(Ate(2000, [] { return !KillTimer(g_ctl, TIMER_ISLAND_SHAPE); }), "a janela do mouse não parou de acompanhar");
    HWND app = FindWindowW(L"MacUI.Teste.App", nullptr);
    auto em = [](int x, int y) { return WindowFromPoint({x, y}); };
    On("mouse", [&] {
        RECT r;
        GetWindowRect(I.input, &r);
        int meio = (r.left + r.right) / 2, linha = (r.top + r.bottom) / 2;
        Confere(meio == g_mon.right / 2 && r.right - r.left == (int)(kIslandCompact * g_scale + .5f), "cápsula compacta: %ld a %ld", r.left, r.right);
        Confere(em(meio, linha) == I.input, "a cápsula não recebe o mouse");
        Confere(em(r.left - 6, linha) == B.win.hwnd && em(r.right + 6, linha) == B.win.hwnd, "ao lado da cápsula o mouse não chega à barra");
        Confere(em(r.left + 1, r.top + 1) != I.input, "o canto arredondado segura o clique");
        HWND abaixo = em(meio, r.bottom + 40);
        Confere(abaixo != I.input && abaixo != I.win, "a janela de desenho segura o clique abaixo da cápsula");
        SendMessageW(I.input, WM_MOUSEMOVE, 0, MAKELPARAM(r.right - r.left - 8, (r.bottom - r.top) / 2));
    });
    Confere(Ate(2000, [] { return I.view == IslandView::Card && g_island.expanded; }), "o mouse parado não abriu o cartão");
    Sleep(600);
    On("cartao", [&] {
        RECT r;
        GetWindowRect(I.input, &r);
        Confere(r.right - r.left == (int)(kIslandCard * g_scale + .5f) && r.bottom - r.top == (int)(kIslandCardH * g_scale + .5f),
                "a janela do mouse não chegou ao tamanho do cartão: %ld x %ld", r.right - r.left, r.bottom - r.top);
        Confere(em(r.left - 8, r.top + 60) != I.input && em((r.left + r.right) / 2, r.bottom + 8) != I.input, "o cartão segura o clique fora dele");
        Confere(I.regs.size() == 4, "o cartão tem %zu áreas clicáveis", I.regs.size());  // três botões e o resto
        if (I.regs.size() != 4)
            return;
        const Rect& b = I.regs[2].r;
        const Rect& l = I.layers[I.front].rect;
        POINT p{(LONG)(l.left + (b.left + b.right) / 2 * g_scale) - (r.left - I.pos.x), (LONG)(l.top + (b.top + b.bottom) / 2 * g_scale) - (r.top - I.pos.y)};
        Confere(em(r.left + p.x, r.top + p.y) == I.input, "o botão fica fora da janela do mouse");
        SendMessageW(I.input, WM_LBUTTONDOWN, 0, MAKELPARAM(p.x, p.y));
        SendMessageW(I.input, WM_LBUTTONUP, 0, MAKELPARAM(p.x, p.y));
    });
    Confere(Ate(2000, [] { return ambiente::C().midia[2] == 1; }), "o botão de avançar não mandou o comando");
    On("fecha", [] {
        g_island.Expand(false, GetTickCount64());
        IslandUpdate(false);
    });
    Confere(Ate(1000, [] { return I.view == IslandView::Compact; }), "o cartão não voltou a ficar compacto");

    // Um app em tela cheia: a ilha some junto com a barra, e volta com ela.
    SetWindowLongPtrW(app, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    SetWindowPos(app, HWND_TOP, 0, 0, 1366, 768, SWP_FRAMECHANGED | SWP_NOACTIVATE);
    falso::S().emFoco = falso::S().deOutro = app;  // o mod ignora as próprias janelas
    On("cheia", [&] {
        UpdateForeground();
        Confere(g_fullscreen && !IsWindowVisible(I.win) && !IsWindowVisible(I.input), "a ilha continuou sobre a tela cheia");
        Confere(em(g_mon.right / 2, 13) == app, "em tela cheia o meio do topo não é do app");
    });
    Tecla(VK_VOLUME_UP), Tecla(VK_VOLUME_UP, true);
    Sleep(150);
    On("cheia", [] { Confere(!IsWindowVisible(I.win) && !IsWindowVisible(I.input), "o volume apareceu sobre a tela cheia"); });
    SetWindowLongPtrW(app, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
    SetWindowPos(app, HWND_TOP, 200, 150, 600, 400, SWP_FRAMECHANGED | SWP_NOACTIVATE);
    falso::S().emFoco = falso::S().deOutro = nullptr;
    On("volta", [] { UpdateForeground(); });
    Confere(Ate(3000, [] { return I.view == IslandView::Compact && IsWindowVisible(I.win) && IsWindowVisible(I.input); }), "a ilha não voltou com a barra");
    falso::S().volume = 58;
}

// As notificações, na interface de verdade: a janela de aviso faz a ilha ler a central (de
// mentira), o mouse alcança o cartão inteiro e o botão dispensa só aquela.
inline void Notificacoes() {
    Fechar();
    Sleep(1800);
    falso::Definir("islandNotifications", "on");
    WhTool_ModSettingsChanged();
    Confere(Ate(3000, [] { return ambiente::C().vigiaAvisos == 1 && ambiente::C().leiturasAvisos > 0; }), "as notificações ligadas não começaram a vigiar");
    HWND app = FindWindowW(L"MacUI.Teste.App", nullptr);
    On("aviso", [&] {
        {
            std::lock_guard l(ambiente::C().trava);
            NoteItem& n = ambiente::C().avisos.items.emplace_back();
            n.id = 1;
            n.aumid = L"Exemplo.Correio";
            n.app = L"Correio de exemplo";
            n.title = L"Ana Exemplo";
            n.text = L"Texto inventado";
        }
        ToastWindow(app, true);
    });
    Confere(Ate(2000, [] { return I.view == IslandView::Event && g_island.now && !g_island.now->cards.empty(); }), "a notificação não apareceu na ilha");
    Sleep(600);
    On("cartao", [&] {
        ToastWindow(app, false);
        RECT r;
        GetWindowRect(I.input, &r);
        Confere(r.right - r.left == (int)(kIslandCard * g_scale + .5f) && r.bottom - r.top == (int)(I.size.height * g_scale + .5f),
                "a janela do mouse não chegou ao tamanho do cartão: %ld x %ld", r.right - r.left, r.bottom - r.top);
        Confere(I.regs.size() == 2, "o cartão tem %zu áreas", I.regs.size());
        if (I.regs.size() != 2)
            return;
        const Rect& b = I.regs[0].r;
        const Rect& l = I.layers[I.front].rect;
        POINT p{(LONG)(l.left + (b.left + b.right) / 2 * g_scale) - (r.left - I.pos.x), (LONG)(l.top + (b.top + b.bottom) / 2 * g_scale) - (r.top - I.pos.y)};
        SendMessageW(I.input, WM_LBUTTONDOWN, 0, MAKELPARAM(p.x, p.y));
        SendMessageW(I.input, WM_LBUTTONUP, 0, MAKELPARAM(p.x, p.y));
    });
    Confere(Ate(2000, [] { return !g_island.Find(L"note") && ambiente::C().dispensados.size() == 1; }), "o botão não dispensou a notificação");
    falso::Definir("islandNotifications", "off");
    WhTool_ModSettingsChanged();
    Confere(Ate(3000, [] { return ambiente::C().vigiaAvisos == 0; }), "desligadas, continuaram vigiando");
    falso::Definir("islandNotifications", "on");  // a saída do mod precisa desfazer
    WhTool_ModSettingsChanged();
    Confere(Ate(3000, [] { return ambiente::C().vigiaAvisos == 1; }), "religadas, não voltaram a vigiar");
    Fechar();
}

inline void Volume() {
    Fechar();
    Sleep(1800);  // o aviso anterior já saiu
    int antes = falso::S().volume;
    Tecla(VK_VOLUME_UP), Tecla(VK_VOLUME_UP, true);
    Sleep(150);
    bool aberto = false, ilha = false;
    int lido = 0;
    On("volume", [&] { aberto = g_osd.Open(), ilha = I.view == IslandView::Event, lido = B.volume; });
    Confere(ilha && !aberto && lido == antes + 2, "tecla de volume: ilha %d, indicador antigo %d, volume %d (era %d)", ilha, aberto, lido, antes);
    Tecla(VK_VOLUME_MUTE), Tecla(VK_VOLUME_MUTE, true);
    Sleep(150);
    On("mudo", [&] { lido = B.muted; });
    Confere(lido == 1 && falso::S().mudo, "tecla de mudo");
    Confere(Ate(4000, [] { return I.view != IslandView::Event; }), "o aviso de volume não sai sozinho");
    Tecla(VK_VOLUME_MUTE), Tecla(VK_VOLUME_MUTE, true);
    Fechar();

    // Com a ilha desligada, o indicador é o de sempre.
    falso::Definir("island", "false");
    WhTool_ModSettingsChanged();
    Sleep(800);
    Sleep(1800);
    Tecla(VK_VOLUME_UP), Tecla(VK_VOLUME_UP, true);
    Sleep(150);
    On("osd", [&] { aberto = g_osd.Open(), ilha = !!I.win; });
    Confere(aberto && !ilha && !ambiente::C().vigiaMidia, "sem a ilha: indicador %d, ilha %d, vigia da mídia %d", aberto, ilha, ambiente::C().vigiaMidia.load());
    Sleep(1700);
    On("osd", [&] { aberto = g_osd.Open(); });
    Confere(!aberto, "o indicador de volume some sozinho");
    Confere(Ate(2000, [] { return !ambiente::C().vigiaAparelhos; }), "sem a ilha, a vigia do Bluetooth continuou ligada");
    falso::Definir("island", "true");
    WhTool_ModSettingsChanged();
    Sleep(800);
    On("apps", [] {
        ficticio::Apps();
        LoadStartPins();
        RefreshDock();
    });
    Fechar();
}

// O Iniciar não pode cobrir a barra nem o Dock, com poucos ou muitos fixados.
inline void Fixados() {
    for (int n : {2, 14, 23, (int)ficticio::Modelos().size()}) {
        On("fixados", [=] {
            auto antes = N.pins;
            N.pins.assign(N.apps.begin(), N.apps.begin() + std::min<size_t>((size_t)n, N.apps.size()));
            ToggleStart(false);
            RECT b = N.p.Bounds();
            int dock = g_mon.bottom - (int)(DockHeight() + DockMargin());
            Confere(b.top >= S.barHeight * g_scale && b.bottom <= dock - 8 * g_scale, "%d fixados: topo %ld, base %ld, Dock em %d", n, b.top, b.bottom, dock);
            CloseStart();
            N.pins = antes;
            N.closedAt = 0;
        });
        Sleep(120);
    }
}

// Uma prévia aberta e fechada, um ícone arrastado (e o arraste cancelado), um número no
// ícone e um arquivo passando por cima: nada pode sobrar a cada volta.
inline void NoDock() {
    HWND app = FindWindowW(L"MacUI.Teste.App", nullptr);
    falso::S().deOutros.insert(app);
    On("previa", [app] {
        for (auto& i : D.items)
            if (i->kind == Kind::App && i->pinned) {  // a janela de mentira passa a ser dele
                g_resolved[app] = {4, i->app, GetTickCount64(), true};
                break;
            }
        RefreshDock();
        // A interface de verdade registrou o Dock para receber arquivos.
        Confere(GetPropW(D.hit, L"OleDropTargetInterface") != nullptr, "o Dock não aceita arquivos soltos");
        for (auto& i : D.items)
            if (!i->windows.empty()) {
                PeekShow(i->key, i->x + i->w / 2);
                break;
            }
        Confere(PeekShowing() && !g_peek.cards.empty(), "a prévia não abriu");
        if (!g_peek.cards.empty()) {
            const auto& c = g_peek.cards[0];
            Confere(S.buttonsLeft == (c.close.left < (c.card.left + c.card.right) / 2), "o × da prévia está do lado errado");
        }
    });
    Sleep(60);
    // Como a pessoa faz: o mouse para sobre o ícone, vai até a prévia e depois vai embora.
    POINT antes = falso::S().mouse;
    On("previa pelo mouse", [] {
        PeekClose();
        for (auto& i : D.items)
            if (!i->windows.empty()) {
                falso::S().mouse = {D.at.mon.left + (LONG)(i->x + i->w / 2), D.at.mon.bottom - 30};
                POINT p = falso::S().mouse;
                ScreenToClient(D.hit, &p);
                SendMessageW(D.hit, WM_MOUSEMOVE, 0, MAKELPARAM(p.x, p.y));
                break;
            }
    });
    Confere(Ate(3000, [] { return PeekShowing(); }), "parar o mouse sobre o ícone não abriu a prévia");
    On("mouse na previa", [] {
        if (!PeekShowing() || g_peek.cards.empty())
            return;
        RECT r;
        GetWindowRect(g_peek.win.hwnd, &r);
        const Rect& k = g_peek.cards[0].card;
        const POINT no{(LONG)((k.left + k.right) / 2 * D.at.scale), (LONG)((k.top + k.bottom) / 2 * D.at.scale)};
        falso::S().mouse = {r.left + no.x, r.top + no.y};
        SendMessageW(D.hit, WM_MOUSELEAVE, 0, 0);
        SendMessageW(g_peek.win.hwnd, WM_MOUSEMOVE, 0, MAKELPARAM(no.x, no.y));
    });
    Sleep(kPeekGrace + 300);
    On("mouse fora da previa", [] {
        Confere(PeekShowing() && g_peek.hot == 0, "a prévia fechou com o mouse sobre ela");
        falso::S().mouse = {D.at.mon.left + 5, D.at.mon.top + 200};
        if (PeekShowing())
            SendMessageW(g_peek.win.hwnd, WM_MOUSELEAVE, 0, 0);
    });
    Confere(Ate(2000, [] { return !PeekShowing(); }), "a prévia não fechou com o mouse longe dela");
    falso::S().mouse = antes;
    On("arraste", [] {
        for (auto& i : D.items)
            if (i->kind == Kind::App && i->pinned) {
                g_drag.item = i;
                g_drag.from = {g_mon.left + (LONG)(i->x + i->w / 2), g_mon.bottom - 30};
                break;
            }
        DockDragMove({g_drag.from.x + 90, g_drag.from.y});
        Confere(g_drag.on && g_drag.ghost.hwnd && !PeekShowing(), "o arraste não começou");
        DockDragMove({g_drag.from.x, g_mon.top + 100});
    });
    Sleep(60);
    On("cancela", [] {
        DockDragCancel();
        Confere(!g_drag.item && !g_drag.ghost.hwnd, "o arraste não terminou");
        g_noteApps[1] = D.items[1]->app ? D.items[1]->app->aumid : L"";
        BadgeApply();
        g_noteApps.clear();
        BadgeApply();
        DropEnter({L"C:\\Exemplo\\arquivo.txt"});
        DropOver({g_mon.left + (LONG)(D.items.back()->x + 5), g_mon.bottom - 30}, DROPEFFECT_MOVE);
        DropLeave();
    });
    falso::S().deOutros.erase(app);
    On("fecha", [app] {
        g_resolved.erase(app);
        RefreshDock();
        Confere(!PeekShowing(), "a prévia continuou sem janelas");
    });
}

inline void Rodada() {
    On("iniciar", [] { ToggleStart(false); });
    Sleep(120);
    On("busca", [] {
        Confere(N.p.Open(), "o Iniciar não abriu");
        N.q.Set(L"ca");
        Search();
        N.p.Paint();
        N.all = true;
        N.q.Set(L"");
        Search();
        N.p.Paint();
        ScrollTo(200);
    });
    Sleep(150);
    On("fecha", [] { CloseStart(); N.closedAt = 0; });
    On("spot", [] { ToggleStart(true); });
    Sleep(100);
    On("fecha", [] { CloseStart(); N.closedAt = 0; });
    for (int p : {PAGE_MAIN, PAGE_WIFI, PAGE_BLUETOOTH, PAGE_SOUND, PAGE_BATTERY, PAGE_CALENDAR, PAGE_WEATHER}) {
        On("central", [p] { ToggleControl(p, p == PAGE_WEATHER ? FROM_WEATHER : B_CONTROL); });  // os dados chegam das leituras falsas
        Sleep(60);
        On("fecha", [p] {
            Confere(Q.p.Open(), "a página %d da Central não abriu", p);
            CloseControl();
            Q.closedAt = 0;
        });
    }
    // A senha do Wi-Fi: abre o campo, digita sem enviar e fecha.
    On("central", [] {
        ToggleControl(PAGE_WIFI, B_CONTROL);
        Ui::Network rede;
        rede.ssid = L"Vizinho 5G";
        rede.secure = true;
        rede.auth = AUTH_WPA2;
        AskKey(rede);
        for (wchar_t c : std::wstring(L"senha-de-teste"))
            SendMessageW(Q.p.win.hwnd, WM_CHAR, c, 0);
    });
    Sleep(60);
    On("fecha", [] {
        Confere(Q.p.Open() && Q.page == PAGE_WIFIKEY && g_key.key.n == 14, "o campo da senha do Wi-Fi não abriu");
        CloseControl();
        Confere(!g_key.key.n, "a senha ficou depois de fechar o painel");
        Q.closedAt = 0;
    });
    for (int m : {B_LOGO, B_APP, B_FILE, B_EDIT, B_VIEW, B_GO, B_WINDOW, B_HELP}) {
        On("menu", [m] { OpenBarMenu(m); });
        Sleep(20);
        On("fecha", [] { ClosePopup(); });
    }
    On("osd", [] { ShowOsd(); });
    Sleep(40);
    On("alerta", [] { ConfirmPower(true); });
    Sleep(40);
    On("fecha", [] { g_alert.Close(); });
    // A ilha: volume, cartão aberto e fechado.
    On("ilha", [] { IslandVolume(); });
    Sleep(60);
    On("ilha", [] {
        g_island.Dismiss(GetTickCount64());
        g_island.Expand(true, GetTickCount64());
        IslandUpdate(false);
    });
    Sleep(60);
    On("ilha", [] {
        g_island.Expand(false, GetTickCount64());
        IslandUpdate(false);
    });
    On("sobre", [] { OpenAbout(); });
    Sleep(80);
    On("fecha", [] { A.win.Destroy(); });
    NoDock();
}

inline int Rodar(const wchar_t* mod) {
    // Como no mod, tudo em pixels reais; o gancho de teste usa o contexto de quem o instalou.
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    falso::DefinirModoEscuro(false);
    falso::S().tela = {0, 0, 1366, 768};
    ambiente::Opcoes(mod);
    falso::Definir("appearance", "windows");
    falso::S().animacoes = true;  // o caminho com movimento é o que a maioria usa
    ficticio::Apps();
    ambiente::SistemaFalso();  // nenhum rádio, som ou tocador de verdade é consultado
    // Uma lista de apps lenta e um Dock sem ícones carregados, como logo depois de ligar.
    ambiente::C().apps = ficticio::Lista();
    for (auto& i : ambiente::C().apps.byAumid)
        i.second->icon = nullptr;
    Db = {};
    ambiente::C().atrasoApps = 2500;
    ambiente::C().semResposta = {L"exemplo.navegador"};
    g_prontas = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    CreateThread(nullptr, 0, Falsas, nullptr, 0, nullptr);
    WaitForSingleObject(g_prontas, 5000);
    HWND barra = FindWindowW(L"Shell_TrayWnd", nullptr);
    Confere(barra && IsWindowVisible(barra), "a barra de tarefas de mentira não foi criada");

    ULONGLONG t0 = GetTickCount64();
    Confere(WhTool_ModInit(), "WhTool_ModInit falhou");
    g_tid = GetThreadId(g_thread);
    for (int i = 0; i < 400 && !(g_ctl && B.win.hwnd && g_keyThread); i++)
        Sleep(25);
    ULONGLONG barraEm = GetTickCount64() - t0;
    Confere(barraEm < 2000 && !D.win.hwnd && IsWindowVisible(barra), "a barra de menus não esperou a lista de apps: %llu ms, Dock %d", barraEm, !!D.win.hwnd);
    for (int i = 0; i < 400 && !D.win.hwnd; i++)
        Sleep(25);
    fprintf(stderr, "  barra em %llu ms, Dock em %llu ms\n", barraEm, GetTickCount64() - t0);
    Confere(B.win.hwnd && D.win.hwnd, "a barra e o Dock não apareceram");
    Sleep(1500);
    // A lista de apps vem vazia do sistema falso: entra a de demonstração.
    falso::GanchoDeTeste(Gancho, g_tid);
    Confere(falso::A().energia && falso::A().rede && falso::A().aparelhos, "a interface não pediu os avisos do Windows");
    On("icones", [] {
        int prontos = 0, sem = 0;
        for (auto& i : D.items)
            if (i->app && !KnownApp(i->app->key))  // os de desenho próprio não pedem ícone
                (i->app->icon ? prontos : sem)++;
        // Só o que não responde fica sem ícone.
        Confere(prontos >= 3 && sem == 1 && D.items.size() > 10, "ícones do Dock: %d prontos, %d sem", prontos, sem);
    });
    On("apps", [] {
        ficticio::Apps();
        LoadStartPins();
        RefreshDock();
    });
    Confere(!IsWindowVisible(barra), "a barra de tarefas não foi ocultada");
    Confere(falso::S().barrasRegistradas >= 2, "a barra e o Dock não reservaram espaço");

    Teclas();
    Volume();
    Ilha();
    Notificacoes();
    Fixados();

    Recursos base{};
    for (int r = 1; r <= 8; r++) {
        Rodada();
        if (r == 2) {  // um segundo monitor é ligado, usado e desligado
            On("telas", [] {
                falso::S().outras = {{RECT{1366, 0, 3926, 1600}, 1.5f, L"TELA2"}};
                PostMessageW(g_ctl, WM_DISPLAYCHANGE, 32, MAKELPARAM(1366, 768));
            });
            Sleep(1500);
            On("telas", [] {
                Confere(Bars().size() == 2 && g_edges.size() == 1, "a segunda tela não ganhou barra e beirada do Dock");
                g_at = g_otherBars.empty() ? g_screens[0] : g_otherBars[0]->at;
                OpenBarMenu(B_LOGO);
            });
            On("telas", [] {
                falso::S().outras.clear();
                PostMessageW(g_ctl, WM_DISPLAYCHANGE, 32, MAKELPARAM(1366, 768));
            });
            Sleep(1500);
            On("telas", [] { Confere(Bars().size() == 1 && g_edges.empty() && !P.win.hwnd && falso::S().barras.size() <= 2, "sobrou algo da segunda tela"); });
        }
        if (r == 3) {
            WhTool_ModSettingsChanged();
            Sleep(800);
            On("apps", [] {
                ficticio::Apps();
                LoadStartPins();
                RefreshDock();
            });
        }
        if (r == 4) {  // o Windows mudou para o modo escuro
            On("tema", [] { ToggleStart(false); });
            On("tema", [] {
                falso::DefinirModoEscuro(true);
                SendMessageW(g_ctl, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet");
                Confere(T.dark, "o modo escuro não foi aplicado");
                CloseStart();
                N.closedAt = 0;
            });
        }
        if (r == 5) {
            falso::S().animacoes = false;  // "reduzir animações"
        }
        Fechar();
        Sleep(300);
        Recursos m = Medir();
        if (getenv("MACUI_LOG"))
            fprintf(stderr, "  rodada %d: %zu MB, GDI %lu, USER %lu, identificadores %lu, janelas %d\n", r, m.mb, m.gdi, m.user, m.handles, m.janelas);
        if (r == 4)
            base = m;
        if (r == 8) {
            fprintf(stderr, "  rodadas 4 a 8: %zu -> %zu MB, GDI %lu -> %lu, USER %lu -> %lu, janelas %d -> %d\n", base.mb, m.mb, base.gdi, m.gdi,
                    base.user, m.user, base.janelas, m.janelas);
            Confere(m.gdi <= base.gdi + 10 && m.user <= base.user + 10, "objetos do Windows acumulando");
            Confere(m.janelas <= base.janelas, "janelas sobrando");
            Confere(m.mb <= base.mb + 25, "memória acumulando");
        }
    }

    HWND controle = g_ctl;
    t0 = GetTickCount64();
    WhTool_ModUninit();
    fprintf(stderr, "  encerrou em %llu ms\n", GetTickCount64() - t0);
    Confere(!IsWindow(controle), "a janela de controle continuou viva");
    auto& av = falso::A();
    Confere(!ambiente::C().vigiaAvisos && !g_noteWatching, "a vigia das notificações continuou ligada");
    Confere(!av.sessao && !ambiente::C().vigiaMidia && !ambiente::C().vigiaAparelhos, "avisos da ilha sem desfazer: sessão %d, mídia %d, aparelhos %d", av.sessao,
            ambiente::C().vigiaMidia.load(), ambiente::C().vigiaAparelhos.load());
    Confere(!av.energia && !av.rede && !av.aparelhos && av.volume.empty() && av.saida.empty() && !ambiente::C().vigias,
            "avisos do Windows sem desfazer: energia %d, rede %d, aparelhos %d, volume %zu, saída %zu, rádio %d", av.energia, av.rede, av.aparelhos,
            av.volume.size(), av.saida.size(), ambiente::C().vigias.load());
    Confere(IsWindowVisible(barra), "a barra de tarefas não voltou");
    Confere(falso::S().barrasRegistradas == falso::S().barrasRemovidas, "espaço reservado sobrando: %d registros, %d remoções", falso::S().barrasRegistradas,
            falso::S().barrasRemovidas);
    // Nada disto pode ter sido tentado durante o teste.
    for (auto& e : falso::S().efeitos) {
        bool proibido = false;
        for (PCWSTR p : {L"abrir ", L"desligar", L"suspender", L"bloquear", L"Lixeira", L"criar processo", L"papel de parede"})
            proibido |= e.find(p) != e.npos;
        Confere(!proibido, "o mod tentou: %ls", e.c_str());
    }
    fprintf(stderr, "  teste de uso: %d falha(s)\n", g_falhas);
    return g_falhas ? 1 : 0;
}

}  // namespace uso
