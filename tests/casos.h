// Casos sobre as funções do mod: busca, datas e leitura das configurações.
//
// Para acrescentar um, escreva um CASO(nome) e use IGUAL ou CONFERE. Cada um começa com
// as opções padrão do mod, apps de demonstração, o relógio em 24/12/2026 14:07 e a
// interface sem janelas. Todos rodam em português e em inglês.
#pragma once

namespace casos {

using namespace Ui;

struct Caso {
    const char* nome;
    void (*f)();
};
inline std::vector<Caso>& Todos() {
    static std::vector<Caso> v;
    return v;
}
inline int g_falhas;
inline const wchar_t* g_mod;

struct Registro_ {
    Registro_(const char* n, void (*f)()) { Todos().push_back({n, f}); }
};
#define CASO(nome)                                  \
    static void nome();                             \
    static casos::Registro_ reg_##nome(#nome, nome); \
    static void nome()

inline std::wstring Texto(const std::wstring& s) { return s; }
inline std::wstring Texto(PCWSTR s) { return s ? s : L"(nulo)"; }
inline std::wstring Texto(bool v) { return v ? L"sim" : L"não"; }
template <class T>
std::wstring Texto(T v) {
    return std::to_wstring(v);
}

template <class A, class B>
void Igual(const A& obtido, const B& esperado, const char* expressao, int linha) {
    if (Texto(obtido) == Texto(esperado))
        return;
    g_falhas++;
    fwprintf(stderr, L"    linha %d: %hs\n      esperado: %s\n      obtido:   %s\n", linha, expressao, Texto(esperado).c_str(), Texto(obtido).c_str());
}
#define IGUAL(obtido, esperado) casos::Igual((obtido), (esperado), #obtido, __LINE__)
#define CONFERE(c) casos::Igual(!!(c), true, #c, __LINE__)

////////////////////////////////////////////////////////////////////////////////
// Busca

static void PrepararBusca() {
    LoadStartPins();  // monta a lista de apps em ordem, com os nomes normalizados
}

static std::vector<std::wstring> Buscar(PCWSTR q) {
    N.q.Set(q);
    Search();
    std::vector<std::wstring> v;
    for (auto& h : N.hits)
        v.push_back(h.title);
    g_searchGen++;  // dispensa a busca de arquivos
    return v;
}

static int Posicao(const std::vector<std::wstring>& v, const std::wstring& s) {
    auto i = std::find(v.begin(), v.end(), s);
    return i == v.end() ? -1 : (int)(i - v.begin());
}

CASO(busca_pontuacao) {
    IGUAL(Score(L"calculadora", L"calculadora"), 4);  // igual
    IGUAL(Score(L"calculadora", L"calc"), 3);         // começo
    IGUAL(Score(L"editor de texto", L"texto"), 2);    // começo de palavra
    IGUAL(Score(L"calculadora", L"lado"), 1);         // no meio
    IGUAL(Score(L"calculadora", L"xyz"), 0);
    IGUAL(Score(L"calculadora", L"calculadoras"), 0);
}

CASO(busca_sem_acentos) {
    IGUAL(Fold(L"Câmera e AÇÃO"), L"camera e acao");
    IGUAL(Fold(L""), L"");
    IGUAL(Fold(std::wstring(400, L'A')).size(), 250u);  // nomes enormes são cortados
}

CASO(busca_ordem_dos_apps) {
    PrepararBusca();
    auto v = Buscar(L"ca");
    // Começo do nome, em ordem alfabética.
    IGUAL(Posicao(v, Tr(L"Calculadora", L"Calculator")), 0);
    IGUAL(Posicao(v, Tr(L"Câmera", L"Camera")), 1);
    CONFERE(v.size() <= 7);
    // O desinstalador fica depois dos apps de verdade, mesmo com "ca" no começo de uma palavra.
    int extra = Posicao(v, Tr(L"Desinstalar Câmera Extra", L"Uninstall Extra Camera"));
    CONFERE(extra < 0 || extra > Posicao(v, Tr(L"Captura de Tela", L"Screen Capture")));
    IGUAL(N.sel, 0);
}

CASO(busca_ignora_acentos_e_maiusculas) {
    PrepararBusca();
    IGUAL(Posicao(Buscar(Tr(L"  MUSICA  ", L"  MUSIC  ")), Tr(L"Música", L"Music")), 0);
    IGUAL(Posicao(Buscar(Tr(L"relogio", L"clock")), Tr(L"Relógio", L"Clock")), 0);
}

CASO(busca_ajustes_por_palavra) {
    PrepararBusca();
    // "fone" não está no nome da página, só nas palavras dela.
    auto v = Buscar(Tr(L"fone", L"headphones"));
    CONFERE(Posicao(v, L"Bluetooth") >= 0);
    int i = Posicao(v, L"Bluetooth");
    if (i >= 0) {
        IGUAL(N.hits[i].kind, Tr(L"Ajustes", L"Settings"));
        IGUAL(N.hits[i].target, L"ms-settings:bluetooth");
    }
    // Com duas letras, só o nome conta.
    IGUAL(Posicao(Buscar(L"fo"), L"Bluetooth"), -1);
    // Nome inteiro da página vem antes do que só o contém.
    IGUAL(Posicao(Buscar(L"mouse"), L"Mouse"), 0);
}

CASO(busca_web_e_vazia) {
    PrepararBusca();
    Buscar(L"qqqzzz");
    auto r = Results();
    IGUAL(r.size(), 1u);
    IGUAL(r[0].kind, L"Web");
    IGUAL(r[0].title, Tr(L"Buscar “qqqzzz” na Web", L"Search the web for “qqqzzz”"));
    Buscar(L"   ");
    IGUAL(N.sel, -1);
    IGUAL(N.hits.size(), 0u);
}

////////////////////////////////////////////////////////////////////////////////
// Datas e calendário

static SYSTEMTIME Em(int ano, int mes, int dia, int hora = 12, int minuto = 0) {
    FILETIME f;
    SYSTEMTIME t{(WORD)ano, (WORD)mes, 0, (WORD)dia, (WORD)hora, (WORD)minuto, 0, 0};
    SystemTimeToFileTime(&t, &f);
    FileTimeToSystemTime(&f, &t);  // calcula o dia da semana
    return t;
}

CASO(datas_dias_no_mes) {
    IGUAL(DaysIn(2026, 12), 31);
    IGUAL(DaysIn(2027, 2), 28);
    IGUAL(DaysIn(2024, 2), 29);
    IGUAL(DaysIn(2000, 2), 29);
    IGUAL(DaysIn(2100, 2), 28);
    IGUAL(DaysIn(2027, 4), 30);
}

CASO(datas_relogio_da_barra) {
    falso::S().agora = Em(2026, 12, 24, 14, 7);
    IGUAL(ClockText(), Tr(L"Qui 24 de dez    14:07", L"Thu Dec 24    2:07 PM"));
    falso::S().agora = Em(2027, 1, 1, 0, 5);
    IGUAL(ClockText(), Tr(L"Sex 1 de jan    00:05", L"Fri Jan 1    12:05 AM"));
}

CASO(datas_por_extenso_seguem_a_regiao) {
    SYSTEMTIME t = Em(2026, 12, 24);
    IGUAL(DateText(t, L"dddd", L"dddd", L"dddd"), Tr(L"Quinta-feira", L"Thursday"));
    IGUAL(DateText(t, L"d 'de' MMMM", L"MMMM d", L"d MMMM"), Tr(L"24 de dezembro", L"December 24"));
    if (!g_portuguese) {
        falso::S().regiao = L"en-GB";  // o dia antes do mês
        IGUAL(DateText(t, L"d 'de' MMMM", L"MMMM d", L"d MMMM"), L"24 December");
        IGUAL(ClockText(), L"Thu 24 Dec    14:07");
    }
    // Região em outro idioma: os nomes continuam no idioma da interface.
    falso::S().regiao = L"de-DE";
    IGUAL(DateText(t, L"MMMM", L"MMMM", L"MMMM"), Tr(L"Dezembro", L"December"));
}

CASO(datas_iniciais_da_semana) {
    std::wstring s;
    for (int i = 0; i < 7; i++)
        s += WeekdayLetter(i);
    IGUAL(s, Tr(L"DSTQQSS", L"SMTWTFS"));
}

CASO(datas_dia_e_noite) {
    struct {
        int h, m;
        bool dia;
    } t[] = {{5, 59, false}, {6, 0, true}, {17, 59, true}, {18, 0, false}, {0, 0, false}};
    for (auto& i : t) {
        falso::S().agora = Em(2026, 12, 24, i.h, i.m);
        IGUAL(DayTime(), i.dia);
    }
    falso::S().agora = Em(2026, 12, 24, 20, 0);
    S.appearance = L"windows";
    IGUAL(WantedDark(), -1);
    S.appearance = L"dark";
    IGUAL(WantedDark(), 1);
    S.appearance = L"light";
    IGUAL(WantedDark(), 0);
    S.appearance = L"schedule";
    IGUAL(WantedDark(), 1);
    falso::S().agora = Em(2026, 12, 24, 10, 0);
    IGUAL(WantedDark(), 0);
}

// "Há 5 min", "Ontem"...: LoadRecent lê atalhos de verdade, em uma pasta só do teste.
CASO(datas_dos_itens_recentes) {
    WCHAR temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    std::wstring pasta = std::wstring(temp) + L"macui-teste-recentes-" + std::to_wstring(GetCurrentProcessId());
    std::wstring alvos = pasta + L"\\alvos", recentes = pasta + L"\\recentes";
    CreateDirectoryW(pasta.c_str(), nullptr);
    CreateDirectoryW(alvos.c_str(), nullptr);
    CreateDirectoryW(recentes.c_str(), nullptr);
    falso::S().recentes = recentes;
    falso::Registro().erase(falso::ChaveReg(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Start_TrackDocs"));
    struct {
        PCWSTR nome;
        int minutos;
        PCWSTR pt, en;
    } f[] = {{L"a.txt", 1, L"Agora", L"Now"},
             {L"b.txt", 5, L"Há 5 min", L"5 min ago"},
             {L"c.txt", 125, L"Há 2 h", L"2 h ago"},
             {L"d.txt", 30 * 60, L"Ontem", L"Yesterday"},
             {L"e.txt", 3 * 1440 + 10, L"Há 3 dias", L"3 days ago"}};
    FILETIME agora;
    SystemTimeToFileTime(&falso::S().agora, &agora);
    ULONGLONG base = (ULONGLONG)agora.dwHighDateTime << 32 | agora.dwLowDateTime;
    std::vector<std::wstring> criados;
    for (auto& i : f) {
        std::wstring alvo = alvos + L"\\" + i.nome, atalho = recentes + L"\\" + i.nome + L".lnk";
        CloseHandle(CreateFileW(alvo.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr));
        {
            com_ptr<IShellLinkW> l;
            winrt::check_hresult(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_ALL, IID_PPV_ARGS(l.put())));
            l->SetPath(alvo.c_str());
            winrt::check_hresult(l.as<IPersistFile>()->Save(atalho.c_str(), TRUE));
        }
        ULONGLONG v = base - (ULONGLONG)i.minutos * 600000000ull;
        FILETIME quando{(DWORD)v, (DWORD)(v >> 32)};
        HANDLE h = CreateFileW(atalho.c_str(), FILE_WRITE_ATTRIBUTES, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        SetFileTime(h, nullptr, nullptr, &quando);
        CloseHandle(h);
        criados.push_back(alvo);
        criados.push_back(atalho);
    }
    N.recent.clear();
    LoadRecent();
    for (int i = 0; i < 300 && N.recent.empty(); i++)
        ambiente::Esperar(20);
    IGUAL(N.recent.size(), 5u);
    for (size_t i = 0; i < N.recent.size() && i < 5; i++) {
        IGUAL(N.recent[i].name, f[i].nome);
        IGUAL(N.recent[i].when, Tr(f[i].pt, f[i].en));
    }
    for (auto& c : criados)
        DeleteFileW(c.c_str());
    RemoveDirectoryW(alvos.c_str());
    RemoveDirectoryW(recentes.c_str());
    RemoveDirectoryW(pasta.c_str());
}

////////////////////////////////////////////////////////////////////////////////
// Configurações

// Só os padrões do mod, sem as opções dos testes.
static void Padroes(std::initializer_list<std::pair<const char*, const char*>> mudancas = {}) {
    falso::CarregarPadroes(g_mod);
    for (auto& m : mudancas)
        falso::Definir(m.first, m.second);
    LoadSettings();
}

CASO(opcoes_padrao) {
    Padroes();
    IGUAL(S.appearance, L"windows");
    IGUAL(S.wallpaper, L"bloom");
    IGUAL(S.font, L"");
    IGUAL(S.dockMode, L"autohide");
    IGUAL(S.city, L"");
    IGUAL(S.barHeight, 34);
    IGUAL(S.iconSize, 40);
    IGUAL(S.magnification, 135);
    for (bool v : {S.hideTaskbar, S.menuBar, S.dock, S.indicators, S.startMenu, S.osd, S.runningApps, S.taskbarPins, S.weather, S.calendar})
        IGUAL(v, true);
    IGUAL(S.batteryPct, false);
    IGUAL(S.dockApps.size(), 1u);
    IGUAL(S.dockApps.empty() ? L"" : S.dockApps[0], L"start");
    IGUAL(S.aboutTagline, Tr(L"Windows 11 no estilo macOS", L"Windows 11, macOS style"));
}

CASO(opcoes_fora_dos_limites) {
    Padroes({{"menuBarHeight", "10"}, {"dockSize", "1"}, {"dockMagnification", "50"}});
    IGUAL(S.barHeight, 24);
    IGUAL(S.iconSize, 24);
    IGUAL(S.magnification, 100);
    Padroes({{"menuBarHeight", "999"}, {"dockSize", "999"}, {"dockMagnification", "999"}});
    IGUAL(S.barHeight, 60);
    IGUAL(S.iconSize, 128);
    IGUAL(S.magnification, 250);
}

CASO(opcoes_cidade_da_versao_anterior) {
    Padroes({{"weatherCity", "Rio de Janeiro"}});  // era o padrão: não conta como escolha
    IGUAL(S.city, L"");
    Padroes({{"weatherCity", "Curitiba"}});
    IGUAL(S.city, L"Curitiba");
    Padroes({{"weatherCity", "Curitiba"}, {"weatherLocation", "Recife"}});
    IGUAL(S.city, L"Recife");
}

CASO(opcoes_lista_do_dock) {
    Padroes({{"dockExtraApps", "[start, explorer, C:\\Exemplo\\app.exe]"}});
    IGUAL(S.dockApps.size(), 3u);
    IGUAL(S.dockApps.size() > 2 ? S.dockApps[2] : L"", L"C:\\Exemplo\\app.exe");
    Padroes({{"dockExtraApps", "[\"\"]"}});
    IGUAL(S.dockApps.size(), 0u);
}

CASO(opcoes_das_janelas) {
    falso::CarregarPadroes(g_mod);
    Win::LoadSettings();
    IGUAL(Win::g_set.light, (COLORREF)RGB(0xF6, 0xF7, 0xFA));
    IGUAL(Win::g_set.dark, (COLORREF)RGB(0x2B, 0x2D, 0x32));
    CONFERE(Win::g_set.title && Win::g_set.buttons && Win::g_set.menus && Win::g_set.explorer && Win::g_set.blueFolders);
    falso::Definir("lightColor", "#102030");
    falso::Definir("darkColor", "nada");
    falso::Definir("appButtonsExclude", "[Editor.EXE, outro.exe]");
    Win::LoadSettings();
    IGUAL(Win::g_set.light, (COLORREF)RGB(0x10, 0x20, 0x30));
    IGUAL(Win::g_set.dark, (COLORREF)RGB(0x2B, 0x2D, 0x32));  // inválida: volta ao padrão
    IGUAL(Win::g_set.keep.size(), 2u);
    IGUAL(Win::g_set.keep.empty() ? L"" : Win::g_set.keep[0], L"editor.exe");
}

CASO(opcoes_tema_do_windows) {
    falso::DefinirModoEscuro(false);
    LoadTheme();
    CONFERE(!T.dark && !SystemDark() && !AppsDark());
    falso::DefinirModoEscuro(true);
    LoadTheme();
    CONFERE(T.dark && SystemDark() && AppsDark());
}

////////////////////////////////////////////////////////////////////////////////
// Central de Controle: cada página lê o que mostra, e uma leitura lenta não atrasa o resto

// A interface e as filas de leitura de verdade, com o sistema falso atrás delas.
struct ComCentral {
    ComCentral() {
        CreateUi();
        StartWorkers();
    }
    ~ComCentral() {
        CloseControl();
        StopWorkers();
        DestroyUi();
    }
};

static void Abrir(int pagina) {
    CloseControl();
    Q.closedAt = 0;
    ToggleControl(pagina, B_CONTROL);
}

// Espera até `pronto` responder que sim, por no máximo `limite` ms. Devolve quanto demorou.
static DWORD Aguardar(DWORD limite, std::function<bool()> pronto) {
    ULONGLONG t = GetTickCount64();
    while (!pronto() && GetTickCount64() - t < limite)
        ambiente::Esperar(10);
    return (DWORD)(GetTickCount64() - t);
}

static std::wstring Lidas() {
    static const wchar_t* nomes[] = {L"wifi", L"redes", L"bt", L"aparelhos", L"avião", L"perturbe", L"brilho", L"som", L"mídia"};
    std::wstring r;
    for (int i = 0; i < PART_COUNT; i++)
        if (ambiente::C().leituras[i])
            r += std::wstring(r.empty() ? L"" : L" ") + nomes[i];
    ambiente::SistemaFalso();
    return r;
}

CASO(central_cada_pagina_le_o_que_mostra) {
    ComCentral ui;
    struct {
        int pagina;
        const wchar_t* le;
    } t[] = {{PAGE_MAIN, L"wifi bt avião perturbe brilho mídia"}, {PAGE_WIFI, L"wifi redes"},     {PAGE_BLUETOOTH, L"bt aparelhos"},
             {PAGE_SOUND, L"som"},                              {PAGE_BATTERY, L""},              {PAGE_CALENDAR, L""}};
    for (auto& i : t) {
        Abrir(i.pagina);
        ambiente::Esperar(300);
        IGUAL(Lidas(), i.le);
    }
    // Com o calendário aberto, nem a releitura periódica consulta nada.
    ambiente::Esperar(2800);
    IGUAL(Lidas(), L"");
    // Da página principal para uma interna, o que ela mostra é pedido na hora.
    Abrir(PAGE_MAIN);
    ambiente::Esperar(300);
    ambiente::SistemaFalso();
    GoPage(PAGE_BLUETOOTH);
    ambiente::Esperar(300);
    IGUAL(Lidas(), L"bt aparelhos");
}

CASO(central_bluetooth_lento_nao_atrasa_o_resto) {
    ComCentral ui;
    ambiente::C().atraso[PART_BT] = ambiente::C().atraso[PART_DEVICES] = 8000;
    Abrir(PAGE_MAIN);
    DWORD ms = Aguardar(3000, [] { return (Y.read & 1 << PART_WIFI) && (Y.read & 1 << PART_MEDIA); });
    CONFERE(ms < 1000);
    IGUAL(Y.ssid, L"Casa");
    CONFERE(!(Y.read & 1 << PART_BT));
    MediaCommand(1);  // pausar
    ms = Aguardar(3000, [] { return ambiente::C().midia[1] == 1; });
    CONFERE(ms < 500);
    ToggleWifi();
    ms = Aguardar(3000, [] { return !ambiente::C().wifi; });
    CONFERE(ms < 500);
    GoPage(PAGE_WIFI);
    ms = Aguardar(3000, [] { return (Y.read & 1 << PART_NETWORKS) != 0; });
    CONFERE(ms < 1000);
    // Mesmo com a leitura presa, a saída é imediata.
    ULONGLONG t = GetTickCount64();
    StopWorkers();
    CONFERE(GetTickCount64() - t < 1000);
}

CASO(central_leitura_atrasada_nao_desfaz_a_mudanca) {
    ComCentral ui;
    Abrir(PAGE_MAIN);
    Aguardar(3000, [] { return (Y.read & 1 << PART_WIFI) != 0; });
    CONFERE(Y.wifiOn);
    ambiente::C().atraso[PART_WIFI] = 600;
    RefreshSystem(false);  // uma leitura que ainda vai responder "ligado"
    ambiente::Esperar(100);
    ToggleWifi();
    bool voltou = false;
    Aguardar(2500, [&] {
        voltou |= Y.wifiOn;
        return false;
    });
    CONFERE(!voltou);
    CONFERE(!ambiente::C().wifi);
    // E o estado confirmado depois do comando chega à tela.
    ambiente::C().atraso[PART_WIFI] = 0;
    ambiente::C().wifi = true;  // como se o Windows não tivesse aceitado
    RefreshSystem(false);
    Aguardar(3000, [] { return Y.wifiOn; });
    CONFERE(Y.wifiOn);
}

CASO(central_espera_interrompivel) {
    namespace tp = winrt::Windows::System::Threading;
    StartWorkers();
    static std::atomic<int> desistiu;
    desistiu = 0;
    auto demorada = [](DWORD limite) {
        auto op = tp::ThreadPool::RunAsync([](auto&&) { Sleep(3000); });
        try {
            Await(op, limite);
        } catch (const winrt::hresult_canceled&) {
            desistiu++;
        }
    };
    ULONGLONG t = GetTickCount64();
    demorada(200);  // passou do prazo
    CONFERE(GetTickCount64() - t < 1500);
    IGUAL(desistiu.load(), 1);
    Job(LANE_DEVICES, [demorada] { demorada(20000); });  // o mod sai no meio da espera
    Sleep(100);
    t = GetTickCount64();
    StopWorkers();
    CONFERE(GetTickCount64() - t < 1000);
    IGUAL(desistiu.load(), 2);
    for (int i = 0; i < LANE_COUNT; i++)
        CONFERE(!g_lanes[i].thread);
}

////////////////////////////////////////////////////////////////////////////////
// Avisos do Windows, relógio e verificação lenta

// A interface com os avisos pedidos, sem as filas de leitura.
struct ComAvisos {
    ComAvisos() {
        CreateUi();
        StartNotices();
        ambiente::Esperar(50);
    }
    ~ComAvisos() {
        CloseControl();
        StopNotices();
        DestroyUi();
    }
};

static void Verificacao() { SendMessageW(g_ctl, WM_TIMER, TIMER_STATUS, 0); }

CASO(avisos_de_volume_e_saida) {
    ComAvisos ui;
    IGUAL(falso::A().volume.size(), 1u);
    IGUAL(B.volume, 58);
    falso::S().volume = 20;  // outro app mudou
    falso::AvisarVolume();
    Aguardar(1000, [] { return B.volume == 20; });
    IGUAL(B.volume, 20);
    CONFERE(!g_osd.Open());  // só as teclas abrem o indicador
    falso::S().mudo = true;
    falso::AvisarVolume();
    Aguardar(1000, [] { return B.muted; });
    CONFERE(B.muted);
    // Outra saída passa a ser a padrão: o volume dela aparece, e os pedidos não se acumulam.
    falso::S().volume = 70;
    falso::S().mudo = false;
    for (auto* s : std::vector(falso::A().saida))
        s->OnDefaultDeviceChanged(eRender, eMultimedia, L"outra");
    Aguardar(1000, [] { return B.volume == 70; });
    IGUAL(B.volume, 70);
    CONFERE(!B.muted);
    IGUAL(falso::A().volume.size(), 1u);
    IGUAL(falso::A().saida.size(), 1u);
}

CASO(avisos_de_energia) {
    ComAvisos ui;
    CONFERE(!B.charging);
    falso::S().naTomada = true;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    CONFERE(B.charging);  // na hora
    falso::S().bateria = 19;
    POWERBROADCAST_SETTING s{kBatteryLevel, 4, {19}};
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_POWERSETTINGCHANGE, (LPARAM)&s);
    IGUAL(B.battery, 19);
}

CASO(avisos_de_bluetooth) {
    ComAvisos ui;
    CONFERE(B.bt);
    CONFERE(falso::A().radio != nullptr);
    falso::S().bluetooth = false;
    if (falso::A().radio)
        falso::A().radio(nullptr, nullptr, CM_NOTIFY_ACTION_DEVICEINTERFACEREMOVAL, nullptr, 0);
    Aguardar(1000, [] { return !B.bt; });
    CONFERE(!B.bt);
    falso::S().bluetooth = true;
    PostNotice(WM_APP_BLUETOOTH);  // o aviso de rádio ligado
    Aguardar(1000, [] { return B.bt; });
    CONFERE(B.bt);
}

CASO(relogio_na_virada_do_minuto) {
    IGUAL(ClockDelay(Em(2026, 12, 24, 14, 7)), 60030u);
    SYSTEMTIME t = Em(2026, 12, 24, 14, 7);
    t.wSecond = 59;
    t.wMilliseconds = 999;
    IGUAL(ClockDelay(t), 31u);
    ComAvisos ui;
    t.wMilliseconds = 700;
    falso::S().agora = t;
    SendMessageW(g_ctl, WM_TIMECHANGE, 0, 0);  // arma o temporizador a 330 ms da virada
    falso::S().agora = Em(2026, 12, 24, 14, 8);
    DWORD ms = Aguardar(2000, [] { return B.clock.find(Tr(L"14:08", L"2:08")) != std::wstring::npos; });
    CONFERE(ms > 150 && ms < 900);
}

CASO(relogio_depois_do_repouso_e_de_acertar_a_hora) {
    ComAvisos ui;
    auto mostra = [](PCWSTR pt, PCWSTR en) { return B.clock.find(Tr(pt, en)) != std::wstring::npos; };
    CONFERE(mostra(L"14:07", L"2:07"));
    falso::S().agora = Em(2026, 12, 24, 17, 30);
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0);
    CONFERE(mostra(L"17:30", L"5:30"));
    falso::S().agora = Em(2026, 12, 25, 9, 15);  // hora acertada, ou outro fuso
    SendMessageW(g_ctl, WM_TIMECHANGE, 0, 0);
    CONFERE(mostra(L"09:15", L"9:15"));
    IGUAL((int)B.day, 25);
    // A tela que apaga e volta, no repouso moderno.
    POWERBROADCAST_SETTING s{kDisplayState, 4, {0}};
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_POWERSETTINGCHANGE, (LPARAM)&s);
    falso::S().agora = Em(2026, 12, 25, 11, 0);
    s.Data[0] = 1;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_POWERSETTINGCHANGE, (LPARAM)&s);
    CONFERE(mostra(L"11:00", L"11:00"));
}

