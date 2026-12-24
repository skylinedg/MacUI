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
        LoadSettings();
        ficticio::Apps();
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