// O que o temporizador de 2 s fazia continua sendo feito, agora a cada 5 s.
CASO(verificacao_lenta_mantem_as_funcoes) {
    ComAvisos ui;
    CONFERE(kGuardMs <= 5000);

    HWND barra = MakeWindow(L"Shell_TrayWnd", DefWindowProcW, WS_EX_TOOLWINDOW, WS_POPUP, {0, 720, 1366, 768});
    ShowWindow(barra, SW_SHOWNOACTIVATE);
    g_showTaskbar = false;
    Verificacao();
    ambiente::Esperar(30);
    CONFERE(!IsWindowVisible(barra));
    DestroyWindow(barra);

    HWND app = ambiente::JanelaDeExemplo(L"Outro app");
    falso::S().emFoco = app;  // sem o aviso de troca de janela
    Verificacao();
    CONFERE(g_lastForeground == app);
    falso::S().emFoco = nullptr;
    DestroyWindow(app);

    // Volume e energia sem aviso: a garantia cobre em até meio minuto.
    falso::S().volume = 33;
    falso::S().naTomada = true;
    for (int i = 0; i < 6; i++)
        Verificacao();
    IGUAL(B.volume, 33);
    CONFERE(B.charging);

    ambiente::Esperar(100);
    falso::S().consultasLixeira = 0;
    for (int i = 0; i < 60; i++) {
        Verificacao();
        ambiente::Esperar(5);
    }
    ambiente::Esperar(200);
    CONFERE(falso::S().consultasLixeira >= 1);  // forçada a cada 20 verificações

    S.appearance = L"schedule";
    falso::DefinirModoEscuro(false);
    falso::S().agora = Em(2026, 12, 24, 17, 59);
    Verificacao();
    falso::S().efeitos.clear();
    falso::S().agora = Em(2026, 12, 24, 18, 0);
    SendMessageW(g_ctl, WM_TIMER, TIMER_CLOCK, 0);  // na virada do minuto
    Aguardar(2000, [] { return AppsDark(); });
    CONFERE(AppsDark() && SystemDark());
    falso::DefinirModoEscuro(false);
}

////////////////////////////////////////////////////////////////////////////////
// Aviso de versão nova

CASO(versao_comparada_numero_a_numero) {
    auto maior = [](PCWSTR a, PCWSTR b) {
        std::array<int, 4> x, y;
        return ParseVersion(a, x) && ParseVersion(b, y) && x > y;
    };
    CONFERE(maior(L"2.10", L"2.9"));
    CONFERE(maior(L"v3.0", L"2.99"));
    CONFERE(maior(L"2.5.1", L"2.5"));
    CONFERE(!maior(L"2.5", L"2.5.0"));
    CONFERE(!maior(L"2.4.4", L"2.5"));
    std::array<int, 4> v;
    for (PCWSTR ruim : {L"", L"v", L"2", L"2.", L".5", L"2..5", L"2.5-beta", L"2.5 ", L" 2.5", L"V2.5", L"1.2.3.4.5", L"123456.1", L"2.5/../..",
                        L"2.5?x=1", L"https://exemplo.com", L"-1.0", L"٢.٥"})
        CONFERE(!ParseVersion(ruim, v));
}

// Uma consulta, como a da virada do minuto, e espera a resposta ser tratada.
static void Consultar() {
    CheckUpdate();
    Aguardar(3000, [] { return !g_checking; });
}

struct ComConsulta {
    ComConsulta() {
        falso::R() = {};
        g_retryAt = 0;
        g_checking = false;
        StartWorkers();
    }
    ~ComConsulta() {
        StopWorkers();
        falso::R() = {};
    }
};

static std::wstring Guardado(PCWSTR nome) { return falso::Guardados()[nome]; }

CASO(versao_consulta_uma_vez_por_dia) {
    ComConsulta c;
    falso::R().status = 200;
    falso::R().corpo = R"({"tag_name":"v99.10","html_url":"https://exemplo.invalido/x","body":"calc.exe"})";
    Consultar();
    IGUAL(falso::R().pedidos.size(), 1u);
    IGUAL(falso::R().pedidos.at(0), L"https://api.github.com/repos/skylinedg/MacUI/releases/latest");
    IGUAL(Guardado(L"updateLatest"), L"99.10");
    IGUAL(NewVersion(), L"99.10");
    Consultar();  // ainda não passou um dia, mesmo depois de reiniciar o mod
    g_retryAt = 0;
    Consultar();
    IGUAL(falso::R().pedidos.size(), 1u);
    Wh_SetIntValue(L"updateCheckedAt", HoursNow() - 23);
    Consultar();
    IGUAL(falso::R().pedidos.size(), 1u);
    Wh_SetIntValue(L"updateCheckedAt", HoursNow() - 25);
    Consultar();
    IGUAL(falso::R().pedidos.size(), 2u);
    // Relógio que voltou muito no tempo não trava a consulta.
    Wh_SetIntValue(L"updateCheckedAt", HoursNow() + 24 * 400);
    Consultar();
    IGUAL(falso::R().pedidos.size(), 3u);
}

CASO(versao_sem_internet_tenta_de_novo_depois) {
    ComConsulta c;
    Consultar();
    IGUAL(falso::R().pedidos.size(), 1u);
    CONFERE(Guardado(L"updateCheckedAt").empty());  // não conta como a consulta do dia
    Consultar();
    IGUAL(falso::R().pedidos.size(), 1u);  // mas espera uma hora
    CONFERE(g_retryAt > GetTickCount64() + 3500000);
    g_retryAt = GetTickCount64();
    falso::R().status = 200;
    falso::R().corpo = R"({"tag_name":"v99.0"})";
    Consultar();
    IGUAL(NewVersion(), L"99.0");
}

CASO(versao_resposta_invalida_ou_recusada) {
    ComConsulta c;
    falso::Guardados()[L"updateLatest"] = L"99.1";
    struct {
        int status;
        const char* corpo;
    } ruins[] = {{403, R"({"message":"API rate limit exceeded"})"}, {404, R"({"tag_name":"v99.9"})"}, {500, "<html>"}, {200, ""},
                 {200, "<html>portal do hotel</html>"},           {200, "[1,2]"},                     {200, R"({"tag_name":5})"},
                 {200, R"({"tag_name":"v99.9 & calc"})"},          {200, R"({"tag_name":"99.9/../../outro"})"}, {200, "\xff\xfe\x00"}};
    for (auto& r : ruins) {
        falso::R().status = r.status;
        falso::R().corpo = r.corpo;
        Wh_SetIntValue(L"updateCheckedAt", 0);
        g_retryAt = 0;
        size_t antes = falso::R().pedidos.size();
        Consultar();
        IGUAL(falso::R().pedidos.size(), antes + 1);
        IGUAL(Guardado(L"updateLatest"), L"99.1");
        // Resposta sem versão conta como a do dia; recusa, como o limite de uso, só adia uma hora.
        bool recusada = r.status != 200;
        IGUAL(Guardado(L"updateCheckedAt") == L"0", recusada);
        IGUAL(g_retryAt > GetTickCount64() + 3500000, recusada);
        Consultar();
        IGUAL(falso::R().pedidos.size(), antes + 1);  // nos dois casos, não insiste
    }
}

static std::wstring MenuDoLogo() {
    std::wstring r;
    for (auto& i : BuildMenu(B_LOGO))
        r += i.text + L"|";
    return r;
}

CASO(versao_nova_no_menu_do_logo) {
    ComConsulta c;
    std::wstring antes = MenuDoLogo();
    CONFERE(antes.starts_with(Tr(L"Sobre o Windows|", L"About Windows|")));
    // (com WH_EDITING, o cabeçalho do Windhawk diz que a versão é outra: vale a que ele disser)
    for (PCWSTR v : {(PCWSTR)WH_MOD_VERSION, L"0.9", L"lixo"}) {
        falso::Guardados()[L"updateLatest"] = v;
        IGUAL(MenuDoLogo(), antes);
    }
    falso::Guardados()[L"updateLatest"] = L"99.0";
    Menu m = BuildMenu(B_LOGO);
    IGUAL(m.at(0).text, Tr(L"Versão 99.0 disponível…", L"Version 99.0 available…"));
    CONFERE(m.at(1).text.empty());  // separador
    falso::S().efeitos.clear();
    m.at(0).act();
    Aguardar(2000, [] { return !falso::S().efeitos.empty(); });
    ambiente::Esperar(50);
    IGUAL(falso::S().efeitos.size(), 1u);
    CONFERE(!falso::S().efeitos.empty() && falso::S().efeitos[0].find(L"https://github.com/skylinedg/MacUI/releases/tag/v99.0") != std::wstring::npos);
    // Desligada, a opção tira o aviso e a consulta.
    S.updateCheck = false;
    IGUAL(MenuDoLogo(), antes);
    Consultar();
    IGUAL(falso::R().pedidos.size(), 0u);
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: a fila, sem relógio nem desenho

static IslandEvent Aviso(Notice tipo, PCWSTR grupo, DWORD ms = 4000) {
    IslandEvent e;
    e.kind = tipo;
    e.group = grupo;
    e.ms = ms;
    return e;
}

// O grupo do aviso à mostra, ou vazio.
static std::wstring NaTela(const IslandQueue& q) { return q.now ? q.now->group : L""; }

static std::wstring Esperando(const IslandQueue& q) {
    std::wstring r;
    for (auto& e : q.waiting)
        r += e.group;
    return r;
}

CASO(ilha_fila_prioridade) {
    IslandQueue q;
    q.Publish(Aviso(Notice::Device, L"a"), 1000);
    q.Publish(Aviso(Notice::Alert, L"b"), 1100);  // passa à frente
    IGUAL(NaTela(q), L"b");
    q.Publish(Aviso(Notice::Notification, L"c"), 1200);  // menos importante: espera
    IGUAL(NaTela(q), L"b");
    q.Publish(Aviso(Notice::User, L"v", 1600), 1300);  // a ação da pessoa passa de tudo
    IGUAL(NaTela(q), L"v");
    IGUAL(Esperando(q), L"bca");  // alerta, notificação, aparelho
}

CASO(ilha_fila_interrupcao) {
    IslandQueue q;
    q.Publish(Aviso(Notice::Device, L"a"), 1000);
    q.Publish(Aviso(Notice::Notification, L"n", 2000), 2000);
    IGUAL(q.waiting.at(0).ms, 3000u);  // volta pelo tempo que faltava
    q.Advance(4000);
    IGUAL(NaTela(q), L"a");
    IGUAL(q.until, 7000u);
    // Faltando menos que o mínimo, volta por 1,5 s; quase no fim, não volta.
    q = {};
    q.Publish(Aviso(Notice::Device, L"a"), 1000);
    q.Publish(Aviso(Notice::Notification, L"n"), 4200);
    IGUAL(q.waiting.at(0).ms, 1500u);
    q = {};
    q.Publish(Aviso(Notice::Device, L"a"), 1000);
    q.Publish(Aviso(Notice::Notification, L"n"), 4700);
    IGUAL(q.waiting.size(), 0u);
}

CASO(ilha_fila_avisos_seguidos) {
    IslandQueue q;
    q.Publish(Aviso(Notice::Notification, L"a", 2000), 0);
    q.Publish(Aviso(Notice::Notification, L"b", 3000), 100);
    q.Publish(Aviso(Notice::Notification, L"c", 1000), 200);
    q.Advance(1999);
    IGUAL(NaTela(q), L"a");
    q.Advance(2000);
    IGUAL(NaTela(q), L"b");  // na ordem de chegada, cada um com o seu tempo
    IGUAL(q.until, 5000u);
    q.Advance(5000);
    IGUAL(NaTela(q), L"c");
    q.Advance(6000);
    CONFERE(!q.now);
}

CASO(ilha_fila_agrupa_por_app) {
    IslandQueue q;
    q.Publish(Aviso(Notice::Notification, L"correio"), 0);
    q.Publish(Aviso(Notice::Notification, L"correio"), 3000);
    IGUAL(q.now->count, 2);  // o que está à mostra conta mais um e fica mais
    IGUAL(q.until, 7000u);
    q.Publish(Aviso(Notice::Notification, L"agenda"), 3100);
    q.Publish(Aviso(Notice::Notification, L"agenda"), 3200);
    IGUAL(q.waiting.size(), 1u);  // o que espera também se junta
    IGUAL(q.waiting.at(0).count, 2);
    // Sem grupo, cada um é um.
    q = {};
    q.Publish(Aviso(Notice::Notification, L""), 0);
    q.Publish(Aviso(Notice::Notification, L""), 1);
    IGUAL(q.waiting.size(), 1u);
    IGUAL(q.now->count, 1);
}

CASO(ilha_fila_duracao_e_mouse) {
    IslandQueue q;
    q.Publish(Aviso(Notice::User, L"v", 1600), 1000);
    IGUAL(q.Due(1000), 2600u);
    q.Advance(2599);
    CONFERE(q.now);
    q.Hover(true, 2599);
    IGUAL(q.Due(2599), 0u);  // com o mouse em cima, não há prazo
    q.Advance(9000);
    CONFERE(q.now);
    q.Hover(false, 9000);
    IGUAL(q.Due(9000), 10500u);
    q.Advance(10499);
    CONFERE(q.now);
    q.Advance(10500);
    CONFERE(!q.now);
}

CASO(ilha_fila_volta_a_atividade_continua) {
    IslandQueue q;
    IGUAL((int)q.View(0, false), (int)IslandView::Hidden);
    IGUAL((int)q.View(0, true), (int)IslandView::Idle);
    q.Media(true, false, 0);  // pausada e nunca ouvida: não aparece
    IGUAL((int)q.View(0, false), (int)IslandView::Hidden);
    q.Media(true, true, 100);
    IGUAL((int)q.View(100, false), (int)IslandView::Compact);
    q.Publish(Aviso(Notice::User, L"v", 1600), 200);
    IGUAL((int)q.View(200, false), (int)IslandView::Event);
    q.Advance(1800);
    IGUAL((int)q.View(1800, false), (int)IslandView::Compact);
    // Pausada, fica mais 30 s.
    q.Media(true, false, 2000);
    IGUAL((int)q.View(31999, false), (int)IslandView::Compact);
    IGUAL(q.Due(2000), 32000u);
    IGUAL((int)q.View(32000, false), (int)IslandView::Hidden);
    // Fechada depois de já ter sumido: não reaparece.
    q.Media(false, false, 40000);
    IGUAL((int)q.View(40000, false), (int)IslandView::Hidden);
    // O app que some tocando ainda vale por um instante, para a troca de faixa não piscar.
    q.Media(true, true, 50000);
    q.Media(false, false, 51000);
    IGUAL((int)q.View(51600, false), (int)IslandView::Compact);
    q.Media(true, true, 51650);
    IGUAL((int)q.View(51650, false), (int)IslandView::Compact);
    q.Media(false, false, 52000);
    q.Advance(52700);
    IGUAL((int)q.View(52700, false), (int)IslandView::Hidden);
}

CASO(ilha_fila_cartao) {
    IslandQueue q;
    q.Expand(true, 0);  // sem música, não há cartão
    CONFERE(!q.expanded);
    q.Media(true, true, 0);
    q.Expand(true, 0);
    IGUAL((int)q.View(0, false), (int)IslandView::Card);
    q.Publish(Aviso(Notice::Notification, L"n"), 100);  // espera: a pessoa usa os controles
    IGUAL((int)q.View(100, false), (int)IslandView::Card);
    q.Publish(Aviso(Notice::Alert, L"a", 1000), 200);  // o alerta cobre
    IGUAL(NaTela(q), L"a");
    q.Advance(1200);
    IGUAL((int)q.View(1200, false), (int)IslandView::Card);
    q.Expand(false, 2000);
    IGUAL(NaTela(q), L"n");
    // O que esperou demais é descartado.
    q = {};
    q.Media(true, true, 0);
    q.Expand(true, 0);
    q.Publish(Aviso(Notice::Notification, L"n"), 100);
    q.Expand(false, 100 + kStaleNotice + 1);
    CONFERE(!q.now);
}

CASO(ilha_fila_teto) {
    IslandQueue q;
    q.Publish(Aviso(Notice::Alert, L""), 0);
    for (int i = 0; i < 20; i++)
        q.Publish(Aviso(Notice::Device, std::to_wstring(i).c_str()), 1 + i);
    q.Publish(Aviso(Notice::Notification, L"n"), 40);
    IGUAL(q.waiting.size(), kMaxWaiting);
    IGUAL(q.waiting.front().group, L"n");
    IGUAL(q.waiting.back().group, L"19");  // saem os aparelhos mais antigos
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: na interface

// A interface com as filas e os avisos, como no mod.
struct ComIlha {
    ComIlha() {
        CreateUi();
        StartWorkers();
        StartNotices();
        ambiente::Esperar(80);
    }
    ~ComIlha() {
        CloseControl();
        ClosePopup();
        StopWorkers();
        StopNotices();
        DestroyUi();
    }
};

static bool Vista(IslandView v) {
    Aguardar(3000, [v] { return I.view == v; });
    return I.view == v;
}

CASO(ilha_volume_pelas_teclas) {
    ambiente::C().semMidia = true;
    ComIlha ui;
    CONFERE(I.win && I.input);
    IGUAL((int)I.view, (int)IslandView::Hidden);
    ULONGLONG tecla = GetTickCount64();  // o aviso dura a partir da tecla, não do fim do desenho
    VolumeKey(1);
    IGUAL((int)I.view, (int)IslandView::Event);
    CONFERE(!g_osd.Open());  // o indicador antigo dá lugar ao da ilha
    IGUAL(falso::S().volume, 60);
    CONFERE(IsWindowVisible(I.win) && IsWindowVisible(I.input));
    Aguardar(4000, [] { return I.view == IslandView::Hidden; });
    ULONGLONG ms = GetTickCount64() - tecla;
    CONFERE(ms >= 1500 && ms < 3000);
    Aguardar(1000, [] { return !IsWindowVisible(I.win); });
    CONFERE(!IsWindowVisible(I.win) && !IsWindowVisible(I.input));
    // Outro app muda o volume: o ícone da barra muda, e nada se abre.
    falso::S().volume = 20;
    falso::AvisarVolume();
    Aguardar(1000, [] { return B.volume == 20; });
    ambiente::Esperar(50);
    IGUAL((int)I.view, (int)IslandView::Hidden);
    CONFERE(!g_osd.Open());
}

CASO(ilha_desligada_o_indicador_e_o_de_antes) {
    ambiente::C().semMidia = true;
    for (PCSTR opcao : {"island", "menuBar"}) {
        falso::Definir(opcao, "false");
        LoadSettings();
        {
            ComIlha ui;
            CONFERE(!I.win && !I.input);
            VolumeKey(1);
            CONFERE(g_osd.Open());
            CloseOsd();
            IGUAL((int)ambiente::C().vigiaMidia, 0);
        }
        falso::Definir(opcao, "true");
        LoadSettings();
    }
}

CASO(ilha_midia_pelos_avisos) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    IGUAL(g_track.title, Tr(L"Canção de Exemplo", L"Example Song"));
    IGUAL((int)ambiente::C().vigiaMidia, 1);
    int lidas = ambiente::C().leituras[PART_MEDIA];
    ambiente::Esperar(600);  // parada: nenhuma consulta
    IGUAL((int)ambiente::C().leituras[PART_MEDIA], lidas);
    ambiente::C().tocando = false;
    PostNotice(WM_APP_MEDIA);
    Aguardar(2000, [] { return !g_island.playing; });
    IGUAL((int)I.view, (int)IslandView::Compact);  // pausada há pouco continua à mão
    ambiente::C().semMidia = true;
    PostNotice(WM_APP_MEDIA);
    CONFERE(Vista(IslandView::Hidden));
}

CASO(ilha_sem_titulo_e_texto_estranho) {
    ComIlha ui;
    SysState s;
    s.session = s.playing = true;
    IslandMedia(s);
    IslandUpdate(true);
    IGUAL(g_track.title, Tr(L"Mídia em reprodução", L"Now Playing"));
    IGUAL((int)I.view, (int)IslandView::Compact);
    s.media = true;
    s.title = L"uma\r\nfaixa\tcom quebras" + std::wstring(500, L'x');
    IslandMedia(s);
    IGUAL(g_track.title.size(), 200u);
    CONFERE(g_track.title.find(L'\n') == std::wstring::npos && g_track.title.find(L'\t') == std::wstring::npos);
}

CASO(ilha_troca_de_sessao) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    std::wstring chave = I.key;
    SysState s = ficticio::Sistema();
    s.title = L"Outra faixa";
    s.artist = L"Outro app";
    s.source = L"Outro.App";
    s.art = nullptr;  // e sem capa: a do app anterior não pode ficar
    IslandMedia(s);
    IslandUpdate(true);
    IGUAL(g_track.title, L"Outra faixa");
    IGUAL(g_track.source, L"Outro.App");
    CONFERE(!g_track.art);
    CONFERE(I.key != chave);  // o conteúdo novo aparece enquanto o antigo some
    IGUAL((int)I.view, (int)IslandView::Compact);
    // O outro está pausado: assume o lugar e fica os mesmos 30 s.
    s.playing = false;
    IslandMedia(s);
    IslandUpdate(true);
    CONFERE(!g_island.playing && g_island.MediaVisible(GetTickCount64()));
}

CASO(ilha_cartao_e_comandos) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    g_island.Expand(true, GetTickCount64());
    IslandUpdate(false);
    IGUAL((int)I.view, (int)IslandView::Card);
    IGUAL(I.regs.size(), 3u);
    for (int i = 0; i < 3; i++)
        I.regs.at(i).click();
    Aguardar(1000, [] { return ambiente::C().midia[0] && ambiente::C().midia[1] && ambiente::C().midia[2]; });
    for (int i = 0; i < 3; i++)
        IGUAL((int)ambiente::C().midia[i], 1);
    CONFERE(!g_island.playing);  // o botão muda na hora
    // Um menu ou a Central fecham o cartão.
    ToggleControl(PAGE_MAIN, B_CONTROL);
    CONFERE(!g_island.expanded);
    IGUAL((int)I.view, (int)IslandView::Compact);
    VolumeKey(1);  // com o controle de som à vista, a ilha não repete
    CONFERE(!g_island.now);
    CloseControl();
    // Aviso de volume aberto: a Central o fecha.
    VolumeKey(1);
    CONFERE(g_island.now);
    Q.closedAt = 0;
    ToggleControl(PAGE_MAIN, B_CONTROL);
    CONFERE(!g_island.now);
}

CASO(ilha_tela_cheia_e_bloqueada) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    IGUAL(falso::A().sessao, 1);
    for (bool cheia : {true, false}) {
        if (cheia)
            g_fullscreen = true;
        else
            SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0);
        IslandUpdate(false);
        IGUAL((int)I.view, (int)IslandView::Hidden);
        CONFERE(!IsWindowVisible(I.win) && !IsWindowVisible(I.input));
        VolumeKey(1);  // nada aparece por cima
        CONFERE(!IsWindowVisible(I.win));
        g_island.Dismiss(GetTickCount64());
        if (cheia)
            g_fullscreen = false;
        else
            SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0);
        IslandUpdate(false);
        IGUAL((int)I.view, (int)IslandView::Compact);
        CONFERE(IsWindowVisible(I.win) && IsWindowVisible(I.input));
    }
}

CASO(ilha_sobrevive_a_recriacao) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    Rebuild();
    IGUAL((int)I.view, (int)IslandView::Compact);
    CONFERE(IsWindowVisible(I.win) && IsWindowVisible(I.input));
    IGUAL(g_track.title, Tr(L"Canção de Exemplo", L"Example Song"));
}

CASO(ilha_opcao_desligada_para_de_vigiar) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    falso::Definir("island", "false");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    CONFERE(!I.win);
    Aguardar(1000, [] { return !ambiente::C().vigiaMidia; });
    IGUAL((int)ambiente::C().vigiaMidia, 0);
    CONFERE(!g_island.media && g_track.title.empty());
    falso::Definir("island", "true");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    CONFERE(Vista(IslandView::Compact));
    IGUAL((int)ambiente::C().vigiaMidia, 1);
}

CASO(ilha_janela_do_mouse_do_tamanho_da_capsula) {
    ambiente::C().semMidia = true;
    falso::S().animacoes = true;  // com as molas
    ComIlha ui;
    VolumeKey(1);
    RECT meio{};
    GetWindowRect(I.input, &meio);
    Aguardar(1000, [] {
        RECT r;
        GetWindowRect(I.input, &r);
        return r.right - r.left == (int)(kIslandEvent * g_scale + .5f);
    });
    RECT fim;
    GetWindowRect(I.input, &fim);
    IGUAL(fim.right - fim.left, (LONG)(kIslandEvent * g_scale + .5f));
    CONFERE(meio.right - meio.left < fim.right - fim.left);  // cresceu junto
    IGUAL((fim.left + fim.right) / 2, (LONG)(g_mon.right / 2));
    CONFERE(GetWindowLongPtrW(I.win, GWL_EXSTYLE) & WS_EX_TRANSPARENT);
    CONFERE(GetWindowLongPtrW(I.input, GWL_EXSTYLE) & WS_EX_NOACTIVATE);
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: avisos do sistema. Primeiro as regras, com a hora informada pelo caso.
// Nomes de aparelhos, redes e unidades são inventados.

static const GUID kFone = {0x11111111, 0x1111, 0x1111, {1, 1, 1, 1, 1, 1, 1, 1}};
static const GUID kMouse = {0x22222222, 0x2222, 0x2222, {2, 2, 2, 2, 2, 2, 2, 2}};
static const GUID kRelogio = {0x33333333, 0x3333, 0x3333, {3, 3, 3, 3, 3, 3, 3, 3}};

static BtSignal Ponta(const wchar_t* id, bool le, bool conectado, const GUID& g, const wchar_t* nome = L"Fone de exemplo",
                      BtSignal::Kind tipo = BtSignal::Added) {
    BtSignal s{tipo, le, id};
    s.on = conectado;
    if (tipo == BtSignal::Added) {
        s.paired = true;
        s.container = g;
        s.name = nome;
        s.glyph = L"\uE7F6";
    }
    return s;
}
static BtSignal Muda(const wchar_t* id, bool le, bool conectado) {
    return Ponta(id, le, conectado, {}, L"", BtSignal::Updated);
}

// Regras já em uso: as listas iniciais terminaram.
static NoticeRules Regras() {
    NoticeRules r;
    r.Bluetooth({BtSignal::Listed, false}, 0);
    r.Bluetooth({BtSignal::Listed, true}, 0);
    return r;
}

// Os avisos que saíram, como "título|texto;", e a lista é esvaziada.
static std::wstring Saidas(NoticeRules& r) {
    std::wstring s;
    for (auto& e : r.out)
        s += e.title + L"|" + e.text + L";";
    r.out.clear();
    return s;
}

static std::wstring Aviso(const wchar_t* titulo, const wchar_t* pt, const wchar_t* en) {
    return std::wstring(titulo) + L"|" + Tr(pt, en) + L";";
}
static std::wstring Ligado(const wchar_t* nome) { return Aviso(nome, L"Conectado", L"Connected"); }
static std::wstring Desligado(const wchar_t* nome) { return Aviso(nome, L"Desconectado", L"Disconnected"); }

CASO(avisos_bluetooth_um_aparelho_em_duas_listas) {
    NoticeRules r = Regras();
    r.Bluetooth(Ponta(L"c1", false, true, kFone), 10000);
    r.Bluetooth(Ponta(L"l1", true, true, kFone), 10050);
    IGUAL(Saidas(r), Ligado(L"Fone de exemplo"));
    // Uma das duas cai e a outra continua: o aparelho segue conectado.
    r.Bluetooth(Muda(L"l1", true, false), 20000);
    r.Advance(30000);
    IGUAL(Saidas(r), L"");
    r.Bluetooth(Muda(L"c1", false, false), 31000);
    r.Advance(31000 + kBtHold);
    IGUAL(Saidas(r), Desligado(L"Fone de exemplo"));
    IGUAL(r.Due(40000), 0u);
}

CASO(avisos_bluetooth_lista_inicial_nao_e_conexao) {
    NoticeRules r;
    r.Bluetooth(Ponta(L"c1", false, true, kFone), 100);
    r.Bluetooth({BtSignal::Listed, false}, 200);
    r.Bluetooth(Ponta(L"l1", true, true, kFone), 300);  // a outra lista ainda está chegando
    r.Bluetooth({BtSignal::Listed, true}, 400);
    r.Bluetooth(Muda(L"c1", false, true), 9000);
    IGUAL(Saidas(r), L"");
    // Depois das listas, um aparelho recém-pareado e conectado é notícia.
    r.Bluetooth(Ponta(L"c2", false, true, kMouse, L"Mouse de exemplo"), 10000);
    IGUAL(Saidas(r), Ligado(L"Mouse de exemplo"));
    // Quem apenas aparece na lista, sem conectar, não é.
    r.Bluetooth(Ponta(L"c3", false, false, kRelogio, L"Relógio de exemplo"), 11000);
    IGUAL(Saidas(r), L"");
}

CASO(avisos_bluetooth_reconexao_rapida_nao_repete) {
    NoticeRules r = Regras();
    r.Bluetooth(Ponta(L"c1", false, true, kFone), 1000);
    Saidas(r);
    for (ULONGLONG t = 5000; t < 20000; t += 1000) {
        r.Bluetooth(Muda(L"c1", false, false), t);
        r.Advance(t + 500);
        r.Bluetooth(Muda(L"c1", false, true), t + 600);
    }
    r.Advance(60000);
    IGUAL(Saidas(r), L"");
}

CASO(avisos_bluetooth_desligado_em_massa) {
    NoticeRules r = Regras();
    r.Bluetooth(Ponta(L"c1", false, true, kFone), 1000);
    r.Bluetooth(Ponta(L"c2", false, true, kMouse, L"Mouse de exemplo"), 1000);
    r.Bluetooth(Ponta(L"l3", true, true, kRelogio, L"Relógio de exemplo"), 1000);
    Saidas(r);
    r.Bluetooth(Muda(L"c1", false, false), 5000);
    r.Bluetooth(Muda(L"c2", false, false), 5000);
    r.Radio(false);  // o aviso do rádio chega no meio das despedidas
    r.Bluetooth(Muda(L"l3", true, false), 5100);
    r.Advance(5100 + kBtHold);
    IGUAL(Saidas(r), L"");
    CONFERE(std::any_of(r.retract.begin(), r.retract.end(), [](auto& a) { return a.first == L"bt:"; }));
}

CASO(avisos_bluetooth_pergunta_a_bateria_por_um_tempo) {
    NoticeRules r = Regras();
    r.Bluetooth(Ponta(L"c1", false, true, kFone), 1000);
    CONFERE(!r.out.empty() && r.out[0].about == GuidText(kFone) && r.out[0].level < 0);
    int perguntas = 0;
    for (ULONGLONG t = 1000; t < 60000; t += 100)
        perguntas += (int)r.DueAsks(t).size();
    IGUAL(perguntas, 1 + (int)std::size(kBatteryAsk));
    IGUAL(r.Due(60000), 0u);
}

CASO(avisos_energia_carregador) {
    NoticeRules r;
    r.Power(84, false, 0);  // como estava na partida
    IGUAL(Saidas(r), L"");
    r.Power(84, true, 10000);
    IGUAL(Saidas(r), Aviso(Tr(L"Carregador conectado", L"Charger connected"), L"Bateria em 84%", L"Battery at 84%"));
    // Mau contato: várias trocas seguidas não repetem o aviso.
    for (ULONGLONG t = 11000; t < 15000; t += 400)
        r.Power(84, t / 400 % 2, t);
    r.Power(84, true, 16000);
    r.Advance(30000);
    IGUAL(Saidas(r), L"");
    // Se no fim das trocas ficou diferente do que foi dito, um aviso só, depois.
    r.Power(84, false, 40000);
    IGUAL(Saidas(r), Aviso(Tr(L"Usando a bateria", L"On battery power"), L"Bateria em 84%", L"Battery at 84%"));
    r.Power(84, true, 41000);
    IGUAL(Saidas(r), L"");
    r.Advance(41000 + kPlugHold);
    IGUAL(Saidas(r), Aviso(Tr(L"Carregador conectado", L"Charger connected"), L"Bateria em 84%", L"Battery at 84%"));
}

CASO(avisos_energia_sem_bateria) {
    NoticeRules r;
    r.Power(-1, true, 0);
    r.Power(-1, false, 10000);
    r.Power(-1, true, 30000);
    r.Advance(60000);
    IGUAL(Saidas(r), L"");
}

static std::wstring Fraca() {
    return Aviso(Tr(L"Bateria fraca", L"Low battery"), L"Ligue o carregador", L"Plug in the charger");
}

CASO(avisos_energia_bateria_fraca_uma_vez_por_descarga) {
    NoticeRules r;
    r.Power(30, false, 0);
    ULONGLONG t = 10000;
    auto nivel = [&](int n, bool tomada = false) { r.Power(n, tomada, t += 20000); };
    nivel(20);
    CONFERE(!r.out.empty() && r.out.back().warn && r.out.back().level == 20);
    IGUAL(Saidas(r), Fraca());
    nivel(19);
    nivel(21);  // o medidor oscila em volta do limite
    nivel(20);
    IGUAL(Saidas(r), L"");
    nivel(10);
    CONFERE(!r.out.empty() && r.out.back().warn && r.out.back().level == 10);
    IGUAL(Saidas(r), Fraca());
    nivel(9);
    IGUAL(Saidas(r), L"");
    // O carregador retira o alerta; só uma carga acima dos limites o arma de novo.
    r.retract.clear();
    nivel(9, true);
    CONFERE(std::any_of(r.retract.begin(), r.retract.end(), [](auto& a) { return a.first == L"low"; }));
    Saidas(r);
    nivel(12, true);
    nivel(12);
    Saidas(r);
    nivel(10);
    CONFERE(!r.out.empty() && r.out.back().warn && r.out.back().level == 10);
    IGUAL(Saidas(r), Fraca());  // carregou acima de 10: esse limite voltou a valer
    nivel(40, true);
    nivel(40);
    Saidas(r);
    nivel(9);  // caiu direto: só o aviso mais grave
    CONFERE(!r.out.empty() && r.out.back().warn && r.out.back().level == 9);
    IGUAL(Saidas(r), Fraca());
}

CASO(avisos_energia_fraca_ao_tirar_da_tomada) {
    NoticeRules r;
    r.Power(15, true, 0);
    r.Power(15, false, 10000);
    CONFERE(!r.out.empty() && r.out.back().warn && r.out.back().level == 15);
    IGUAL(Saidas(r), Fraca());  // sem um segundo aviso de "usando a bateria"
    r.Advance(60000);
    IGUAL(Saidas(r), L"");
    // Já abaixo do limite na partida: o ícone da barra já mostra, sem aviso.
    NoticeRules partida;
    partida.Power(15, false, 0);
    partida.Power(14, false, 60000);
    IGUAL(Saidas(partida), L"");
    partida.Power(10, false, 90000);
    CONFERE(!partida.out.empty() && partida.out.back().warn && partida.out.back().level == 10);
    IGUAL(Saidas(partida), Fraca());
}

CASO(avisos_silencio_na_partida_e_depois_do_repouso) {
    NoticeRules r;
    r.Start(1000);
    r.Power(50, false, 1000);
    r.Bluetooth(Ponta(L"c1", false, false, kFone), 1100);
    r.Bluetooth(Ponta(L"c2", false, false, kMouse, L"Mouse de exemplo"), 1100);
    r.Bluetooth({BtSignal::Listed, false}, 1200);
    r.Bluetooth({BtSignal::Listed, true}, 1200);
    r.Bluetooth(Muda(L"c1", false, true), 2000);  // chega atrasado, ainda na partida
    r.Power(50, true, 3000);
    r.DriveIn(L'E', L"Pendrive de exemplo", 3500);
    r.Advance(60000);
    IGUAL(Saidas(r), L"");

    r.Sleep();
    r.Bluetooth(Muda(L"c1", false, false), 100000);
    r.DriveOut(L'E', 100000);
    r.Power(19, false, 3600000);
    r.Wake(3600000);
    r.Bluetooth(Muda(L"c1", false, true), 3605000);   // volta logo
    r.DriveIn(L'E', L"Pendrive de exemplo", 3615000);  // e a unidade também, um pouco depois
    r.Bluetooth(Muda(L"c1", false, false), 3616000);
    r.Bluetooth(Muda(L"c1", false, true), 3617000);
    r.Advance(3660000);
    IGUAL(Saidas(r), L"");
    // Passado o silêncio, o que é novo aparece: o mouse não estava conectado antes.
    r.Bluetooth(Muda(L"c2", false, true), 3700000);
    IGUAL(Saidas(r), Ligado(L"Mouse de exemplo"));
    // O limite cruzado durante o repouso não se perde: avisa passado o silêncio.
    r.Power(19, false, 3700000);
    CONFERE(!r.out.empty() && r.out.back().warn && r.out.back().level == 19);
    IGUAL(Saidas(r), Fraca());
}

CASO(avisos_voltar_do_repouso_muito_depois_e_noticia) {
    NoticeRules r = Regras();
    r.Bluetooth(Ponta(L"c1", false, true, kFone), 1000);
    Saidas(r);
    r.Sleep();
    r.Bluetooth(Muda(L"c1", false, false), 50000);
    r.Wake(100000);
    r.Bluetooth(Muda(L"c1", false, true), 100000 + kReturn + 1);
    IGUAL(Saidas(r), Ligado(L"Fone de exemplo"));
}

static AudioEnd Saida(const wchar_t* id, const wchar_t* nome, const GUID& g = {}) { return {id, nome, g}; }
static std::wstring Som(const wchar_t* nome) { return std::wstring(Tr(L"Saída de som", L"Sound output")) + L"|" + nome + L";"; }

CASO(avisos_saida_de_som_so_quando_muda) {
    NoticeRules r;
    r.Output(Saida(L"caixas", L"Alto-falantes"), 0);
    r.Output(Saida(L"caixas", L"Alto-falantes"), 10000);
    r.Advance(20000);
    IGUAL(Saidas(r), L"");
    r.Output(Saida(L"tela", L"Monitor"), 30000);
    r.Output(Saida(L"caixas", L"Alto-falantes"), 30200);  // voltou antes de assentar
    r.Advance(40000);
    IGUAL(Saidas(r), L"");
    r.Output(Saida(L"tela", L"Monitor"), 50000);
    r.Advance(50000 + kOutputSettle);
    IGUAL(Saidas(r), Som(L"Monitor"));
}

CASO(avisos_fone_nao_empilha_aparelho_e_saida) {
    NoticeRules r = Regras();
    r.Output(Saida(L"caixas", L"Alto-falantes"), 0);
    r.Bluetooth(Ponta(L"c1", false, false, kFone), 500);
    // A saída troca antes de o aparelho avisar, e depois.
    for (bool saidaAntes : {true, false}) {
        ULONGLONG t = saidaAntes ? 10000 : 100000;
        AudioEnd fone = Saida(L"fone", L"Fone de exemplo", kFone);
        if (saidaAntes)
            r.Output(fone, t);
        r.Bluetooth(Muda(L"c1", false, true), t + 200);
        if (!saidaAntes)
            r.Output(fone, t + 400);
        r.Advance(t + 20000);
        IGUAL(Saidas(r), Ligado(L"Fone de exemplo"));
        // E na volta: uma desconexão, sem um aviso de saída junto.
        r.Bluetooth(Muda(L"c1", false, false), t + 40000);
        r.Output(Saida(L"caixas", L"Alto-falantes"), t + 40100);
        r.Advance(t + 40100 + kOutputBt);
        r.Advance(t + 40000 + kBtHold);
        IGUAL(Saidas(r), Desligado(L"Fone de exemplo"));
    }
    // Sem os avisos de Bluetooth, a troca de saída aparece.
    r.showBt = false;
    r.Bluetooth(Muda(L"c1", false, true), 200000);
    r.Output(Saida(L"fone", L"Fone de exemplo", kFone), 200100);
    r.Advance(220000);
    IGUAL(Saidas(r), Som(L"Fone de exemplo"));
}

CASO(avisos_wifi_sem_piscar) {
    NoticeRules r;
    r.Link({false}, 0);
    r.Link({true, L"Rede de exemplo"}, 10000);
    r.Advance(10000 + kLinkUp);
    IGUAL(Saidas(r), Aviso(Tr(L"Wi-Fi conectado", L"Wi-Fi connected"), L"Rede de exemplo", L"Rede de exemplo"));
    // Troca de ponto de acesso: cai e volta à mesma rede.
    r.Link({false}, 20000);
    r.Link({true, L"Rede de exemplo"}, 22000);
    r.Link({true, L""}, 23000);  // ainda sem nome
    r.Advance(60000);
    IGUAL(Saidas(r), L"");
    r.Link({false}, 70000);
    r.Advance(70000 + kLinkDown - 1);
    IGUAL(Saidas(r), L"");
    r.Advance(70000 + kLinkDown);
    IGUAL(Saidas(r), Aviso(Tr(L"Wi-Fi desconectado", L"Wi-Fi disconnected"), L"Rede de exemplo", L"Rede de exemplo"));
}

CASO(avisos_wifi_depois_do_repouso) {
    NoticeRules r;
    r.Link({true, L"Rede de exemplo"}, 0);
    r.Sleep();
    r.Link({false}, 1000);
    r.Wake(100000);
    r.Link({false}, 101000);
    r.Link({true, L"Rede de exemplo"}, 112000);
    r.Advance(200000);
    IGUAL(Saidas(r), L"");
    // Se não voltar, o estado é adotado sem aviso: a próxima mudança é que conta.
    r.Sleep();
    r.Wake(300000);
    r.Link({false}, 301000);
    r.Advance(300000 + kWakeLink);
    CONFERE(r.readLink);
    r.Link({false}, 300000 + kWakeLink + 10);
    r.Advance(400000);
    IGUAL(Saidas(r), L"");
    r.Link({true, L"Outra rede"}, 500000);
    r.Advance(500000 + kLinkUp);
    IGUAL(Saidas(r), Aviso(Tr(L"Wi-Fi conectado", L"Wi-Fi connected"), L"Outra rede", L"Outra rede"));
}

CASO(avisos_unidades) {
    NoticeRules r;
    r.DriveIn(L'E', L"Pendrive de exemplo", 10000);
    CONFERE(r.out.size() == 1 && r.out[0].act && r.out[0].title == L"Pendrive de exemplo");
    IGUAL(r.out[0].text, std::wstring(Tr(L"Unidade E: conectada", L"Drive E: connected")));
    r.out.clear();
    r.DriveIn(L'E', L"Pendrive de exemplo", 10100);  // o Windows avisa duas vezes
    CONFERE(r.out.empty());
    r.retract.clear();
    r.DriveOut(L'E', 20000);
    CONFERE(r.retract.size() == 1 && r.retract[0].first == L"usb" && r.retract[0].second == L"E");
    r.DriveIn(L'F', L"", 30000);
    CONFERE(r.out.size() == 1 && r.out[0].title == Tr(L"Unidade USB", L"USB drive"));
}

CASO(avisos_brilho_so_o_que_a_pessoa_muda) {
    NoticeRules r;
    r.Power(80, false, 0);
    CONFERE(!r.Brightness(50, false, 1000));  // o valor de partida
    CONFERE(!r.Brightness(50, false, 5000));
    CONFERE(r.Brightness(60, false, 10000));
    // Ao ligar o carregador, o plano de energia traz outro valor, antes ou depois do aviso da troca.
    CONFERE(!r.Brightness(90, true, 20000));
    r.Power(80, true, 20100);
    CONFERE(!r.Brightness(95, true, 21000));
    CONFERE(r.Brightness(85, true, 30000));
    r.retract.clear();
    r.Power(80, false, 30500);  // trocou logo depois: o aviso era da troca
    CONFERE(std::any_of(r.retract.begin(), r.retract.end(), [](auto& a) { return a.first == L"brightness"; }));
    r.Start(40000);
    CONFERE(!r.Brightness(40, false, 41000));
}

////////////////////////////////////////////////////////////////////////////////
// Os mesmos avisos na interface, com o sistema falso

// A ilha com as vigias, como no mod, já sem o silêncio da partida.
struct ComAvisosNaIlha : ComIlha {
    ComAvisosNaIlha() {
        g_rules.quietUntil = 0;
        ambiente::Esperar(30);
    }
};

static std::wstring NaIlha() { return I.view == IslandView::Event && g_island.now ? g_island.now->group + L"|" + g_island.now->title : L""; }
static std::wstring EsperarAviso(const wchar_t* grupo, DWORD limite = 9000) {
    Aguardar(limite, [grupo] { return I.view == IslandView::Event && g_island.now && g_island.now->group.starts_with(grupo); });
    return NaIlha();
}
static void FecharAviso() {
    g_island.Dismiss(GetTickCount64());
    IslandUpdate(false);
}
static void Sinal(BtSignal s) {
    BtFeed(std::move(s));
    ambiente::Esperar(20);
}
static void ListasProntas() {
    BtFeed({BtSignal::Listed, false});
    BtFeed({BtSignal::Listed, true});
}

CASO(ilha_aviso_bluetooth_com_bateria_atrasada) {
    ambiente::C().semMidia = true;
    ComAvisosNaIlha ui;
    Aguardar(1000, [] { return !!ambiente::C().vigiaAparelhos; });
    IGUAL((int)ambiente::C().vigiaAparelhos, 1);
    ListasProntas();
    Sinal(Ponta(L"c1", false, false, kFone));
    Sinal(Muda(L"c1", false, true));
    IGUAL(EsperarAviso(L"bt:"), L"bt:" + GuidText(kFone) + L"|Fone de exemplo");
    IGUAL(g_island.now->level, -1);
    ambiente::Esperar(1200);  // a carga só chega depois
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().cargas = {{kFone, 70}, {kFone, 65}};
    }
    Aguardar(5000, [] { return g_island.now && g_island.now->level >= 0; });
    CONFERE(g_island.now && g_island.now->level == 65);
    IGUAL((int)I.view, (int)IslandView::Event);
    CONFERE(g_island.until >= GetTickCount64() + 1500);  // dá tempo de ler
    // Um aviso que a pessoa fechou não volta por causa da bateria.
    Sinal(Muda(L"c1", false, false));
    Aguardar(6000, [] { return g_island.now && g_island.now->dim; });
    FecharAviso();
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().cargas.clear();
    }
    Sinal(Muda(L"c1", false, true));
    EsperarAviso(L"bt:");
    FecharAviso();
    ambiente::Esperar(200);
    int antes = ambiente::C().leiturasCarga;
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().cargas = {{kFone, 40}};
    }
    ambiente::Esperar(3000);
    CONFERE(I.view != IslandView::Event);
    IGUAL((int)ambiente::C().leiturasCarga, antes);  // sem aviso aberto, sem perguntas
}

CASO(ilha_aviso_partida_e_repouso_em_silencio) {
    ambiente::C().semMidia = true;
    ComIlha ui;  // com o silêncio da partida
    ListasProntas();
    Sinal(Ponta(L"c1", false, false, kFone));
    Sinal(Muda(L"c1", false, true));
    falso::S().naTomada = true;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    ambiente::Esperar(200);
    CONFERE(I.view != IslandView::Event);
    // Repouso e retorno: o fone volta, a tomada muda e a rede cai, sem um aviso sequer.
    g_rules.quietUntil = 0;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMSUSPEND, 0);
    Sinal(Muda(L"c1", false, false));
    falso::S().naTomada = false;
    falso::S().bateria = 60;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0);
    Sinal(Muda(L"c1", false, true));
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().rede = {false, L""};
    }
    PostNotice(WM_APP_NET);
    ambiente::Esperar(2500);
    CONFERE(I.view != IslandView::Event && g_island.waiting.empty());
}

CASO(ilha_aviso_energia) {
    ambiente::C().semMidia = true;
    ComAvisosNaIlha ui;
    falso::S().naTomada = true;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    IGUAL(EsperarAviso(L"power"), std::wstring(L"power|") + Tr(L"Carregador conectado", L"Charger connected"));
    FecharAviso();
    falso::S().naTomada = false;
    falso::S().bateria = 18;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    IGUAL(EsperarAviso(L"low"), std::wstring(L"low|") + Tr(L"Bateria fraca", L"Low battery"));
}

CASO(ilha_aviso_bateria_fraca_espera_a_tela_cheia) {
    ambiente::C().semMidia = true;
    ComAvisosNaIlha ui;
    g_fullscreen = true;
    NoticeVisibility();
    IslandUpdate(false);
    falso::S().bateria = 20;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    ambiente::Esperar(100);
    CONFERE(I.view == IslandView::Hidden && !IsWindowVisible(I.win));
    g_fullscreen = false;
    NoticeVisibility();
    IslandUpdate(false);
    IGUAL(EsperarAviso(L"low"), std::wstring(L"low|") + Tr(L"Bateria fraca", L"Low battery"));
    // Na sessão bloqueada, o que é passageiro se perde.
    FecharAviso();
    SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0);
    falso::S().naTomada = true;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    ambiente::Esperar(100);
    SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0);
    CONFERE(I.view != IslandView::Event);
}

// Um ponto do conteúdo da ilha, na janela do mouse: o contrário de IslandPoint.
static LPARAM PontoNaIlha(float x, float y) {
    const Rect& r = I.layers[I.front].rect;
    return MAKELPARAM((int)(x * g_scale + r.left + I.pos.x - I.hit.left), (int)(y * g_scale + r.top + I.pos.y - I.hit.top));
}

static void Volume(WPARAM evento, wchar_t letra) {
    DEV_BROADCAST_VOLUME v{sizeof v, DBT_DEVTYP_VOLUME, 0, 1u << (letra - L'A'), 0};
    SendMessageW(g_ctl, WM_DEVICECHANGE, evento, (LPARAM)&v);
}

CASO(ilha_aviso_unidade_abre_so_a_pasta) {
    ambiente::C().semMidia = true;
    ambiente::C().unidades[L'E'] = L"Pendrive de exemplo";
    ComAvisosNaIlha ui;
    Volume(DBT_DEVICEARRIVAL, L'F');  // leitor de cartão vazio
    ambiente::Esperar(200);
    CONFERE(I.view != IslandView::Event);
    Volume(DBT_DEVICEARRIVAL, L'E');
    IGUAL(EsperarAviso(L"usb"), L"usb|Pendrive de exemplo");
    CONFERE(I.regs.size() == 1 && I.regs[0].click);
    size_t antes = falso::S().efeitos.size();
    if (!I.regs.empty()) {
        Rect r = I.regs[0].r;
        LPARAM p = PontoNaIlha((r.left + r.right) / 2, (r.top + r.bottom) / 2);
        SendMessageW(I.input, WM_LBUTTONDOWN, MK_LBUTTON, p);
        SendMessageW(I.input, WM_LBUTTONUP, 0, p);
    }
    Aguardar(2000, [antes] { return falso::S().efeitos.size() > antes; });
    CONFERE(falso::S().efeitos.size() == antes + 1);
    if (falso::S().efeitos.size() > antes) {
        std::wstring feito = falso::S().efeitos.back();
        CONFERE(feito.ends_with(L"\\explorer.exe"));
        IGUAL(falso::S().parametros, L"E:\\");
    }
    CONFERE(I.view != IslandView::Event);
    Volume(DBT_DEVICEREMOVECOMPLETE, L'E');
    Volume(DBT_DEVICEARRIVAL, L'E');
    EsperarAviso(L"usb");
    Volume(DBT_DEVICEREMOVECOMPLETE, L'E');  // retirada: o botão não pode continuar ali
    CONFERE(I.view != IslandView::Event);
}

CASO(ilha_aviso_rede_e_saida) {
    ambiente::C().semMidia = true;
    ComAvisosNaIlha ui;
    Aguardar(1000, [] { return g_rules.haveLink && g_rules.haveOutput; });
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().saida = {L"tela", L"Monitor"};
    }
    for (auto* s : std::vector(falso::A().saida))
        s->OnDefaultDeviceChanged(eRender, eMultimedia, L"outra");
    IGUAL(EsperarAviso(L"output"), std::wstring(L"output|") + Tr(L"Saída de som", L"Sound output"));
    FecharAviso();
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().rede = {true, L"Outra rede"};
    }
    PostNotice(WM_APP_NET);
    IGUAL(EsperarAviso(L"wifi"), std::wstring(L"wifi|") + Tr(L"Wi-Fi conectado", L"Wi-Fi connected"));
}

CASO(ilha_aviso_opcoes_e_ilha_desligada) {
    ambiente::C().semMidia = true;
    for (PCSTR opcao : {"island", "menuBar", "islandBluetooth"}) {
        falso::Definir(opcao, "false");
        LoadSettings();
        {
            ComIlha ui;
            g_rules.quietUntil = 0;
            ambiente::Esperar(100);
            IGUAL((int)ambiente::C().vigiaAparelhos, 0);
            ambiente::C().unidades[L'E'] = L"Pendrive de exemplo";
            Volume(DBT_DEVICEARRIVAL, L'E');
            ambiente::Esperar(150);
            if (strcmp(opcao, "islandBluetooth")) {  // sem ilha, nenhum aviso e nenhuma leitura
                IGUAL((int)ambiente::C().leiturasUnidade, 0);
                IGUAL((int)ambiente::C().leiturasRede, 0);
                IGUAL((int)ambiente::C().leiturasSaida, 0);
                CONFERE(g_island.waiting.empty() && !g_osd.Open());
            }
        }
        falso::Definir(opcao, "true");
        LoadSettings();
    }
    // Ligar e desligar pelas opções, com a interface no ar.
    g_island = {};  // o que sobrou das voltas acima
    ComAvisosNaIlha ui;
    Aguardar(1000, [] { return !!ambiente::C().vigiaAparelhos; });
    falso::Definir("islandBluetooth", "false");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    Aguardar(1000, [] { return !ambiente::C().vigiaAparelhos; });
    IGUAL((int)ambiente::C().vigiaAparelhos, 0);
    falso::Definir("islandPower", "false");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    falso::S().naTomada = true;
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMPOWERSTATUSCHANGE, 0);
    ambiente::Esperar(150);
    CONFERE(I.view != IslandView::Event);
}

// O aviso do Windows de que o brilho guardado no plano de energia mudou.
static void Brilho(DWORD valor) {
    struct {
        POWERBROADCAST_SETTING s;
        BYTE resto[sizeof(DWORD)];
    } m{};
    m.s.PowerSetting = kBrightness;
    m.s.DataLength = sizeof valor;
    memcpy(m.s.Data, &valor, sizeof valor);
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_POWERSETTINGCHANGE, (LPARAM)&m.s);
}

CASO(ilha_brilho_no_indicador_do_volume) {
    ambiente::C().semMidia = true;
    {
        ComAvisosNaIlha ui;  // como vem: desligado
        Brilho(50);
        Brilho(60);
        CONFERE(I.view != IslandView::Event && !g_osd.Open());
    }
    falso::Definir("brightnessIndicator", "true");
    LoadSettings();
    {
        ComAvisosNaIlha ui;
        Brilho(50);
        CONFERE(I.view != IslandView::Event);
        Brilho(60);
        IGUAL((int)I.view, (int)IslandView::Event);
        CONFERE(Indicating(L"brightness"));
        IGUAL(g_brightShown, 60);
        VolumeKey(1);  // o mesmo indicador: a última tecla vale
        CONFERE(Indicating(L"volume") && g_island.waiting.empty());
        Brilho(70);
        CONFERE(Indicating(L"brightness") && g_island.waiting.empty());
        FecharAviso();
        falso::S().naTomada = true;  // trocar de fonte muda o brilho sozinho
        Brilho(90);
        CONFERE(I.view != IslandView::Event || !Indicating(L"brightness"));
    }
    falso::Definir("island", "false");
    LoadSettings();
    {
        ComAvisosNaIlha ui;
        Brilho(50);
        Brilho(40);
        CONFERE(g_osd.Open() && g_osdBright);
        CloseOsd();
        g_flyoutOpen = true;
        Brilho(30);
        CONFERE(!g_osd.Open());
        g_flyoutOpen = false;
    }
}


// A mola calculada: parte de onde estava, com a velocidade que tinha, e chega ao destino.
CASO(ilha_mola) {
    Spring s{100, 300, 0, .8f, 1000};
    float x, v;
    s.At(1000 + kSpringLag, x, v);
    CONFERE(fabsf(x - 100) < .5f && fabsf(v) < 1);
    s.At(1000 + kSpringLag + 80, x, v);
    CONFERE(x > 150 && x < 320 && v > 0);
    // Trocar o destino no meio não muda nem a posição nem a velocidade.
    Spring n{x, 120, v, .9f, 1080};
    float x2, v2;
    n.At(1080 + kSpringLag, x2, v2);
    CONFERE(fabsf(x2 - x) < .5f && fabsf(v2 - v) < 5);
    s.At(1700, x, v);
    CONFERE(fabsf(x - 300) < .5f);
}

CASO(ilha_barra_sem_sobreposicao) {
    const struct {
        int w, h;
        float escala;
    } telas[] = {{1366, 768, 1}, {2560, 1600, 1.5f}, {1280, 720, 1}, {1024, 768, 1}};
    for (auto& t : telas) {
        falso::S().tela = {0, 0, t.w, t.h};
        falso::S().escala = t.escala;
        ComIlha ui;
        for (PCWSTR nome : {L"Gerenciador de Biblioteca de Fotos e Vídeos", L"Navegador"}) {
            B.app = nome;
            PaintBar();
            float meio = t.w / t.escala / 2, ini = meio - kIslandCompact / 2, fim = meio + kIslandCompact / 2;
            float direita = -1, esquerda = 1e6f;
            for (int i = 0; i < B_COUNT; i++) {
                Rect r = B.hit[i];
                if (r.right <= r.left)
                    continue;
                CONFERE(r.right <= ini || r.left >= fim);
                if (r.right <= ini)
                    direita = std::max(direita, r.right);
                else
                    esquerda = std::min(esquerda, r.left);
                for (int j = 0; j < i; j++)
                    CONFERE(B.hit[j].right <= B.hit[j].left || B.hit[j].right <= r.left || B.hit[j].left >= r.right);
            }
            CONFERE(direita > 0 && esquerda < t.w / t.escala);
            // Todo menu está na barra ou dentro de "»".
            Menu mais = B.hit[B_MORE].right > 0 ? BuildMenu(B_MORE) : Menu();
            size_t fora = 0;
            for (int id = B_FILE; id <= B_HELP; id++)
                if (B.hit[id].right <= 0) {
                    CONFERE(fora < mais.size() && mais[fora].text == MenuName(id));
                    fora++;
                }
            IGUAL(fora, mais.size());
            // O relógio, os avisos, a Central e a bateria ficam sempre.
            for (int id : {B_LOGO, B_APP, B_BELL, B_CLOCK, B_CONTROL, B_BATTERY})
                CONFERE(B.hit[id].right > B.hit[id].left);
        }
    }
}

inline int Rodar(const wchar_t* mod) {
    g_mod = mod;
    ambiente::Opcoes(mod);
    ambiente::IniciarThread();
    int com_falha = 0;
    for (auto& c : Todos()) {
        falso::Registro().clear();
        falso::Guardados().clear();
        falso::S() = falso::Sistema();
        ambiente::Opcoes(mod);
        ambiente::SistemaFalso();
        LoadSettings();
        ficticio::Apps();
        for (int i = 0; i < LANE_COUNT; i++)
            g_lanes[i].jobs.clear();  // o que um caso anterior deixou na fila, sem threads para rodar
        for (auto& a : g_asked)
            a = 0;
        g_checking = false;
        Y = SysState();
        g_scheduleDay = -1;
        g_island = {};
        g_rules = {};
        g_heldLow.reset();
        g_news.clear();
        g_btWatching = false;
        g_brightShown = 0;
        g_track = {};
        g_islandAsked = false;
        g_islandRead.reset();
        g_locked = g_screenOff = g_fullscreen = false;
        g_readings.clear();
        Q.closedAt = 0;
        N.q = {};
        N.hits.clear();
        N.files.clear();
        N.recent.clear();
        int antes = g_falhas;
        try {
            c.f();
        } catch (const winrt::hresult_error& e) {
            fprintf(stderr, "    exceção %08lx\n", (unsigned long)e.code().value);
            g_falhas++;
        }
        if (g_falhas > antes) {
            fprintf(stderr, "  FALHOU  %s\n", c.nome);
            com_falha++;
        }
    }
    fprintf(stderr, "  %zu casos, %d com falha (%s)\n", Todos().size(), com_falha, g_portuguese ? "pt" : "en");
    return com_falha ? 1 : 0;
}

}  // namespace casos
