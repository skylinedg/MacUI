// Casos sobre as funções do mod: busca, datas e leitura das configurações.
//
// Para acrescentar um, escreva um CASO(nome) e use IGUAL ou CONFERE. Cada um começa com
// as opções padrão do mod, apps de demonstração, o relógio em 24/12/2026 14:07 e a
// interface sem janelas. Todos rodam em português e em inglês; nos outros idiomas, só os idioma_*.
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

// A conta ou conversão que o Iniciar mostraria primeiro, ou vazio.
static std::wstring Resultado(PCWSTR q) {
    Answer a;
    return Solve(q, a) ? a.title : L"";
}

CASO(busca_contas) {
    IGUAL(Resultado(L"2+2"), L"2+2 = 4");
    IGUAL(Resultado(L"  2 + 2 =  "), L"2 + 2 = 4");
    IGUAL(Resultado(L"(2+3)*4"), L"(2+3)*4 = 20");
    IGUAL(Resultado(L"2+3*4"), L"2+3*4 = 14");
    IGUAL(Resultado(L"10-4-3"), L"10-4-3 = 3");
    IGUAL(Resultado(L"2^3^2"), L"2^3^2 = 512");
    IGUAL(Resultado(L"-2^2"), L"-2^2 = -4");
    IGUAL(Resultado(L"2^-1"), Tr(L"2^-1 = 0,5", L"2^-1 = 0.5"));
    IGUAL(Resultado(L"6×7"), L"6×7 = 42");
    IGUAL(Resultado(L"84÷2"), L"84÷2 = 42");
    IGUAL(Resultado(L"3x4"), L"3x4 = 12");
    IGUAL(Resultado(L"7−9"), L"7−9 = -2");
    IGUAL(Resultado(L"1-1"), L"1-1 = 0");
    IGUAL(Resultado(L"200 + 10%"), L"200 + 10% = 220");
    IGUAL(Resultado(L"200 - 10%"), L"200 - 10% = 180");
    IGUAL(Resultado(L"200 * 10%"), L"200 * 10% = 20");
    IGUAL(Resultado(Tr(L"50% de 80", L"50% of 80")), Tr(L"50% de 80 = 40", L"50% of 80 = 40"));
    // A vírgula ou o ponto, conforme a região.
    IGUAL(Resultado(Tr(L"0,1+0,2", L"0.1+0.2")), Tr(L"0,1+0,2 = 0,3", L"0.1+0.2 = 0.3"));
    IGUAL(Resultado(Tr(L"0,1+0,2-0,3", L"0.1+0.2-0.3")), Tr(L"0,1+0,2-0,3 = 0", L"0.1+0.2-0.3 = 0"));
    IGUAL(Resultado(L"1000000000000000+1-1000000000000000"), L"1000000000000000+1-1000000000000000 = 1");
    IGUAL(Resultado(Tr(L"1.250,5 x 4", L"1,250.5 x 4")), Tr(L"1.250,5 x 4 = 5.002", L"1,250.5 x 4 = 5,002"));
    IGUAL(Resultado(Tr(L"1/3", L"1/3")), Tr(L"1/3 = 0,333333333333", L"1/3 = 0.333333333333"));
    // Uma conta comprida fica só com o resultado.
    IGUAL(Resultado(L"1111111111 + 2222222222 + 3333333333"), Tr(L"= 6.666.666.666", L"= 6,666,666,666"));
    IGUAL(Resultado(L"10^20*1"), L"10^20*1 = 1e+20");
    Answer a;
    CONFERE(Solve(L"1000*1000", a) && a.copy == L"1000000");  // copia sem separar os milhares
    if (g_portuguese) {
        IGUAL(Resultado(L"2.5*2"), L"2.5*2 = 5");  // o ponto do teclado numérico
        IGUAL(Resultado(L"1.000+1"), L"1.000+1 = 1.001");
        IGUAL(Resultado(L"0.500*2"), L"0.500*2 = 1");
    } else {
        IGUAL(Resultado(L"2,5+1"), L"");
        falso::S().regiao = L"de-DE";  // região com vírgula em um Windows em inglês
        IGUAL(Resultado(L"1,5*3"), L"1,5*3 = 4,5");
    }
}

CASO(busca_o_que_nao_e_conta) {
    for (PCWSTR q : {L"", L"   ", L"=", L"2024", L"-5", L"(5)", L"7-zip", L"3d", L"ext:pdf", L"windows 11", L"2+", L"+", L"((", L"()", L"2 2",
                     L"1..2+1", L"1,2,3+1", L"a+b", L"2x", L"x2", L"2**3", L"10 % 3", L"1e5+1"})
        IGUAL(Resultado(q), L"");
}

// Entradas absurdas não travam nem derrubam o processo: só não têm resultado.
CASO(busca_contas_absurdas) {
    IGUAL(Resultado(L"1/0"), L"");
    IGUAL(Resultado(L"1/(2-2)"), L"");
    IGUAL(Resultado(L"0^-1"), L"");
    IGUAL(Resultado(L"(-8)^(1/3)"), L"");
    IGUAL(Resultado(L"10^400"), L"");
    IGUAL(Resultado(L"9^9^9^9"), L"");
    IGUAL(Resultado((std::wstring(110, L'9') + L"^9").c_str()), L"");
    IGUAL(Resultado((std::wstring(100000, L'(') + L"1").c_str()), L"");
    IGUAL(Resultado((std::wstring(50000, L'-') + L"1+1").c_str()), L"");
    IGUAL(Resultado((std::wstring(40, L'(') + L"1+1" + std::wstring(40, L')')).c_str()), L"");  // parênteses demais
    CONFERE(!Resultado((std::wstring(20, L'(') + L"1+1" + std::wstring(20, L')')).c_str()).empty());
    IGUAL(Resultado((std::wstring(100, L'-') + L"1+1").c_str()), L"");
    CONFERE(!Resultado((std::wstring(110, L'9') + L"*2").c_str()).empty());  // enorme, mas cabe
    IGUAL(Resultado((std::wstring(200, L'9') + L" km em m").c_str()), L"");
}

CASO(busca_conversoes) {
    IGUAL(Resultado(Tr(L"10 km em milhas", L"10 km in miles")), Tr(L"10 km = 6,213712 mi", L"10 km = 6.213712 mi"));
    IGUAL(Resultado(L"5 kg in lb"), Tr(L"5 kg = 11,02311 lb", L"5 kg = 11.02311 lb"));
    IGUAL(Resultado(L"100 f -> c"), Tr(L"100 °F = 37,77778 °C", L"100 °F = 37.77778 °C"));
    IGUAL(Resultado(L"100 °C to °F"), L"100 °C = 212 °F");
    IGUAL(Resultado(L"-40 c para f"), L"-40 °C = -40 °F");
    IGUAL(Resultado(L"32 f em c"), L"32 °F = 0 °C");
    IGUAL(Resultado(L"10 in in cm"), Tr(L"10 pol = 25,4 cm", L"10 in = 25.4 cm"));
    IGUAL(Resultado(L"10in=cm"), Tr(L"10 pol = 25,4 cm", L"10 in = 25.4 cm"));
    IGUAL(Resultado(L"2 h em min"), L"2 h = 120 min");
    IGUAL(Resultado(L"1 GB em MB"), Tr(L"1 GB = 1.024 MB", L"1 GB = 1,024 MB"));
    IGUAL(Resultado(L"36 km/h em m/s"), L"36 km/h = 10 m/s");
    IGUAL(Resultado(L"(2+3) m em cm"), L"5 m = 500 cm");
    IGUAL(Resultado(Tr(L"2 Litros em ML", L"2 Liters in ML")), Tr(L"2 L = 2.000 ml", L"2 L = 2,000 ml"));
    IGUAL(Resultado(Tr(L"3 pés em metros", L"3 feet in meters")), Tr(L"3 pés = 0,9144 m", L"3 ft = 0.9144 m"));
    IGUAL(Resultado(Tr(L"1 metro quadrado em cm", L"1 square meter in cm")), L"");  // tipos diferentes
    for (PCWSTR q : {L"10 km em kg", L"10 km em", L"em km", L"km em mi", L"10 em km", L"10 km em xyz", L"abc m em cm", L"10 km"})
        IGUAL(Resultado(q), L"");
}

CASO(busca_conta_no_iniciar) {
    PrepararBusca();
    Buscar(L"2+2");
    CONFERE(!N.hits.empty());
    if (N.hits.empty())
        return;
    IGUAL(N.sel, 0);
    IGUAL(N.hits[0].title, L"2+2 = 4");
    IGUAL(N.hits[0].kind, Tr(L"Copiar", L"Copy"));
    IGUAL(N.hits[0].group, Tr(L"Conta", L"Calculation"));
    IGUAL(N.hits[0].copy, L"4");
    IGUAL(Results().back().kind, L"Web");
    falso::S().efeitos.clear();
    OpenHit(N.hits[0]);  // Enter: copia, e não abre nada
    // A área de transferência falsa nunca abre, então o mod insiste algumas vezes.
    CONFERE(!falso::S().efeitos.empty());
    for (auto& e : falso::S().efeitos)
        IGUAL(e, L"área de transferência");
    Buscar(Tr(L"10 km em milhas", L"10 km in miles"));
    IGUAL(N.hits.empty() ? L"" : N.hits[0].group, Tr(L"Conversão", L"Conversion"));
}

CASO(busca_erros_de_digitacao) {
    PrepararBusca();
    auto primeiro = [](PCWSTR q) {
        auto v = Buscar(q);
        return v.empty() ? std::wstring() : v[0];
    };
    IGUAL(primeiro(Tr(L"navegadr", L"browsr")), Tr(L"Navegador", L"Browser"));                    // letra a menos
    IGUAL(primeiro(Tr(L"calculxdora", L"calculxtor")), Tr(L"Calculadora", L"Calculator"));         // trocada
    IGUAL(primeiro(Tr(L"plnailhas", L"spraedsheets")), Tr(L"Planilhas", L"Spreadsheets"));         // invertidas
    IGUAL(primeiro(Tr(L"mennsagens", L"messsages")), Tr(L"Mensagens", L"Messages"));              // a mais
    IGUAL(primeiro(Tr(L"editr de texto", L"text editr")), Tr(L"Editor de Texto", L"Text Editor"));
    IGUAL(primeiro(L"bluetoth"), L"Bluetooth");
    // Palavras curtas não são adivinhadas, nem as muito diferentes.
    for (PCWSTR q : {L"mpa", L"xalxulxdora", L"qqqzzz"}) {
        Buscar(q);
        IGUAL(N.hits.size(), 0u);
    }
    // Quando algo combina de verdade, nada é adivinhado: "nota" não traz "Notificações".
    auto v = Buscar(Tr(L"relog", L"clock"));
    IGUAL(v.size() > 1 ? v[0] : L"", Tr(L"Relógio", L"Clock"));
    for (auto& t : v)
        CONFERE(Fold(t).find(Tr(L"relog", L"clock")) != std::wstring::npos || t.starts_with(Tr(L"Data e Hora", L"Date & Time")) ||
                t.starts_with(Tr(L"Buscar", L"Search")));
}

CASO(busca_siglas) {
    PrepararBusca();
    IGUAL(Initials(L"PowerPoint", false), L"pp");
    IGUAL(Initials(L"7-Zip", false), L"7z");
    IGUAL(Initials(L"VLC media player", false), L"vmp");
    IGUAL(Initials(L"Central de Ajuda", false), L"cda");
    IGUAL(Initials(L"Central de Ajuda", true), L"ca");
    IGUAL(Initials(L"", true), L"");
    auto posicao = [](PCWSTR q, PCWSTR nome) { return Posicao(Buscar(q), nome); };
    IGUAL(posicao(Tr(L"gbfv", L"pvlm"), Tr(L"Gerenciador de Biblioteca de Fotos e Vídeos", L"Photo and Video Library Manager")), 0);
    IGUAL(posicao(Tr(L"ct", L"sc"), Tr(L"Captura de Tela", L"Screen Capture")), 0);
}

CASO(busca_apps_mais_usados_primeiro) {
    PrepararBusca();
    const PCWSTR calc = Tr(L"Calculadora", L"Calculator"), cam = Tr(L"Câmera", L"Camera");
    auto antes = Buscar(L"ca");
    CONFERE(Posicao(antes, calc) < Posicao(antes, cam));
    CountUse(L"exemplo.camera");
    IGUAL(Posicao(Buscar(L"ca"), cam), 0);
    // Abrir pelo Iniciar conta, pelo clique ou pela busca.
    LaunchApp(FindAumid(L"Exemplo.Captura"));
    Buscar(cam);
    if (!N.hits.empty())
        OpenHit(N.hits[0]);
    IGUAL(falso::Guardados()[L"appUse"].find(L"2 exemplo.camera|") != std::wstring::npos, true);
    // E pelo Dock, quando o clique abre o app.
    auto item = std::make_shared<DockItem>();
    item->kind = Kind::App;
    item->app = FindAumid(L"Exemplo.Mapas");
    item->key = item->app->key;
    falso::S().animacoes = false;  // sem o pulo do ícone, que precisaria do Dock na tela
    DockClick(item);
    IGUAL(AppUses()[L"exemplo.mapas"], 1);
    // Nada do que foi digitado é guardado.
    for (auto& [k, v] : falso::Guardados())
        CONFERE(v.find(L"ca|") == std::wstring::npos && v.find(cam) == std::wstring::npos);
    // O uso não passa um app por cima de um nome que combina melhor.
    for (int i = 0; i < 9; i++)
        CountUse(L"exemplo.remover");  // "Desinstalar Câmera Extra"
    IGUAL(Posicao(Buscar(cam), cam), 0);
    CONFERE(Posicao(Buscar(L"ca"), calc) >= 0);
    // Passado o teto, tudo cai pela metade.
    for (int i = 0; i < 60; i++)
        CountUse(L"exemplo.mapas");
    CONFERE(AppUses()[L"exemplo.mapas"] <= 40);
    CONFERE(AppUses()[L"exemplo.camera"] <= 1);
    // A lista tem um tamanho máximo, e o app recém-aberto sempre entra.
    for (int i = 0; i < 100; i++)
        CountUse(L"exemplo.app" + std::to_wstring(i));
    CONFERE(AppUses().size() <= 60);
    CONFERE(AppUses().contains(L"exemplo.app99"));
    // Com o rastreamento desligado no Windows, nada conta, e o que havia é apagado.
    falso::RegistrarDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Start_TrackProgs", 0);
    CountUse(L"exemplo.camera");
    IGUAL(AppUses().size(), 0u);
    IGUAL(falso::Guardados()[L"appUse"], L"");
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

CASO(idioma_tabelas_sem_repeticao) {
    for (const Language& l : kLanguages) {
        std::set<std::wstring> vistos;
        for (size_t i = 0; i < l.textCount; i++) {
            const Translation& t = l.texts[i];
            CONFERE(t.text && vistos.insert(std::wstring(t.en) + L'\1' + (t.pt ? t.pt : L"")).second);
        }
        // Cada página das Configurações tem as suas palavras, e só elas.
        std::set<std::wstring> paginas, palavras;
        for (auto& p : kPages)
            paginas.insert(p.uri);
        for (size_t i = 0; i < l.searchCount; i++)
            CONFERE(palavras.insert(l.search[i].en).second);
        CONFERE(paginas == palavras);
    }
}

CASO(idioma_marcadores) {
    IGUAL(FillIn(L"{0} de {1}", L"2", L"5"), L"2 de 5");
    IGUAL(FillIn(L"{1} antes de {0}", L"a", L"b"), L"b antes de a");
    IGUAL(FillIn(L"sem nada {2} { 0}", L"x"), L"sem nada {2} { 0}");
    IGUAL(FillIn(L"{0}{1}", L"{1}", L"y"), L"{1}y");  // o que entrou não é trocado de novo
}

CASO(idioma_segue_o_windows) {
    if (g_portuguese) {
        IGUAL(Tr(L"Abrir", L"Open"), L"Abrir");
        CONFERE(!g_language);
    } else if (!falso::Espanhol()) {
        IGUAL(Tr(L"Abrir", L"Open"), L"Open");
        CONFERE(!g_language && !*SearchWords(L"ms-settings:sound"));
    } else {
        CONFERE(g_language && g_language->id == LANG_SPANISH);
        IGUAL(Tr(L"Ajustes de Som…", L"Sound Settings…"), L"Ajustes de sonido…");
        // O mesmo inglês com duas traduções, conforme o lugar.
        IGUAL(Tr(L"Tela Bloqueada", L"Lock Screen"), L"Bloquear pantalla");
        IGUAL(Tr(L"Tela de Bloqueio", L"Lock Screen"), L"Pantalla de bloqueo");
        IGUAL(Tr(L" selecionado", L" selected"), L" seleccionado");
        IGUAL(Tr(L" selecionados", L" selected"), L" seleccionados");
        // Sem a tradução, sai o inglês.
        IGUAL(Tr(L"Sem tradução", L"Untranslated"), L"Untranslated");
    }
}

CASO(idioma_datas_em_espanhol) {
    if (!falso::Espanhol())
        return;
    SYSTEMTIME t = Em(2026, 12, 24);
    IGUAL(DateText(t, L"dddd", L"dddd", L"dddd"), L"Jueves");
    IGUAL(DateText(t, L"d 'de' MMMM", L"MMMM d", L"d MMMM"), L"24 de diciembre");
    IGUAL(DateText(t, L"MMMM 'de' yyyy", L"MMMM yyyy", L"MMMM yyyy"), L"Diciembre de 2026");
    // A abreviatura do dia muda com a versão do Windows ("ju" ou "jue"): vale a dele.
    const std::wstring relogio = ClockText();
    CONFERE(relogio.starts_with(L"Ju") && relogio.ends_with(L" 24 dic    14:07"));
    std::wstring semana;
    for (int i = 0; i < 7; i++)
        semana += WeekdayLetter(i);
    IGUAL(semana, L"DLMXJVS");
    // A região de outro país de língua espanhola vale; a de outro idioma, não.
    falso::S().regiao = L"es-MX";
    IGUAL(DateText(t, L"dddd", L"dddd", L"dddd"), L"Jueves");
    falso::S().regiao = L"de-DE";
    IGUAL(DateText(t, L"MMMM", L"MMMM", L"MMMM"), L"Diciembre");
}

CASO(idioma_busca_em_espanhol) {
    if (!falso::Espanhol())
        return;
    IGUAL(Resultado(L"10 km en millas"), L"10 km = 6,213712 mi");
    IGUAL(Resultado(L"3 pulgadas a cm"), L"3 pulg = 7,62 cm");
    IGUAL(Resultado(L"2 días en horas"), L"2 días = 48 h");
    // A página é achada pelo nome traduzido e por palavras em espanhol.
    auto acha = [](PCWSTR texto, PCWSTR nome) {
        N.q.Set(texto);
        Search();
        for (const Hit& h : N.hits)
            if (h.title == nome)
                return true;
        return false;
    };
    CONFERE(acha(L"pantallas", L"Pantallas"));
    CONFERE(acha(L"contraseña", L"Opciones de inicio de sesión"));
    CONFERE(acha(L"cortafuegos", L"Seguridad de Windows"));
}

CASO(datas_primeiro_dia_da_semana) {
    IGUAL(FirstWeekday(), 0);  // domingo, no Brasil e nos Estados Unidos
    struct {
        PCWSTR regiao;
        int dia;
    } r[] = {{L"de-DE", 1}, {L"en-GB", 1}, {L"fr-FR", 1}, {L"fa-IR", 6}, {L"en-US", 0}};
    for (auto& i : r) {
        falso::S().regiao = i.regiao;
        IGUAL(FirstWeekday(), i.dia);
    }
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
    CONFERE(Win::g_set.title && Win::g_set.buttons && Win::g_set.menus && Win::g_set.explorer && Win::g_set.blueFolders && Win::g_set.quickLook);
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
// Som: o mixer por app

// Com as funções de verdade do mod sobre sessões de mentira. O processo do teste faz o papel
// do app: é o único cujo programa se pode perguntar ao Windows sem olhar nada da pessoa.
CASO(som_mixer_junta_as_sessoes_de_um_app) {
    const DWORD eu = GetCurrentProcessId();
    auto& s = falso::S().sessoes;
    s = {{eu, false, AudioSessionStateActive, .4f, false},
         {eu, false, AudioSessionStateInactive, .7f, true},
         {0, true, AudioSessionStateInactive, .9f, false},
         {eu, false, AudioSessionStateExpired, 1, false},  // o app já fechou a sessão
         {0, false, AudioSessionStateActive, 1, false}};   // sem processo que se identifique
    SysState lido;
    ReadAudioApps(lido);
    IGUAL(lido.apps.size(), 2u);
    CONFERE(!lido.apps[0].path.empty());
    IGUAL((int)(lido.apps[0].volume * 100 + .5f), 70);  // a sessão mais alta
    CONFERE(!lido.apps[0].muted);                      // uma ainda toca
    CONFERE(lido.apps[1].path.empty() && lido.apps[1].aumid.empty());  // os sons do sistema

    ApplyAppSound(AudioKey(lido.apps[0]), .25f, -1);
    IGUAL((int)(s[0].volume * 100 + .5f), 25);
    IGUAL((int)(s[1].volume * 100 + .5f), 25);
    CONFERE(!s[0].mudo && s[1].mudo);  // o volume não mexe no mudo
    IGUAL((int)(s[2].volume * 100 + .5f), 90);
    IGUAL((int)(s[3].volume * 100 + .5f), 100);

    ApplyAppSound(AudioKey(lido.apps[0]), -1, 1);
    CONFERE(s[0].mudo && s[1].mudo && !s[2].mudo && !s[3].mudo);
    IGUAL((int)(s[0].volume * 100 + .5f), 25);  // o mudo não mexe no volume

    ApplyAppSound(L"", .5f, -1);  // os sons do sistema
    IGUAL((int)(s[2].volume * 100 + .5f), 50);
    IGUAL((int)(s[0].volume * 100 + .5f), 25);

    // Sem saída de áudio, nada é lido.
    falso::S().volume = -1;
    SysState nada;
    ReadAudioApps(nada);
    CONFERE(nada.apps.empty());
    s.clear();
}

static std::vector<std::tuple<std::wstring, float, int>> Pedidos() {
    std::lock_guard l(ambiente::C().trava);
    return ambiente::C().volumes;
}

CASO(som_pedidos_de_um_arraste) {
    ComCentral ui;
    Abrir(PAGE_SOUND);
    Aguardar(3000, [] { return (Y.read & 1 << PART_SOUND) != 0; });
    IGUAL(Y.apps.size(), 4u);
    const std::wstring musica = AudioKey(Y.apps[1]);
    IGUAL(musica, L"exemplo.musica");
    for (int i = 1; i <= 30; i++)
        SetAppSound(musica, i / 40.f, 0);
    IGUAL((int)(Y.apps[1].volume * 100 + .5f), 75);  // a tela mostra na hora
    Aguardar(3000, [] {
        auto p = Pedidos();
        return !p.empty() && std::get<1>(p.back()) == .75f;
    });
    auto p = Pedidos();
    CONFERE(!p.empty() && p.size() <= 30);
    CONFERE(!p.empty() && std::get<0>(p.back()) == musica && std::get<1>(p.back()) == .75f && std::get<2>(p.back()) == 0);
    // Uma leitura pedida antes da mudança não a desfaz.
    ambiente::C().atraso[PART_SOUND] = 500;
    RefreshSystem(false);
    ambiente::Esperar(100);
    SetAppSound(musica, -1, 1);
    CONFERE(Y.apps[1].muted);
    bool voltou = false;
    Aguardar(1500, [&] {
        voltou |= !Y.apps.empty() && !Y.apps[1].muted;
        return false;
    });
    CONFERE(!voltou);
}

// O centro de uma área clicável do painel, como o mouse a veria.
static LPARAM NoPainel(const Rect& r) {
    const float s = Q.p.at.scale;
    return MAKELPARAM((int)(((r.left + r.right) / 2 + kMargin) * s), (int)(((r.top + r.bottom) / 2 + kMargin) * s));
}

CASO(som_painel_muda_so_o_app_clicado) {
    ComCentral ui;
    Abrir(PAGE_SOUND);
    Aguardar(3000, [] { return (Y.read & 1 << PART_SOUND) != 0 && !Y.apps.empty(); });
    ambiente::Esperar(50);
    // Os ícones: um quadrado de 36 à esquerda. Em ordem de nome, com os sons do sistema por
    // último.
    std::vector<Rect> icones;
    for (auto& r : Q.p.regs)
        if (r.r.left == 12 && r.r.right == 48)
            icones.push_back(r.r);
    IGUAL(icones.size(), 4u);
    if (icones.size() != 4)
        return;
    const LPARAM ultimo = NoPainel(icones[3]);
    SendMessageW(Q.p.win.hwnd, WM_LBUTTONDOWN, MK_LBUTTON, ultimo);
    SendMessageW(Q.p.win.hwnd, WM_LBUTTONUP, 0, ultimo);
    Aguardar(3000, [] { return !Pedidos().empty(); });
    auto p = Pedidos();
    IGUAL(p.size(), 1u);
    CONFERE(!p.empty() && std::get<0>(p[0]).empty() && std::get<1>(p[0]) < 0 && std::get<2>(p[0]) == 1);
    CONFERE(falso::S().efeitos.empty());
}

CASO(som_lista_longa_rola_sem_mexer_no_volume) {
    ComCentral ui;
    Abrir(PAGE_SOUND);
    Aguardar(3000, [] { return (Y.read & 1 << PART_SOUND) != 0; });
    const float poucos = Q.p.h;
    for (int i = 0; i < 6; i++)
        Y.apps.push_back({L"", L"C:\\Exemplo\\Programa" + std::to_wstring(i) + L".exe", .5f, false});
    ambiente::C().atraso[PART_SOUND] = 60000;  // a releitura não repõe a lista
    Edited(1 << PART_SOUND);
    PlaceControl();
    Q.p.Paint();
    CONFERE(Q.limit > 0);
    IGUAL((int)(Q.p.h - poucos), (int)kAppRow);  // de 4 linhas para as 5 que cabem
    const int volume = falso::S().volume;
    Q.p.mx = Q.p.roll.view.left + 100;
    Q.p.my = Q.p.roll.view.top + 20;
    Q.p.wheel(-1);
    CONFERE(Q.scroll > 0);
    IGUAL(falso::S().volume, volume);
    for (int i = 0; i < 40; i++)
        Q.p.wheel(-1);
    IGUAL(Q.scroll, Q.limit);
    // Fora da lista, a roda continua no volume geral.
    Q.p.my = 70;
    Q.p.wheel(1);
    CONFERE(falso::S().volume > volume);
}

////////////////////////////////////////////////////////////////////////////////
// Cor de destaque

// A cor de destaque do Windows, como ele a guarda: 0xAABBGGRR.
static void CorDoWindows(UINT32 rgb) {
    falso::RegistrarDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                          0xFF000000 | (rgb & 0xFF) << 16 | (rgb & 0xFF00) | rgb >> 16);
}

// Contraste entre duas cores opacas, pela WCAG.
static float Contraste(UINT32 a, UINT32 b) {
    float x = Luminance(a), y = Luminance(b);
    return (std::max(x, y) + .05f) / (std::min(x, y) + .05f);
}

CASO(destaque_vem_azul) {
    CorDoWindows(0xE3008C);
    LoadSettings();
    IGUAL(AccentColor(), 0x0A7AFFu);
}

CASO(destaque_do_windows) {
    falso::Definir("accentColor", "windows");
    LoadSettings();
    IGUAL(AccentColor(), 0x0A7AFFu);  // sem a chave no registro, fica o azul
    CorDoWindows(0x0078D4);           // o azul padrão do Windows já é legível: entra como é
    LoadSettings();
    IGUAL(AccentColor(), 0x0078D4u);
    Win::LoadSettings();
    IGUAL(AccentColor(), 0x0078D4u);
}

// As cores prontas do Windows, e os extremos que a pessoa pode digitar: o texto branco e a
// própria cor, nos dois vidros, continuam à vista.
CASO(destaque_contraste) {
    falso::Definir("accentColor", "windows");
    for (UINT32 cor : {0xFFB900u, 0xFF8C00u, 0xF7630Cu, 0xCA5010u, 0xDA3B01u, 0xEF6950u, 0xD13438u, 0xFF4343u, 0xE74856u, 0xE81123u,
                       0xEA005Eu, 0xC30052u, 0xE3008Cu, 0xBF0077u, 0xC239B3u, 0x9A0089u, 0x0078D4u, 0x0063B1u, 0x8E8CD8u, 0x6B69D6u,
                       0x8764B8u, 0x744DA9u, 0xB146C2u, 0x881798u, 0x0099BCu, 0x2D7D9Au, 0x00B7C3u, 0x038387u, 0x00B294u, 0x018574u,
                       0x00CC6Au, 0x10893Eu, 0x7A7574u, 0x5D5A58u, 0x68768Au, 0x515C6Bu, 0x567C73u, 0x486860u, 0x498205u, 0x107C10u,
                       0x767676u, 0x4C4A48u, 0x69797Eu, 0x4A5459u, 0x647C64u, 0x525E54u, 0x847545u, 0x7E735Fu, 0x000000u, 0xFFFFFFu,
                       0xFFFF00u, 0x00FF00u, 0x0000FFu, 0x100000u}) {
        CorDoWindows(cor);
        LoadSettings();
        const UINT32 a = AccentColor();
        CONFERE(Contraste(a, 0xFFFFFF) >= 3.8f);  // o branco de um botão e de uma chave
        CONFERE(Contraste(a, 0x1E1E20) >= 3.f);   // sobre o vidro escuro
        CONFERE(Contraste(a, 0xF4F4F6) >= 2.9f);  // sobre o vidro claro
    }
}

// A cor muda com o MacUI aberto.
CASO(destaque_segue_o_windows) {
    falso::Definir("accentColor", "windows");
    CorDoWindows(0x107C10);
    LoadSettings();
    ComCentral ui;
    const UINT32 verde = AccentColor();
    CorDoWindows(0xE3008C);
    SendMessageW(g_ctl, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet");
    CONFERE(AccentColor() != verde);
    IGUAL(AccentColor(), ReadableAccent(0xE3008C));
}

////////////////////////////////////////////////////////////////////////////////
// Alto contraste: o estado e as cores do tema vêm do sistema falso

static void TemaDeContraste(bool ligado, bool escuro = true) {
    falso::DefinirContraste(ligado, escuro);
    SendMessageW(g_ctl, WM_SETTINGCHANGE, SPI_SETHIGHCONTRAST, 0);  // o aviso que o Windows manda
}
static UINT32 Rgb(winrt::Windows::UI::Color c) { return c.R << 16 | c.G << 8 | c.B; }
static UINT32 Rgb(D2D1_COLOR_F c) {
    return (UINT32)(c.r * 255 + .5f) << 16 | (UINT32)(c.g * 255 + .5f) << 8 | (UINT32)(c.b * 255 + .5f);
}
static UINT32 FundoDaIlha() { return Rgb(I.shape.FillBrush().as<wuc::CompositionColorBrush>().Color()); }

CASO(contraste_liga_e_desliga_sem_reiniciar) {
    ComCentral ui;
    const Theme antes = T;
    const UINT32 azul = AccentColor();
    CONFERE(!g_hc.on && antes.panel.A < 255);
    IGUAL(FundoDaIlha(), 0u);

    TemaDeContraste(true, true);
    CONFERE(g_hc.on && T.dark);
    for (auto c : {T.bar, T.dock, T.menu, T.about, T.panel, T.widget}) {
        IGUAL((int)c.A, 255);  // fundo opaco no lugar do vidro
        IGUAL(Rgb(c), 0x202020u);
    }
    IGUAL(Rgb(T.text), 0xFFFFFFu);
    IGUAL(Rgb(T.dim), 0xFFFFFFu);
    IGUAL(Rgb(T.gray), 0xA6A6A6u);
    IGUAL(AccentColor(), 0x8EE3F0u);
    IGUAL(AccentLink(), 0x75E9FCu);
    IGUAL(Rgb(OnAccent(.5f)), 0x263B50u);
    IGUAL(FundoDaIlha(), 0x202020u);

    TemaDeContraste(true, false);  // outro tema, com o contraste ainda ligado
    CONFERE(!T.dark);
    IGUAL(Rgb(T.panel), 0xFFFAEFu);
    IGUAL(Rgb(T.text), 0x3D3D3Du);
    IGUAL(AccentColor(), 0x903909u);
    IGUAL(FundoDaIlha(), 0xFFFAEFu);

    TemaDeContraste(false);
    CONFERE(!g_hc.on && T.dark == antes.dark);
    IGUAL((int)T.panel.A, (int)antes.panel.A);
    IGUAL(Rgb(T.panel), Rgb(antes.panel));
    IGUAL(Rgb(T.text), Rgb(antes.text));
    IGUAL(AccentColor(), azul);
    IGUAL(FundoDaIlha(), 0u);
}

// A cor de destaque escolhida no Windows não passa na frente do tema de contraste.
CASO(contraste_vence_a_cor_de_destaque) {
    falso::Definir("accentColor", "windows");
    CorDoWindows(0xE3008C);
    LoadSettings();
    ComCentral ui;
    const UINT32 rosa = AccentColor();
    TemaDeContraste(true);
    IGUAL(AccentColor(), 0x8EE3F0u);
    TemaDeContraste(false);
    IGUAL(AccentColor(), rosa);
}

// O modo e o papel de parede são os do tema; ao sair dele, os das opções voltam a valer.
CASO(contraste_nao_troca_o_modo_nem_o_papel) {
    falso::DefinirModoEscuro(false);
    falso::Definir("appearance", "dark");
    LoadSettings();
    falso::DefinirContraste(true);
    ApplyLookWorker(WantedDark(), L"");
    CONFERE(!SystemDark() && !AppsDark());
    falso::DefinirContraste(false);
    ApplyLookWorker(WantedDark(), L"");
    CONFERE(SystemDark() && AppsDark());
}

// Os três botões ficam no lado escolhido; nos apps com barra própria, sempre à direita.
CASO(botoes_das_janelas_do_lado_escolhido) {
    HWND app = ambiente::JanelaDeExemplo(L"Exemplo");
    Win::Frame f{};
    f.hwnd = app;
    f.rc = {0, 0, 800, 600};
    auto direita = [&] {  // minimizar, maximizar e fechar, na metade da direita
        return Win::ButtonX(f, 1) > 400 && Win::ButtonX(f, 1) < Win::ButtonX(f, 2) && Win::ButtonX(f, 2) < Win::ButtonX(f, 0);
    };
    auto esquerda = [&] {  // fechar, minimizar e maximizar, na metade da esquerda
        return Win::ButtonX(f, 0) < Win::ButtonX(f, 1) && Win::ButtonX(f, 1) < Win::ButtonX(f, 2) && Win::ButtonX(f, 2) < 400;
    };
    falso::CarregarPadroes(g_mod);
    Win::LoadSettings();
    LoadSettings();
    CONFERE(!Win::g_set.left && !S.buttonsLeft);
    CONFERE(direita());
    f.custom = true;
    CONFERE(direita());
    falso::Definir("buttonsSide", "left");
    Win::LoadSettings();
    LoadSettings();
    CONFERE(Win::g_set.left && S.buttonsLeft);
    CONFERE(direita());
    f.custom = false;
    CONFERE(esquerda());
    falso::CarregarPadroes(g_mod);
    Win::LoadSettings();
    LoadSettings();
    DestroyWindow(app);
}

// O lugar de cada botão desenhado e o botão de cada lugar são um o inverso do outro.
CASO(botoes_das_janelas_em_ordem) {
    for (bool right : {false, true})
        for (int i = 0; i < 3; i++)
            IGUAL(LightAt(LightSlot(i, right), right), i);
    IGUAL(LightAt(2, true), 0);   // o fechar, no canto direito
    IGUAL(LightAt(0, false), 0);  // e no canto esquerdo
}

// A barra de título e os botões dos apps: com um tema de contraste, os do Windows.
CASO(contraste_na_barra_de_titulo) {
    Win::LoadSettings();
    g_inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = Win::OverlayProc;
    wc.hInstance = g_inst;
    wc.lpszClassName = Win::kOverlayClass;
    RegisterClassW(&wc);
    HWND app = ambiente::JanelaDeExemplo(L"Exemplo");
    Win::Frame f{};
    f.hwnd = app;
    Win::Update(f, true);
    CONFERE(f.overlay && f.styled && f.colored);
    falso::DefinirContraste(true);
    LoadContrast();
    Win::Update(f, true);
    CONFERE(!f.overlay && !f.styled && !f.colored && f.contrast);
    falso::DefinirContraste(false);
    LoadContrast();
    Win::Update(f, true);
    CONFERE(f.overlay && f.styled && !f.contrast);
    Win::RemoveOverlay(f);
    DestroyWindow(app);
    UnregisterClassW(Win::kOverlayClass, g_inst);
}

// Os menus dos apps ficam como o Windows os desenha.
CASO(contraste_nos_menus_dos_apps) {
    Win::LoadSettings();
    HWND app = ambiente::JanelaDeExemplo(L"Exemplo");
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 1, L"Um");
    AppendMenuW(menu, MF_STRING, 2, L"Dois");
    auto desenhado = [&] {
        MENUITEMINFOW m{sizeof m};
        m.fMask = MIIM_FTYPE;
        GetMenuItemInfoW(menu, 0, TRUE, &m);
        return (m.fType & MFT_OWNERDRAW) != 0;
    };
    falso::DefinirContraste(true);
    Win::OpenMenu(app, menu);
    CONFERE(!Win::FindPopup(menu) && !desenhado());
    falso::DefinirContraste(false);
    Win::OpenMenu(app, menu);
    CONFERE(Win::FindPopup(menu) && desenhado());
    Win::CloseMenu(menu);
    CONFERE(!desenhado());
    DestroyMenu(menu);
    DestroyWindow(app);
}

// O Explorador no estilo do Finder usa o fundo e o texto do tema.
CASO(contraste_no_explorador) {
    const auto antes = Win::Look();
    falso::DefinirContraste(true, true);
    LoadContrast();
    const auto k = Win::Look();
    CONFERE(k.dark);
    IGUAL(k.side, 0x202020u);
    IGUAL(k.content, 0x202020u);
    IGUAL(Rgb(k.ink), 0xFFFFFFu);
    IGUAL(Rgb(k.dim), 0xFFFFFFu);
    IGUAL(Rgb(k.faint), 0xA6A6A6u);
    falso::DefinirContraste(false);
    LoadContrast();
    IGUAL(Win::Look().side, antes.side);
}

////////////////////////////////////////////////////////////////////////////////
// A senha de uma rede Wi-Fi nova

static Ui::Network RedeDeCasa(const char* nome = "Casa & <5G>") {
    Ui::Network n;
    n.ssid = L"Casa & <5G>";
    n.id.uSSIDLength = (ULONG)strlen(nome);
    memcpy(n.id.ucSSID, nome, n.id.uSSIDLength);
    n.secure = true;
    n.auth = AUTH_WPA2;
    return n;
}

static void Digitar(PCWSTR texto) {
    for (; *texto; texto++)
        SendMessageW(Q.p.win.hwnd, WM_CHAR, *texto, 0);
}
static void Tecla(WPARAM t) { SendMessageW(Q.p.win.hwnd, WM_KEYDOWN, t, 0); }

static bool Apagada() {
    return !g_key.key.n && std::all_of(g_key.key.s, g_key.key.s + ARRAYSIZE(g_key.key.s), [](wchar_t c) { return !c; });
}

static bool NoLog(PCWSTR texto) {
    for (auto& l : falso::S().registros)
        if (l.find(texto) != std::wstring::npos)
            return true;
    return false;
}

static bool Houve(PCWSTR efeito) {
    return std::find(falso::S().efeitos.begin(), falso::S().efeitos.end(), efeito) != falso::S().efeitos.end();
}

// O windhawk.exe é de 32 bits: dali, o atalho do Office iria para "Program Files (x86)".
CASO(abrir_apps_pelo_explorador_em_32_bits) {
    const bool antes = g_wow64;
    const wchar_t* app = L"shell:AppsFolder\\Microsoft.Office.EXCEL.EXE.15";
    g_explorerOpen = [](const std::wstring& o, const std::wstring& a, const std::wstring& v) {
        falso::Efeito(L"explorador " + o + L"|" + a + L"|" + v);
        return true;
    };
    g_wow64 = true;
    Open(app, nullptr, L"runas");
    CONFERE(Aguardar(2000, [] { return Houve(L"explorador shell:AppsFolder\\Microsoft.Office.EXCEL.EXE.15||runas"); }) < 2000);
    ambiente::Esperar(100);
    CONFERE(!Houve(L"abrir shell:AppsFolder\\Microsoft.Office.EXCEL.EXE.15"));
    // Sem o Explorador, abre como antes.
    g_explorerOpen = ambiente::g_explorador;
    Open(app);
    CONFERE(Aguardar(2000, [] { return Houve(L"abrir shell:AppsFolder\\Microsoft.Office.EXCEL.EXE.15"); }) < 2000);
    // Em um Windows de 32 bits não há o que contornar.
    g_wow64 = false;
    g_explorerOpen = [](const std::wstring&, const std::wstring&, const std::wstring&) {
        falso::Efeito(L"explorador à toa");
        return true;
    };
    falso::S().efeitos.clear();
    Open(app);
    CONFERE(Aguardar(2000, [] { return Houve(L"abrir shell:AppsFolder\\Microsoft.Office.EXCEL.EXE.15"); }) < 2000);
    CONFERE(!Houve(L"explorador à toa"));
    g_wow64 = antes;
}

static void PedirSenha() {
    falso::S().wifi.adaptador = true;
    Abrir(PAGE_WIFI);
    Aguardar(3000, [] { return (Y.read & 1 << PART_NETWORKS) != 0; });
    AskKey(RedeDeCasa());
    falso::S().efeitos.clear();
}

CASO(senha_so_a_rede_domestica_pede_no_painel) {
    auto& w = falso::S().wifi;
    w.adaptador = true;
    w.redes = {{"wpa2", 90},
               {"wpa2 antiga", 80, true, DOT11_AUTH_ALGO_RSNA_PSK, DOT11_CIPHER_ALGO_TKIP},
               {"wpa3", 70, true, DOT11_AUTH_ALGO_WPA3_SAE},
               {"wpa", 60, true, DOT11_AUTH_ALGO_WPA_PSK, DOT11_CIPHER_ALGO_TKIP},
               {"empresa", 50, true, DOT11_AUTH_ALGO_RSNA},
               {"aberta", 40, false, DOT11_AUTH_ALGO_80211_OPEN, DOT11_CIPHER_ALGO_NONE},
               {"wep", 30, true, DOT11_AUTH_ALGO_80211_OPEN, DOT11_CIPHER_ALGO_WEP},
               {"entre aparelhos", 20, true, DOT11_AUTH_ALGO_RSNA_PSK, DOT11_CIPHER_ALGO_CCMP, dot11_BSS_type_independent}};
    SysState s;
    ReadNetworks(s);
    std::map<std::wstring, int> como;
    for (auto& n : s.nets)
        como[n.ssid] = n.auth;
    IGUAL(como.size(), 8u);
    IGUAL(como[L"wpa2"], (int)AUTH_WPA2);
    IGUAL(como[L"wpa2 antiga"], (int)AUTH_WPA2);
    IGUAL(como[L"wpa3"], (int)AUTH_WPA3);
    IGUAL(como[L"wpa"], (int)AUTH_WPA);
    for (PCWSTR n : {L"empresa", L"aberta", L"wep", L"entre aparelhos"})
        IGUAL(como[n], (int)AUTH_OTHER);
}

CASO(senha_o_clique_abre_o_campo_ou_o_painel_do_windows) {
    ComCentral ui;
    auto clicar = [](size_t i) {
        Abrir(PAGE_WIFI);
        Aguardar(3000, [] { return (Y.read & 1 << PART_NETWORKS) != 0 && Y.nets.size() == 5; });
        ambiente::Esperar(30);
        const Rect r{8, 83 + i * 36.f, Q.p.w - 8, 117 + i * 36.f};
        SendMessageW(Q.p.win.hwnd, WM_LBUTTONDOWN, MK_LBUTTON, NoPainel(r));
        SendMessageW(Q.p.win.hwnd, WM_LBUTTONUP, 0, NoPainel(r));
        ambiente::Esperar(50);  // o clique roda depois da mensagem
    };
    falso::S().efeitos.clear();
    clicar(3);  // a do vizinho: só pede a senha
    CONFERE(Q.p.Open() && Q.page == PAGE_WIFIKEY);
    CONFERE(g_key.net.ssid == Y.nets[3].ssid);
    CONFERE(!(GetWindowLongW(Q.p.win.hwnd, GWL_EXSTYLE) & WS_EX_NOACTIVATE));  // recebe o teclado
    CONFERE(!Houve(L"abrir ms-availablenetworks:"));
    Tecla(VK_ESCAPE);
    CONFERE(Q.page == PAGE_WIFI);
    CONFERE(GetWindowLongW(Q.p.win.hwnd, GWL_EXSTYLE) & WS_EX_NOACTIVATE);  // e o devolve
    clicar(4);  // a da cafeteria: o Windows resolve
    CONFERE(Aguardar(2000, [] { return Houve(L"abrir ms-availablenetworks:"); }) < 2000);
    CONFERE(!Q.p.Open());
}

CASO(senha_certa_guarda_a_rede) {
    ComCentral ui;
    PedirSenha();
    Digitar(L"segredo&<\">1");
    IGUAL(g_key.key.n, 12u);
    Tecla(VK_RETURN);
    CONFERE(Apagada());  // saiu do campo na hora
    CONFERE(Aguardar(3000, [] { return Q.page == PAGE_WIFI; }) < 3000);
    auto& w = falso::S().wifi;
    IGUAL(w.modo, (int)wlan_connection_mode_temporary_profile);  // nada é gravado antes de conectar
    CONFERE(w.perfil.find(L"<keyMaterial>segredo&amp;&lt;&quot;&gt;1</keyMaterial>") != std::wstring::npos);
    CONFERE(w.perfil.find(L"<name>Casa &amp; &lt;5G&gt;</name>") != std::wstring::npos);
    CONFERE(w.perfil.find(L"<hex>436173612026203C35473E</hex>") != std::wstring::npos);
    CONFERE(w.perfil.find(L"<authentication>WPA2PSK</authentication><encryption>AES</encryption>") != std::wstring::npos);
    CONFERE(w.perfil.find(L"<keyType>passPhrase</keyType>") != std::wstring::npos);
    CONFERE(w.salvos == std::vector<DWORD>{0});  // como o painel do Windows: para todas as contas
    CONFERE(!NoLog(L"segredo"));
    for (auto& e : falso::S().efeitos)
        CONFERE(e.find(L"transferência") == std::wstring::npos && e.find(L"segredo") == std::wstring::npos);
}

CASO(senha_sem_permissao_para_todos_guarda_so_para_a_conta) {
    ComCentral ui;
    falso::S().wifi.recusaSalvar = ERROR_ACCESS_DENIED;
    PedirSenha();
    Digitar(L"segredo123");
    Tecla(VK_RETURN);
    CONFERE(Aguardar(3000, [] { return Q.page == PAGE_WIFI; }) < 3000);
    CONFERE(falso::S().wifi.salvos == (std::vector<DWORD>{0, WLAN_PROFILE_USER}));
}

CASO(senha_errada_nao_deixa_a_rede) {
    ComCentral ui;
    falso::S().wifi.motivo = 0x00048014;  // a rede não aceitou a chave
    PedirSenha();
    Digitar(L"errada123");
    Tecla(VK_RETURN);
    CONFERE(Aguardar(3000, [] { return g_key.state == KeyAsk::REFUSED; }) < 3000);
    CONFERE(Q.page == PAGE_WIFIKEY);
    CONFERE(falso::S().wifi.salvos.empty());
    CONFERE(Apagada());
    CONFERE(!NoLog(L"errada123"));
    Digitar(L"o");  // digitar de novo tira o aviso
    CONFERE(g_key.state == KeyAsk::TYPING);
}

CASO(senha_o_windows_nao_deixa_conectar) {
    ComCentral ui;
    falso::S().wifi.recusaConectar = ERROR_ACCESS_DENIED;
    PedirSenha();
    Digitar(L"segredo123");
    Tecla(VK_RETURN);
    CONFERE(Aguardar(3000, [] { return g_key.state == KeyAsk::BLOCKED; }) < 3000);
    CONFERE(falso::S().wifi.salvos.empty());
    CONFERE(NoLog(L"não conectou"));
    CONFERE(!NoLog(L"segredo"));
}

CASO(senha_curta_ou_com_letra_que_o_wifi_nao_aceita) {
    ComCentral ui;
    PedirSenha();
    Digitar(L"1234567");
    Tecla(VK_RETURN);
    CONFERE(falso::S().wifi.perfil.empty() && g_key.state == KeyAsk::TYPING);
    Digitar(L"çé");  // não entram
    IGUAL(g_key.key.n, 7u);
    Tecla(VK_BACK);
    IGUAL(g_key.key.n, 6u);
    CONFERE(!g_key.key.s[6]);
    for (int i = 0; i < 80; i++)
        Digitar(L"z");
    IGUAL(g_key.key.n, 64u);
    CONFERE(!g_key.key.Valid());  // 64 só valem como a chave pronta, em hexadecimal
}

CASO(senha_some_ao_sair_da_pagina) {
    ComCentral ui;
    PedirSenha();
    Digitar(L"segredo123");
    Tecla(VK_ESCAPE);
    CONFERE(Apagada() && Q.page == PAGE_WIFI);
    AskKey(RedeDeCasa());
    Digitar(L"segredo123");
    CloseControl();
    CONFERE(Apagada());
    PedirSenha();
    Digitar(L"segredo123");
    ToggleControl(PAGE_SOUND, B_VOLUME);  // outro ícone da barra, com o painel aberto
    CONFERE(Apagada() && Q.page == PAGE_SOUND);
    CONFERE(GetWindowLongW(Q.p.win.hwnd, GWL_EXSTYLE) & WS_EX_NOACTIVATE);
    CONFERE(!Q.p.key);
}

CASO(senha_colada_e_o_perfil_apagado) {
    falso::S().colar = L"colada123\r\nsegunda linha";
    Secret s;
    s.Paste();
    IGUAL(std::wstring(s.s), L"colada123");
    ProfileText p;
    const wchar_t* onde = p.xml.data();
    const size_t cabe = p.xml.capacity();
    WifiProfile(p, RedeDeCasa(), s);
    CONFERE(p.xml.data() == onde);  // não cresceu: nenhuma cópia ficou para trás
    p.Clear();
    CONFERE(std::all_of(onde, onde + cabe, [](wchar_t c) { return !c; }));
    s.Clear();
    for (int i = 0; i < 64; i++)
        s.Add(L'a');
    CONFERE(s.Valid() && s.Raw());
    WifiProfile(p, RedeDeCasa(), s);
    CONFERE(p.xml.find(L"<keyType>networkKey</keyType>") != std::wstring::npos);
}

////////////////////////////////////////////////////////////////////////////////
// Cantos ativos

static int Vezes(const wchar_t* efeito) {
    return (int)std::count(falso::S().efeitos.begin(), falso::S().efeitos.end(), efeito);
}

// O mouse num canto da tela principal: 0 em cima à esquerda, 1 à direita, 2 embaixo à
// esquerda, 3 à direita. Na barra, se houver, ou na janela do canto.
static void AoCanto(int canto) {
    const RECT r = CornerRect(g_screens[0], canto);
    falso::S().mouse = {canto & 1 ? r.right - 1 : r.left, canto & 2 ? r.bottom - 1 : r.top};
    if (canto < 2 && B.win.hwnd) {
        SendMessageW(B.win.hwnd, WM_MOUSEMOVE, 0, MAKELPARAM(falso::S().mouse.x - g_screens[0].mon.left, 0));
        return;
    }
    for (auto& c : g_cornerWins)
        if (c.corner == canto && SameScreen(c.at, g_screens[0]))
            SendMessageW(c.hwnd, WM_MOUSEMOVE, 0, 0);
}

// E de volta ao meio da tela.
static void ForaDoCanto() {
    falso::S().mouse = {g_screens[0].mon.left + 500, g_screens[0].mon.top + 400};
    for (auto& c : g_cornerWins)
        SendMessageW(c.hwnd, WM_MOUSELEAVE, 0, 0);
    if (B.win.hwnd)
        SendMessageW(B.win.hwnd, WM_MOUSELEAVE, 0, 0);
}

static void Cantos(const char* se, const char* sd, const char* ie, const char* id) {
    falso::Definir("cornerTopLeft", se);
    falso::Definir("cornerTopRight", sd);
    falso::Definir("cornerBottomLeft", ie);
    falso::Definir("cornerBottomRight", id);
    LoadSettings();
    g_corner = {};  // o canto em que o caso anterior parou
}

CASO(cantos_vem_desligados) {
    for (auto& c : S.corner)
        IGUAL(c, L"");
    Cantos("none", "hibernar", "", "none");  // um valor que não existe também não faz nada
    for (auto& c : S.corner)
        IGUAL(c, L"");
    ComCentral ui;
    CONFERE(g_cornerWins.empty());
    AoCanto(0);
    CONFERE(!g_corner.waiting);
}

CASO(cantos_agem_uma_vez_por_visita) {
    Cantos("none", "none", "desktop", "lock");
    ComCentral ui;
    IGUAL(g_cornerWins.size(), 2u);  // só os de baixo têm ação
    for (auto& c : g_cornerWins) {
        RECT r{}, quer = CornerRect(c.at, c.corner);
        GetWindowRect(c.hwnd, &r);
        CONFERE(EqualRect(&r, &quer));
    }
    AoCanto(3);
    CONFERE(g_corner.waiting);
    IGUAL(Vezes(L"bloquear"), 0);  // o mouse precisa esperar
    Aguardar(3000, [] { return Vezes(L"bloquear") > 0; });
    IGUAL(Vezes(L"bloquear"), 1);
    // Parado no canto, ou de volta dele depois do desbloqueio, não age de novo.
    AoCanto(3);
    ambiente::Esperar(kCornerOutMs + kCornerMs + 100);
    AoCanto(3);
    ambiente::Esperar(kCornerMs + 100);
    IGUAL(Vezes(L"bloquear"), 1);
    // Nem depois de a interface ser refeita com ele ali.
    DestroyCorners();
    CreateCorners();
    AoCanto(3);
    ambiente::Esperar(kCornerMs + 100);
    IGUAL(Vezes(L"bloquear"), 1);
    ForaDoCanto();
    AoCanto(3);
    Aguardar(3000, [] { return Vezes(L"bloquear") > 1; });
    IGUAL(Vezes(L"bloquear"), 2);
    // O outro canto manda as teclas da área de trabalho.
    ForaDoCanto();
    const int antes = falso::S().entradas;
    AoCanto(2);
    Aguardar(3000, [&] { return falso::S().entradas > antes; });
    IGUAL(falso::S().entradas - antes, 4);
    // Um clique no canto não espera.
    ForaDoCanto();
    AoCanto(3);
    SendMessageW(g_cornerWins.back().hwnd, WM_LBUTTONUP, 0, 0);
    IGUAL(Vezes(L"bloquear"), 3);
}

CASO(cantos_nao_agem_por_engano) {
    Cantos("none", "none", "none", "lock");
    ComCentral ui;
    auto tenta = [] {
        ForaDoCanto();
        AoCanto(3);
        ambiente::Esperar(kCornerMs + 150);
        return Vezes(L"bloquear");
    };
    falso::S().teclas.insert(VK_LBUTTON);  // arrastando alguma coisa
    IGUAL(tenta(), 0);
    falso::S().teclas.clear();
    g_locked = true;
    IGUAL(tenta(), 0);
    g_locked = false;
    // Saindo antes da hora.
    ForaDoCanto();
    AoCanto(3);
    ForaDoCanto();
    ambiente::Esperar(kCornerMs + 150);
    IGUAL(Vezes(L"bloquear"), 0);
    // Sob um app em tela cheia, a janela do canto some.
    g_covering[g_screens[0].name] = g_ctl;
    ShowCorners();
    CONFERE(!IsWindowVisible(g_cornerWins[0].hwnd));
    IGUAL(tenta(), 0);
    g_covering.clear();
    ShowCorners();
    CONFERE(IsWindowVisible(g_cornerWins[0].hwnd));
    IGUAL(tenta(), 1);
}

CASO(cantos_de_cima_sao_da_barra) {
    Cantos("start", "control", "none", "none");
    ComCentral ui;
    CONFERE(g_cornerWins.empty());
    AoCanto(0);
    CONFERE(g_corner.waiting);
    Aguardar(3000, [] { return N.p.Open(); });
    CONFERE(N.p.Open() && !N.spot);
    AoCanto(0);  // parado ali, não fecha o que abriu
    ambiente::Esperar(kCornerMs + 150);
    CONFERE(N.p.Open());
    CloseStart();
    // O meio da barra não é canto.
    ForaDoCanto();
    falso::S().mouse = {g_screens[0].mon.left + 300, g_screens[0].mon.top};
    SendMessageW(B.win.hwnd, WM_MOUSEMOVE, 0, MAKELPARAM(300, 0));
    CONFERE(!g_corner.waiting);
    // Um clique ali é para o que está na barra.
    ForaDoCanto();
    AoCanto(1);
    CONFERE(g_corner.waiting);
    SendMessageW(B.win.hwnd, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(g_screens[0].mon.right - g_screens[0].mon.left - 1, 0));
    ambiente::Esperar(kCornerMs + 150);
    CONFERE(!Q.p.Open());
    ForaDoCanto();
    AoCanto(1);
    Aguardar(3000, [] { return Q.p.Open(); });
    CONFERE(Q.p.Open() && Q.page == PAGE_MAIN);
}

CASO(cantos_sem_barra_tem_os_quatro) {
    falso::Definir("menuBar", "false");
    Cantos("search", "notifications", "taskview", "lock");
    ComCentral ui;
    IGUAL(g_cornerWins.size(), 4u);
    const int antes = falso::S().entradas;
    AoCanto(1);
    Aguardar(3000, [&] { return falso::S().entradas > antes; });
    IGUAL(falso::S().entradas - antes, 4);  // Win+N
    ForaDoCanto();
    AoCanto(0);
    Aguardar(3000, [] { return N.p.Open(); });
    CONFERE(N.p.Open() && N.spot);
}

////////////////////////////////////////////////////////////////////////////////
// Clima: a previsão, a unidade e o sol

// Uma resposta como a do serviço, com dados inventados, para quinta, 24/12/2026, em diante.
static std::string Previsao(int fuso = -10800) {
    return R"({"utc_offset_seconds":)" + std::to_string(fuso) + R"(,
        "current":{"temperature_2m":26.6,"weather_code":2,"is_day":1},
        "results":[{"latitude":-10,"longitude":-50,"name":"Cidade"}],
        "daily":{"time":["2026-12-24","2026-12-25","2026-12-26"],"weather_code":[2,61,95],
          "temperature_2m_max":[30.4,27.6,null],"temperature_2m_min":[20.6,19.4,-0.4],
          "sunrise":["2026-12-24T05:09","2026-12-25T05:10","2026-12-26T05:11"],
          "sunset":["2026-12-24T19:45","2026-12-26T00:30","2026-12-26T19:46"]}})";
}

struct ComInternet {
    ComInternet(std::string corpo, int status = 200) {
        falso::R() = {};
        falso::R().status = status;
        falso::R().corpo = std::move(corpo);
    }
    ~ComInternet() { falso::R() = {}; }
};

CASO(clima_previsao_lida) {
    ComInternet net(Previsao());
    Weather w;
    std::wstring sol;
    CONFERE(ReadForecast({true, -10, -50, L"Cidade"}, w, sol));
    IGUAL(lround(w.temp), 27);
    IGUAL(w.code, 2);
    IGUAL(w.city, L"Cidade");
    IGUAL(w.days.size(), 2u);  // o dia incompleto é pulado
    if (w.days.size() == 2) {
        IGUAL(DayKey(w.days[0].date), 20261224);
        IGUAL((int)w.days[0].date.wDayOfWeek, 4);
        IGUAL(w.days[1].code, 61);
        IGUAL(lround(w.days[1].max), 28);
    }
    IGUAL(sol, L"20261224 309 1185;20261225 310 1470;");
    // Um pedido só, ao mesmo serviço, levando só as coordenadas.
    IGUAL(falso::R().pedidos.size(), 1u);
    IGUAL(falso::R().pedidos.at(0),
          L"https://api.open-meteo.com/v1/forecast?latitude=-10.000&longitude=-50.000&current=temperature_2m,weather_code,is_day"
          L"&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset&timezone=auto&forecast_days=7");
}

CASO(clima_resposta_incompleta_ou_invalida) {
    Place lugar{true, -10, -50, L"Cidade"};
    // Lugar de outro fuso: a previsão vale, os horários do sol não.
    {
        ComInternet net(Previsao(32400));
        Weather w;
        std::wstring sol;
        CONFERE(ReadForecast(lugar, w, sol));
        IGUAL(w.days.size(), 2u);
        IGUAL(sol, L"");
    }
    for (const char* daily : {"", R"(,"daily":null)", R"(,"daily":{})", R"(,"daily":{"time":["x","2026-13-40"]})", R"(,"daily":{"time":5})",
                              R"(,"daily":{"time":["2026-12-24"],"weather_code":[],"temperature_2m_max":"a"})"}) {
        ComInternet net(std::string(R"({"current":{"temperature_2m":10})") + daily + "}");
        Weather w;
        std::wstring sol;
        CONFERE(ReadForecast(lugar, w, sol));  // o tempo de agora continua valendo
        IGUAL(w.days.size(), 0u);
        IGUAL(sol, L"");
    }
    for (const char* corpo : {"", "<html>", "{}", "[1]", R"({"current":{}})"}) {
        ComInternet net(corpo);
        Weather w;
        std::wstring sol;
        CONFERE(!ReadForecast(lugar, w, sol));
    }
    ComInternet net(Previsao(), 429);
    Weather w;
    std::wstring sol;
    CONFERE(!ReadForecast(lugar, w, sol));
}

CASO(clima_fahrenheit_conforme_a_regiao) {
    // Pelo país das opções de região, e não pelo idioma nem pelo formato dos números.
    IGUAL(Degrees(27), Tr(L"27°", L"81°"));
    falso::S().pais = L"US";
    IGUAL(Degrees(0), L"32°");
    IGUAL(Degrees(-40), L"-40°");
    IGUAL(Degrees(26.6), L"80°");
    falso::S().pais = L"BR";
    IGUAL(Degrees(26.6), L"27°");
    IGUAL(Degrees(-0.4), L"0°");
    falso::S().pais = L"GB";
    IGUAL(Degrees(100), L"100°");
}

// O que o clima deixou em um caso não vale no seguinte.
struct ComPrevisao {
    ComPrevisao() {
        CreateUi();
        Weather w{true, true, 27, 2, L"Cidade"};
        for (int i = -1; i < 8; i++) {  // ontem e mais oito dias
            Forecast d{Em(2026, 12, 24 + i), 2, 30.0 + i, 20.0 + i};
            w.days.push_back(d);
        }
        std::lock_guard l(g_weatherLock);
        g_weather = w;
    }
    ~ComPrevisao() {
        CloseControl();
        DestroyUi();
        std::lock_guard l(g_weatherLock);
        g_weather = {};
    }
};

CASO(clima_painel_ao_clicar_no_widget) {
    ComPrevisao ui;
    CONFERE(W1.hwnd);
    falso::S().efeitos.clear();
    SendMessageW(W1.hwnd, WM_LBUTTONUP, 0, 0);
    CONFERE(Q.p.Open() && Q.page == PAGE_WEATHER);
    {
        std::lock_guard l(g_weatherLock);
        auto dias = NextDays(g_weather);
        IGUAL(dias.size(), 6u);  // de hoje em diante
        IGUAL(dias.empty() ? 0 : DayKey(dias[0].date), 20261224);
    }
    IGUAL(Q.p.h, 152 + 6 * 32.f);
    // Ao lado do widget, sem cobrir nem ele nem o calendário.
    RECT a = Q.p.Bounds(), b, x;
    for (HWND w : {W1.hwnd, W2.hwnd}) {
        GetWindowRect(w, &b);  // a janela do widget é só o vidro, sem sombra em volta
        CONFERE(!IntersectRect(&x, &a, &b));
    }
    CONFERE(a.left >= g_mon.left && a.bottom <= g_mon.bottom);
    IGUAL(falso::S().efeitos.size(), 0u);  // o app Clima só abre pelo link
    SendMessageW(W1.hwnd, WM_LBUTTONUP, 0, 0);
    CONFERE(!Q.p.Open());
    // Sem dados, o painel abre assim mesmo.
    {
        std::lock_guard l(g_weatherLock);
        g_weather = {};
    }
    Q.closedAt = 0;
    SendMessageW(W1.hwnd, WM_LBUTTONUP, 0, 0);
    CONFERE(Q.p.Open());
    IGUAL(Q.p.h, 134.f);
}

CASO(clima_por_do_sol_no_modo_por_horario) {
    auto as = [](int h, int m, int dia = 24) {
        falso::S().agora = Em(2026, 12, dia, h, m);
        return DayTime();
    };
    falso::Guardados()[L"sunTimes"] = L"20261224 309 1185;20261225 310 1186;=Cidade";
    IGUAL(as(5, 8), false);
    IGUAL(as(5, 9), true);
    IGUAL(as(19, 44), true);
    IGUAL(as(19, 45), false);
    IGUAL(as(19, 45, 25), true);
    // Um dia que não veio, o widget desligado ou outra cidade: 6h e 18h.
    IGUAL(as(19, 0, 26), false);
    IGUAL(as(5, 30, 26), false);
    S.weather = false;
    IGUAL(as(19, 0), false);
    S.weather = true;
    S.city = L"Outra";
    IGUAL(as(19, 0), false);
    S.city = L"Cidade";
    IGUAL(as(19, 0), true);
    // Guardado estragado não atrapalha.
    for (PCWSTR ruim : {L"", L"=Cidade", L";;;;=Cidade", L"20261224=Cidade", L"20261224 abc def;=Cidade", L"20261224 1300 200;=Cidade",
                        L"20261224 -5 900;=Cidade", L"20261224 100 9999;=Cidade", L"20261224 309 1185", L"xyz=Cidade"}) {
        falso::Guardados()[L"sunTimes"] = ruim;
        IGUAL(as(19, 0), false);
        IGUAL(as(12, 0), true);
    }
    // O sol que se põe depois da meia-noite.
    falso::Guardados()[L"sunTimes"] = L"20261224 240 1470;=Cidade";
    IGUAL(as(23, 59), true);
}

// O caminho inteiro: às 19h, sem dados, é noite; a previsão chega, o sol só se põe às 19h45, e o
// modo claro volta. Na próxima vez, já começa certo.
CASO(clima_modo_escuro_segue_o_sol) {
    ComInternet net(Previsao());
    falso::S().agora = Em(2026, 12, 24, 19, 0);
    falso::DefinirModoEscuro(true);
    falso::Definir("appearance", "schedule");
    LoadSettings();
    IGUAL(WantedDark(), 1);
    CreateUi();
    CONFERE(AppsDark());
    Aguardar(5000, [] {
        std::lock_guard l(g_weatherLock);
        return g_weather.ok;
    });
    Aguardar(3000, [] { return !AppsDark() && g_scheduleDay == 1; });
    CONFERE(!AppsDark() && !SystemDark());
    IGUAL(WantedDark(), 0);
    DestroyUi();
    IGUAL(falso::Guardados()[L"sunTimes"], L"20261224 309 1185;20261225 310 1470;=Cidade");
    falso::R() = {};  // sem internet
    IGUAL(WantedDark(), 0);
    std::lock_guard l(g_weatherLock);
    g_weather = {};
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
    CONFERE(!maior(L"2.9", L"2.10"));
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

////////////////////////////////////////////////////////////////////////////////
// Partida: a lista de apps e os ícones chegam de outras threads

static ItemPtr NoDock(PCWSTR chave) {
    for (auto& i : D.items)
        if (i->key == chave)
            return i;
    return nullptr;
}

// Os apps de demonstração sem os ícones já carregados.
static void SemIcones(std::initializer_list<PCWSTR> chaves) {
    for (auto k : chaves)
        Db.byAumid[k]->icon = nullptr;
}

CASO(dock_icone_chega_depois) {
    ComIlha ui;
    DestroyUi();
    SemIcones({L"exemplo.navegador", L"exemplo.correio"});
    ambiente::C().atrasoIcone = 300;
    CreateUi();
    auto i = NoDock(L"exemplo.navegador");
    CONFERE(i && i->drawn && !i->app->icon);  // o Dock não esperou ícone nenhum
    IGUAL((int)i->app->dockIcon, (int)App::Asked);
    float largura = i->w;
    CONFERE(Aguardar(3000, [] { return NoDock(L"exemplo.navegador")->app->icon && NoDock(L"exemplo.correio")->app->icon; }) < 3000);
    IGUAL((int)i->app->dockIcon, (int)App::NotAsked);
    IGUAL(i->app->icon->w, 256);
    IGUAL(i->w, largura);
    IGUAL(ambiente::C().leiturasIcone.load(), 2);
}

CASO(dock_icone_que_nunca_chega) {
    ComIlha ui;
    DestroyUi();
    SemIcones({L"exemplo.navegador", L"exemplo.correio", L"exemplo.musica"});
    ambiente::C().semResposta = {L"exemplo.navegador"};
    CreateUi();
    // Um preso não segura os outros.
    CONFERE(Aguardar(3000, [] { return NoDock(L"exemplo.correio")->app->icon && NoDock(L"exemplo.musica")->app->icon; }) < 3000);
    auto i = NoDock(L"exemplo.navegador");
    CONFERE(!i->app->icon && i->drawn);
    IGUAL(i->w, NoDock(L"exemplo.correio")->w);
    // Uma troca de opções no meio não pede o mesmo ícone de novo.
    Rebuild();
    ambiente::Esperar(100);
    IGUAL(ambiente::C().leiturasIcone.load(), 3);
    CONFERE(NoDock(L"exemplo.navegador")->drawn);
    ambiente::C().soltar = true;
    CONFERE(Aguardar(3000, [] { return Db.byAumid[L"exemplo.navegador"]->dockIcon == App::NoIcon; }) < 3000);
}

CASO(dock_icone_com_falha) {
    ComIlha ui;
    DestroyUi();
    SemIcones({L"exemplo.navegador"});
    ambiente::C().semIcone = {L"exemplo.navegador"};
    CreateUi();
    CONFERE(Aguardar(3000, [] { return Db.byAumid[L"exemplo.navegador"]->dockIcon == App::NoIcon; }) < 3000);
    RefreshDock();  // o mesmo item não insiste
    ambiente::Esperar(100);
    IGUAL(ambiente::C().leiturasIcone.load(), 1);
    Rebuild();  // um Dock novo tenta outra vez
    ambiente::Esperar(100);
    IGUAL(ambiente::C().leiturasIcone.load(), 2);
}

CASO(dock_espera_a_lista_de_apps) {
    ComIlha ui;
    DestroyUi();
    Db = {};
    g_appsPending = true;
    CreateUi();
    CONFERE(B.win.hwnd && !D.win.hwnd);
    CONFERE(N.pins.empty() || Db.byAumid.empty());
    Rebuild();  // opções trocadas antes de a lista chegar
    CONFERE(B.win.hwnd && !D.win.hwnd);
    OnStartData(DATA_APPS, (LPARAM) new AppDb(ficticio::Lista()));
    CONFERE(!g_appsPending && D.win.hwnd && NoDock(L"exemplo.navegador"));
    CONFERE(!N.apps.empty() && !N.pins.empty());
}

CASO(dock_nao_espera_para_sempre) {
    ComIlha ui;
    DestroyUi();
    Db = {};
    g_appsPending = true;
    CreateUi();
    SendMessageW(g_ctl, WM_TIMER, TIMER_APPS, 0);  // a leitura passou do limite
    CONFERE(!g_appsPending && D.win.hwnd && NoDock(L":start") && NoDock(L":trash"));
    OnStartData(DATA_APPS, (LPARAM) new AppDb(ficticio::Lista()));  // e chegou depois
    CONFERE(NoDock(L"exemplo.navegador") && !N.apps.empty());
}

////////////////////////////////////////////////////////////////////////////////
// Animações pelo compositor

// O Iniciar como o compositor o mostra.
static imagem::Imagem Retrato() {
    compositor::Quadro q;
    q.tela = compositor::Fundo(g_mon.right - g_mon.left, g_mon.bottom - g_mon.top, false);
    q.desfoque = 27 * g_scale;
    q.Janela(N.p.win, 0);
    return q.tela;
}

// Um Dock que se esconde, com os movimentos ligados.
struct ComDockAnimado : ComIlha {
    ComDockAnimado() {
        falso::S().animacoes = true;
        S.dockMode = L"autohide";
        UpdateDockVisibility();
        ambiente::Esperar(600);
    }
    ~ComDockAnimado() { falso::S().animacoes = false; }
};
static void Mostrar(bool sim) {
    D.inside = sim;
    UpdateDockVisibility();
    DockLayout();
}
static bool DockParado() { return !D.sliding && !D.magging && !(g_frameRun & 1) && !KillTimer(g_ctl, TIMER_SLIDE); }
// Espera o movimento acabar: contar um tempo fixo falha num computador engasgado.
static void EsperarDock() {
    Aguardar(3000, [] { return !D.sliding && !D.magging && !(g_frameRun & 1); });
}

CASO(dock_desliza_e_volta_no_meio) {
    ComDockAnimado ui;
    CONFERE(!D.sliding && D.slide == 1);
    int faixa = D.hitRect.bottom - D.hitRect.top;
    CONFERE(faixa <= (int)ceilf(2 * g_scale) && D.hitRect.bottom == g_mon.bottom);  // oculto, só a beirada
    D.mouseX = -10000;  // nenhum ícone sob o mouse
    Mostrar(true);
    CONFERE(D.sliding);
    EsperarDock();
    CONFERE(DockParado() && D.slide == 0);
    RECT inteiro = D.hitRect;
    CONFERE(inteiro.bottom - inteiro.top > faixa * 10);
    Mostrar(false);
    D.slideAt = Millis() - 60;  // um ponto conhecido do caminho
    SlideStep();
    CONFERE(D.sliding && D.slide > 0 && D.slide < 1);
    float onde = SlideNow();
    Mostrar(true);  // voltou no meio: parte de onde estava
    CONFERE(D.sliding && fabsf(D.slideFrom - onde) < .1f);
    EsperarDock();
    CONFERE(DockParado() && D.slide == 0 && EqualRect(&D.hitRect, &inteiro));
    Mostrar(false);
    EsperarDock();
    CONFERE(DockParado() && D.slide == 1 && D.hitRect.bottom - D.hitRect.top == faixa);
}

CASO(dock_amplia_nos_quadros) {
    ComDockAnimado ui;
    D.mouseX = -10000;
    Mostrar(true);
    EsperarDock();
    auto& it = *D.items[D.items.size() / 2];
    float base = it.w;
    LONG topo = D.hitRect.top;
    Mostrar(false);
    EsperarDock();
    D.mouseX = it.x + it.w / 2;
    Mostrar(true);
    CONFERE(g_frameRun & 1);  // os quadros só enquanto algo se anima
    EsperarDock();
    CONFERE(DockParado() && D.mag == 1);
    CONFERE(it.w > base * 1.2f && D.hitRect.top < topo);  // a área clicável acompanha o desenho
    Mostrar(false);
    EsperarDock();
    CONFERE(DockParado() && D.mag == 0 && D.slide == 1);
}

CASO(dock_lixeira_avisa) {
    WCHAR temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    std::wstring pasta = std::wstring(temp) + L"macui-teste-lixeira-" + std::to_wstring(GetCurrentProcessId());
    CreateDirectoryW(pasta.c_str(), nullptr);
    ambiente::C().lixeiras = {{pasta, 1, true}};  // no lugar das lixeiras de verdade
    {
        ComIlha ui;
        CheckTrash(true);
        CONFERE(Aguardar(3000, [] { return g_trashWatch.size() == 1; }) < 3000);
        ambiente::Esperar(300);
        falso::S().consultasLixeira = 0;
        HANDLE f = CreateFileW((pasta + L"\\$R000001.txt").c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, 0, nullptr);
        CONFERE(f != INVALID_HANDLE_VALUE);
        CloseHandle(f);
        CONFERE(Aguardar(3000, [] { return falso::S().consultasLixeira >= 1; }) < 2000);  // bem antes da próxima verificação
        ambiente::Esperar(300);
        falso::S().consultasLixeira = 0;
        DeleteFileW((pasta + L"\\$R000001.txt").c_str());  // esvaziar também avisa
        CONFERE(Aguardar(3000, [] { return falso::S().consultasLixeira >= 1; }) < 2000);
        DestroyDock();
        CONFERE(g_trashWatch.empty());
    }
    RemoveDirectoryW(pasta.c_str());
}

CASO(iniciar_rele_os_apps_quando_mudam) {
    WCHAR temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    std::wstring pasta = std::wstring(temp) + L"macui-teste-programas-" + std::to_wstring(GetCurrentProcessId()), grupo = pasta + L"\\Grupo";
    CreateDirectoryW(pasta.c_str(), nullptr);
    CreateDirectoryW(grupo.c_str(), nullptr);
    ambiente::C().fontes = {{pasta}, L""};
    ambiente::C().apps = ficticio::Lista();
    {
        ComIlha ui;
        WatchApps();
        IGUAL(g_appSources.size(), 1u);
        auto lidas = [](int n) { return Aguardar(2000, [n] { return ambiente::C().leiturasApps >= n; }) < 2000; };
        g_appsChanged = true;  // o que os casos anteriores leram não conta
        ToggleStart(false);  // a primeira abertura lê
        CONFERE(lidas(1));
        CloseStart();
        N.closedAt = 0;
        ambiente::Esperar(100);
        ToggleStart(false);  // sem nada mudar, não lê de novo
        ambiente::Esperar(200);
        IGUAL(ambiente::C().leiturasApps.load(), 1);
        CloseStart();
        N.closedAt = 0;
        HANDLE f = CreateFileW((grupo + L"\\App novo.lnk").c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, 0, nullptr);
        CONFERE(f != INVALID_HANDLE_VALUE);
        CloseHandle(f);
        CONFERE(Aguardar(2000, [] { return g_appsChanged.load(); }) < 2000);
        ToggleStart(false);  // um atalho novo: lê de novo
        CONFERE(lidas(2));
        CloseStart();
        StopAppWatch();
    }
    DeleteFileW((grupo + L"\\App novo.lnk").c_str());
    RemoveDirectoryW(grupo.c_str());
    RemoveDirectoryW(pasta.c_str());
}

CASO(iniciar_parado_nao_redesenha) {
    ComIlha ui;
    ToggleStart(false);
    ambiente::Esperar(100);
    static int desenhos;
    N.p.paint = [](Canvas& c) {
        desenhos++;
        PaintStart(c);
    };
    N.p.Paint();
    CONFERE(N.p.caret.vis && N.p.caret.vis.IsVisible());
    desenhos = 0;
    // O cursor pisca em uma camada própria.
    int acesos = 0, apagados = 0;
    for (ULONGLONG t = GetTickCount64(); GetTickCount64() - t < 1800;) {
        ambiente::Esperar(40);
        (N.p.caret.vis.IsVisible() ? acesos : apagados)++;
    }
    CONFERE(acesos > 5 && apagados > 5);
    IGUAL(desenhos, 0);
    // O mouse sobre um app acende o realce sem redesenhar; clicado, escurece.
    auto centro = [](const Region& r) { return MAKELPARAM((int)(((r.r.left + r.r.right) / 2 + kMargin) * g_scale), (int)(((r.r.top + r.r.bottom) / 2 - N.p.slid + kMargin) * g_scale)); };
    int app = -1;
    for (int i = 0; i < (int)N.p.regs.size() && app < 0; i++)
        if (N.p.regs[i].rolls)
            app = i;
    CONFERE(app >= 0);
    SendMessageW(N.p.win.hwnd, WM_MOUSEMOVE, 0, centro(N.p.regs[app]));
    CONFERE(N.p.lamp.vis && N.p.lamp.vis.IsVisible());
    IGUAL(desenhos, 0);
    auto onde = N.p.lamp.vis.Offset();
    CONFERE(app + 1 < (int)N.p.regs.size());
    SendMessageW(N.p.win.hwnd, WM_MOUSEMOVE, 0, centro(N.p.regs[app + 1]));
    CONFERE(N.p.lamp.vis.IsVisible() && N.p.lamp.vis.Offset().x > onde.x);
    SendMessageW(N.p.win.hwnd, WM_MOUSELEAVE, 0, 0);
    CONFERE(!N.p.lamp.vis.IsVisible());
    IGUAL(desenhos, 0);
    // Mudar a altura usa a mesma sombra.
    float sombra = N.p.shadowFor;
    CONFERE(sombra != 0);
    N.p.Place(N.p.w, N.p.h - 60, N.p.x, N.p.y);
    CONFERE(N.p.shadowFor == sombra && N.p.shadow.Size().y > 0);
    CloseStart();
    CONFERE(!N.p.lamp.vis && !N.p.caret.vis && N.p.shadowFor == 0);
}

CASO(iniciar_rola_sem_redesenhar) {
    ComIlha ui;
    falso::S().animacoes = true;
    ToggleStart(false);
    ambiente::Esperar(300);
    N.all = true;
    static int desenhos;
    desenhos = 0;
    N.p.paint = [](Canvas& c) {
        desenhos++;
        PaintStart(c);
    };
    N.p.Paint();
    CONFERE(N.limit > 300 && N.p.roll.port && N.p.roll.thumb.vis.IsVisible());
    float topo = N.p.roll.sheet.Offset().y, barra = N.p.roll.thumb.vis.Offset().y;
    desenhos = 0;
    ScrollTo(96);
    CONFERE(g_frameRun & 1);
    ambiente::Esperar(600);
    CONFERE(N.scroll == 96 && !(g_frameRun & 1));
    IGUAL(desenhos, 0);  // a folha se moveu, nada foi redesenhado
    CONFERE(N.p.roll.sheet.Offset().y == topo - roundf(96 * g_scale));
    CONFERE(N.p.roll.thumb.vis.Offset().y > barra);
    auto movido = Retrato();
    N.p.Paint();
    CONFERE(imagem::Comparar(movido, Retrato()).maior <= 7);  // rolar e redesenhar dão o mesmo
    topo = N.p.roll.sheet.Offset().y + roundf(96 * g_scale);
    // O clique cai no item que está na tela agora.
    int alvo = -1;
    for (int i = 0; i < (int)N.p.regs.size(); i++) {
        auto& r = N.p.regs[i];
        if (r.rolls && r.r.top - N.p.slid > N.p.roll.view.top + 40 && r.r.bottom - N.p.slid < N.p.roll.view.bottom - 40) {
            alvo = i;
            break;
        }
    }
    CONFERE(alvo >= 0);
    N.p.mx = (N.p.regs[alvo].r.left + N.p.regs[alvo].r.right) / 2;
    N.p.my = (N.p.regs[alvo].r.top + N.p.regs[alvo].r.bottom) / 2 - N.p.slid;
    IGUAL(N.p.Hit(), alvo);
    // Fora do recorte, o que está na folha não responde.
    N.p.my = N.p.roll.view.top - 2;
    for (int i = 0; i < (int)N.p.regs.size(); i++)
        CONFERE(!N.p.regs[i].rolls || !N.p.Over(N.p.regs[i]));
    // Longe: a folha é redesenhada algumas vezes, não a cada quadro.
    N.p.mx = N.p.my = -1;
    desenhos = 0;
    ScrollTo(N.limit);
    ambiente::Esperar(800);
    CONFERE(N.scroll == N.limit && desenhos >= 1 && desenhos < 12);
    falso::S().animacoes = false;
    ScrollTo(0);  // sem movimento, vai de uma vez
    CONFERE(N.scroll == 0 && !(g_frameRun & 1));
    CloseStart();
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: os avisos na interface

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

// O clique na ilha: qual janela é a de quem toca.
CASO(ilha_clique_escolhe_a_janela) {
    auto janela = [](PCWSTR own, PCWSTR app, PCWSTR exe, PCWSTR titulo) {
        PlayerWindow w;
        w.own = own, w.app = app, w.exe = exe, w.title = titulo;
        return w;
    };
    const std::vector<PlayerWindow> v = {
        janela(L"Exemplo.Notas", L"Exemplo.Notas", L"notas.exe", L"Faixa de exemplo - anotações"),
        janela(L"Chrome._crx_abc", L"Chrome._crx_abc", L"chrome.exe", L"App instalado como site"),
        janela(L"Chrome", L"Chrome", L"chrome.exe", L"Outra página - Navegador"),
        janela(L"Chrome", L"Chrome", L"chrome.exe", L"Faixa de exemplo - Navegador"),
        janela(L"", L"", L"Tocador.exe", L"Tocador"),
    };
    IGUAL(PickPlayer(v, L"Chrome", L"Faixa de exemplo"), 3);      // a do título, e não a das notas
    IGUAL(PickPlayer(v, L"Chrome", L"Nada parecido"), 2);         // a identidade antes do programa
    IGUAL(PickPlayer(v, L"Chrome._crx_abc", L"Nada"), 1);         // o site instalado, e não o navegador
    IGUAL(PickPlayer(v, L"tocador.exe", L""), 4);                 // a fonte é o nome do programa
    IGUAL(PickPlayer(v, L"Outro.App", L"Faixa de exemplo"), 3);   // navegador com outra identidade
    IGUAL(PickPlayer(v, L"Outro.App", L"Nada"), -1);
    IGUAL(PickPlayer(v, L"", L"Faixa de exemplo"), -1);
}

CASO(ilha_clique_escolhe_a_aba) {
    const std::vector<std::wstring> abas = {L"Notícias", L"Canal - Reprodução de áudio", L"Canção Nova - Vídeos", L"Canção Nova - Vídeos - Reprodução de áudio"};
    IGUAL(PickTab(abas, L"cancao nova", L""), 3);  // o título e o som, sem ligar para acentos
    IGUAL(PickTab(abas, L"Não está em nenhuma", L""), 1);  // a que tem som
    IGUAL(PickTab({L"A", L"Rádio da Banda"}, L"Música", L"Banda"), 1);
    IGUAL(PickTab({L"A - Audio playing", L"B"}, L"x", L""), 0);
    IGUAL(PickTab({L"A", L"B"}, L"Música", L"Banda"), -1);
}

static std::vector<HWND> g_procuradas;  // as janelas em que a aba foi procurada
static HWND g_daAba;

// O clique leva à janela já aberta, sem abrir o app outra vez.
CASO(ilha_clique_leva_ao_app_aberto) {
    ComIlha ui;
    const AppPtr app = FindAumid(L"Exemplo.Musica");
    g_track.source = app->aumid;
    g_track.title = L"Faixa de exemplo";
    HWND w = ambiente::JanelaDeExemplo(L"Outra coisa"), outra = ambiente::JanelaDeExemplo(L"Mais uma");
    falso::S().deOutros = {w, outra};
    g_resolved[w] = {4, app, GetTickCount64(), true};
    g_resolved[outra] = {4, FindAumid(L"Exemplo.Notas"), GetTickCount64(), true};
    falso::S().efeitos.clear();
    IslandOpenPlayer();
    CONFERE(GetForegroundWindow() == w);
    ambiente::Esperar(600);
    CONFERE(falso::S().efeitos.empty());
    CONFERE(!g_flight.hwnd);  // a placa da passagem não fica

    // No navegador, com outra aba à mostra, a música é procurada nas abas.
    g_playerWindow = [](HWND h) {
        PlayerWindow p = ReadPlayerWindow(h);
        p.exe = L"chrome.exe";
        return p;
    };
    g_daAba = outra;
    g_resolved[outra] = g_resolved[w];
    g_procuradas.clear();
    g_playerTab = [](const std::vector<HWND>& v, const std::wstring& titulo, const std::wstring&) {
        g_procuradas = v;
        return titulo == L"Faixa de exemplo" ? g_daAba : (HWND) nullptr;
    };
    falso::S().emFoco = nullptr;
    IslandOpenPlayer();
    CONFERE(Aguardar(3000, [] { return GetForegroundWindow() == g_daAba; }) < 3000);
    IGUAL((int)g_procuradas.size(), 2);
    g_playerWindow = ReadPlayerWindow;
    g_playerTab = PlayerTab;

    // Sem janela nenhuma (recolhido perto do relógio), o app é chamado.
    DestroyWindow(w);
    DestroyWindow(outra);
    falso::S().deOutros.clear();
    g_resolved.clear();
    falso::S().efeitos.clear();
    IslandOpenPlayer();
    CONFERE(Aguardar(3000, [] { return Houve(L"abrir exemplo:exemplo.musica"); }) < 3000);
}

CASO(ilha_cartao_e_comandos) {
    ComIlha ui;
    CONFERE(Vista(IslandView::Compact));
    g_island.Expand(true, GetTickCount64());
    IslandUpdate(false);
    IGUAL((int)I.view, (int)IslandView::Card);
    IGUAL(I.regs.size(), 4u);  // três botões e, fora deles, o resto do cartão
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
    // A mola anda pelo relógio e passa um pouco do alvo: num computador engasgado, a leitura
    // cairia depois disso. A partida é adiada um instante, para medir o começo dela.
    I.w.start = I.h.start = Millis() + 200;
    IslandHitArea();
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
    IGUAL(Saidas(r), Aviso(Tr(L"Carregador conectado", L"Charger connected"), L"", L""));
    // Mau contato: várias trocas seguidas não repetem o aviso.
    for (ULONGLONG t = 11000; t < 15000; t += 400)
        r.Power(84, t / 400 % 2, t);
    r.Power(84, true, 16000);
    r.Advance(30000);
    IGUAL(Saidas(r), L"");
    // Se no fim das trocas ficou diferente do que foi dito, um aviso só, depois.
    r.Power(84, false, 40000);
    IGUAL(Saidas(r), Aviso(Tr(L"Usando a bateria", L"On battery power"), L"", L""));
    r.Power(84, true, 41000);
    IGUAL(Saidas(r), L"");
    r.Advance(41000 + kPlugHold);
    IGUAL(Saidas(r), Aviso(Tr(L"Carregador conectado", L"Charger connected"), L"", L""));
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
////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: notificações. A central do Windows é de mentira, e os textos, inventados.

static NoteItem Nota(uint32_t id, const wchar_t* app, const wchar_t* titulo, const wchar_t* texto, const wchar_t* aumid = L"") {
    NoteItem n;
    n.id = id;
    n.aumid = aumid;
    n.app = app;
    n.title = titulo;
    n.text = texto;
    return n;
}
static NoteItem DoCorreio(uint32_t id, const wchar_t* titulo = L"Ana Exemplo", const wchar_t* texto = L"Texto inventado") {
    return Nota(id, L"Correio de exemplo", titulo, texto, L"Exemplo.Correio");
}

static NoteList Lista(std::initializer_list<NoteItem> itens, NoteList::Access acesso = NoteList::Allowed) {
    NoteList l;
    l.access = acesso;
    l.items = itens;
    return l;
}

static std::wstring Numeros(const std::vector<NoteItem>& v) {
    std::wstring s;
    for (auto& i : v)
        s += std::to_wstring(i.id) + L";";
    return s;
}
static std::wstring Numeros(const NoteCards& v) {
    std::wstring s;
    for (auto& i : v)
        s += std::to_wstring(i->id) + L";";
    return s;
}

CASO(notas_so_o_que_e_novo) {
    NoteRules r;
    std::vector<uint32_t> saiu;
    // O que já existe ao ligar não é anunciado.
    IGUAL(Numeros(r.Take(Lista({DoCorreio(1), DoCorreio(2)}), false, 0, saiu)), L"");
    IGUAL(Numeros(r.Take(Lista({DoCorreio(1), DoCorreio(2), DoCorreio(4), DoCorreio(3)}), false, 1000, saiu)), L"3;4;");
    IGUAL(Numeros(r.Take(Lista({DoCorreio(1), DoCorreio(2), DoCorreio(3), DoCorreio(4)}), false, 2000, saiu)), L"");
    CONFERE(saiu.empty());
    // O que saiu da central do Windows sai daqui.
    r.Take(Lista({DoCorreio(2)}), false, 3000, saiu);
    IGUAL(saiu.size(), (size_t)3);
    // Tela cheia ou bloqueada, Não Perturbe e logo depois de acordar: fica só na central,
    // e não volta a ser novidade depois.
    IGUAL(Numeros(r.Take(Lista({DoCorreio(2), DoCorreio(5)}), true, 4000, saiu)), L"");
    NoteList quieto = Lista({DoCorreio(2), DoCorreio(5), DoCorreio(6)});
    quieto.quiet = true;
    IGUAL(Numeros(r.Take(quieto, false, 5000, saiu)), L"");
    r.quietUntil = 20000;
    IGUAL(Numeros(r.Take(Lista({DoCorreio(2), DoCorreio(5), DoCorreio(6), DoCorreio(7)}), false, 6000, saiu)), L"");
    IGUAL(Numeros(r.Take(Lista({DoCorreio(2), DoCorreio(5), DoCorreio(6), DoCorreio(7)}), false, 30000, saiu)), L"");
    // Antigas demais, e as de um app cujo aviso a pessoa desligou.
    NoteItem velha = DoCorreio(8), muda = DoCorreio(9);
    velha.age = kNoteFresh + 1;
    muda.banner = false;
    IGUAL(Numeros(r.Take(Lista({velha, muda, DoCorreio(10)}), false, 31000, saiu)), L"10;");
}

CASO(notas_leitura_que_falha_ou_sem_permissao) {
    NoteRules r;
    std::vector<uint32_t> saiu;
    r.Take(Lista({DoCorreio(1)}), false, 0, saiu);
    // Uma falha não apaga o que se sabia: nada é repetido nem dado como removido.
    r.Take(Lista({}, NoteList::Failed), false, 1000, saiu);
    CONFERE(saiu.empty());
    IGUAL(Numeros(r.Take(Lista({DoCorreio(1), DoCorreio(2)}), false, 2000, saiu)), L"2;");
    // Permissão tirada e devolvida: o que juntou no meio não é notícia.
    r.Take(Lista({}, NoteList::Denied), false, 3000, saiu);
    IGUAL(Numeros(r.Take(Lista({DoCorreio(1), DoCorreio(2), DoCorreio(3)}), false, 4000, saiu)), L"");
}

static IslandEvent Cartao(std::initializer_list<uint32_t> ids, const wchar_t* aumid = L"a") {
    IslandEvent e;
    e.kind = Notice::Notification;
    e.group = L"note";
    e.ms = 7000;
    for (uint32_t id : ids) {
        auto n = std::make_shared<NoteCard>();
        n->id = id;
        n->aumid = aumid;
        n->app = aumid;
        n->title = L"t";
        e.cards.push_back(n);
    }
    return e;
}

CASO(notas_fila_juntam_sem_perder_e_cedem_aos_urgentes) {
    IslandQueue q;
    q.Publish(Aviso(Notice::Device, L"usb"), 0);
    q.Publish(Cartao({1}), 1000);  // a notificação passa à frente do aparelho
    IGUAL(q.now->group, L"note");
    q.Publish(Cartao({2}, L"b"), 2000);
    q.Publish(Cartao({4, 3}), 2500);
    IGUAL(Numeros(q.now->cards), L"4;3;2;1;");
    IGUAL(q.until, (ULONGLONG)9500);  // cada novidade renova o tempo
    // Volume e bateria fraca passam por cima; o cartão volta inteiro.
    q.Publish(Aviso(Notice::User, L"volume", 1600), 3000);
    q.Publish(Cartao({5}), 3100);
    q.Publish(Aviso(Notice::Alert, L"low", 8000), 3200);  // o volume é uma ação: passa na frente
    IGUAL(q.now->group, L"volume");
    q.Advance(4600);
    IGUAL(q.now->group, L"low");
    q.Advance(12600);
    IGUAL(q.now->group, L"note");
    IGUAL(Numeros(q.now->cards), L"5;4;3;2;1;");
    // O tempo acabar tira o cartão da tela e nada mais; depois, o aparelho.
    q.Advance(30000);
    IGUAL(q.now->group, L"usb");
    q.Advance(60000);
    CONFERE(!q.now && q.waiting.empty());
}

CASO(notas_nao_ficam_presas_com_o_mouse_em_cima) {
    IslandQueue q;
    q.Publish(Cartao({1}), 1000);
    q.Hover(true, 1500);
    q.Advance(1000 + 7000);
    CONFERE(q.now);  // o mouse segura
    IGUAL(q.Due(8000), (ULONGLONG)(1000 + kNoteMax));
    q.Advance(1000 + kNoteMax);
    CONFERE(!q.now);
}

CASO(notas_em_sequencia_dao_a_vez_ao_aparelho) {
    IslandQueue q;
    q.Publish(Cartao({1}), 0);
    q.Publish(Aviso(Notice::Device, L"power"), 500);
    ULONGLONG t = 0;
    uint32_t id = 2;
    for (; t < kNoteTurn - 5000; t += 5000)
        q.Publish(Cartao({id++}), t + 1000);
    IGUAL(q.now->group, L"note");
    q.Publish(Cartao({id++}), kNoteTurn + 100);
    IGUAL(q.now->group, L"power");  // chegou a vez dele
    q.Publish(Cartao({id++}), kNoteTurn + 500);
    IGUAL(q.now->group, L"power");  // e ninguém passa à frente
    q.Advance(kNoteTurn + 100 + 4000);
    IGUAL(q.now->group, L"note");
    IGUAL(q.now->cards.size(), (size_t)(id - 1));  // todas continuam lá
}

CASO(notas_linhas_do_cartao) {
    auto cartas = Cartao({5, 4, 3, 2, 1}).cards;
    auto linhas = NoteRows(cartas);  // um app só: as três mais novas
    IGUAL(linhas.size(), (size_t)3);
    IGUAL(linhas[0].card->id, 5u);
    IGUAL(linhas[2].card->id, 3u);
    IGUAL(NoteMore(cartas, linhas), 2);
    cartas[1]->aumid = L"b";
    cartas[3]->aumid = L"c";
    cartas[4]->aumid = L"d";
    linhas = NoteRows(cartas);  // vários: a mais nova de cada um, com a conta dele
    IGUAL(linhas.size(), (size_t)3);
    IGUAL(linhas[0].card->id, 5u);
    IGUAL(linhas[0].same, 2);
    IGUAL(linhas[1].card->id, 4u);
    IGUAL(linhas[2].card->id, 2u);
    IGUAL(NoteMore(cartas, linhas), 1);
    // Tirar uma não mexe nas outras.
    IslandQueue q;
    q.Publish(Cartao({3, 2, 1}), 0);
    q.DropCards([](const NoteCard& c) { return c.id == 2; }, 10);
    IGUAL(Numeros(q.now->cards), L"3;1;");
    q.DropCards([](const NoteCard&) { return true; }, 20);
    CONFERE(!q.now);
}

// A interface com as notificações: `opcao` como nas opções do mod.
struct ComNotas {
    std::unique_ptr<ComIlha> ui;
    HWND janela;  // faz o papel da janela de aviso do Windows
    ComNotas(const char* opcao = "on", std::initializer_list<NoteItem> antes = {}) {
        ambiente::C().semMidia = true;
        falso::Definir("islandNotifications", opcao);
        LoadSettings();
        ambiente::C().avisos.items = antes;
        ui = std::make_unique<ComIlha>();
        janela = ambiente::JanelaDeExemplo(L"Aviso de mentira");
        ambiente::Esperar(100);
    }
    ~ComNotas() {
        ui.reset();
        DestroyWindow(janela);
    }
    void Chegar(NoteItem n) {
        {
            std::lock_guard l(ambiente::C().trava);
            ambiente::C().avisos.items.push_back(n);
        }
        ToastWindow(janela, true);
        ambiente::Esperar(150);
    }
};

static std::wstring NoCartao() { return I.view == IslandView::Event && g_island.now ? Numeros(g_island.now->cards) : L""; }

// Clica no meio da área `i` do que a ilha mostra.
static void Clicar(size_t i) {
    CONFERE(i < I.regs.size());
    if (i >= I.regs.size())
        return;
    Rect r = I.regs[i].r;
    // O corpo do cartão também cobre o botão: clica longe dele.
    LPARAM p = PontoNaIlha(r.right - r.left > 100 ? r.left + 100 : (r.left + r.right) / 2, (r.top + r.bottom) / 2);
    SendMessageW(I.input, WM_LBUTTONDOWN, MK_LBUTTON, p);
    SendMessageW(I.input, WM_LBUTTONUP, 0, p);
    ambiente::Esperar(150);
}

static int Aberturas(const wchar_t* o) {
    return (int)std::count_if(falso::S().efeitos.begin(), falso::S().efeitos.end(), [o](auto& e) { return e.find(o) != e.npos; });
}

CASO(notas_desligadas_nao_leem_nada) {
    for (const char* opcao : {"invite", "off"}) {
        ComNotas n(opcao);
        n.Chegar(DoCorreio(1));
        IGUAL((int)ambiente::C().leiturasAvisos, 0);
        IGUAL((int)ambiente::C().vigiaAvisos, 0);
        CONFERE(I.view != IslandView::Event);
    }
}

CASO(notas_chegada_com_app_e_sem_identidade) {
    ComNotas n("on", {DoCorreio(1)});
    IGUAL((int)ambiente::C().vigiaAvisos, 1);
    IGUAL((int)ambiente::C().pedidosAcesso, 1);  // só na primeira leitura
    CONFERE(I.view != IslandView::Event);        // o que já existia não é anunciado
    n.Chegar(DoCorreio(2, L"Bia Exemplo", L"Vamos almoçar?"));
    IGUAL(NoCartao(), L"2;");
    CONFERE(g_island.now && g_island.now->cards[0]->entry && g_island.now->cards[0]->title == L"Bia Exemplo");
    IGUAL(I.regs.size(), (size_t)2);
    IGUAL(I.size.width, kIslandCard);
    n.Chegar(Nota(3, L"", L"Sem identidade", L"Um programa sem atalho"));
    IGUAL(NoCartao(), L"3;2;");
    CONFERE(g_island.now && !g_island.now->cards[0]->entry && g_island.now->cards[0]->app.empty());
    CONFERE(g_island.now && NoteName(*g_island.now->cards[0]) == Tr(L"Notificação", L"Notification"));
    IGUAL((int)ambiente::C().pedidosAcesso, 1);
    CONFERE(ambiente::C().dispensados.empty());
}

CASO(notas_releitura_so_com_a_janela_a_vista) {
    ComNotas n;
    int antes = ambiente::C().leiturasAvisos;
    ambiente::Esperar(1300);
    IGUAL((int)ambiente::C().leiturasAvisos, antes);  // nada acorda sozinho
    ToastWindow(n.janela, true);
    Aguardar(3000, [antes] { return ambiente::C().leiturasAvisos >= antes + 3; });  // já e a cada segundo
    CONFERE(ambiente::C().leiturasAvisos >= antes + 3);
    // Uma segunda, com a primeira na tela, só muda a altura da janela.
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().avisos.items.push_back(DoCorreio(7));
    }
    Aguardar(2000, [] { return NoCartao() == L"7;"; });
    IGUAL(NoCartao(), L"7;");
    ToastWindow(n.janela, false);
    ambiente::Esperar(100);
    antes = ambiente::C().leiturasAvisos;
    ambiente::Esperar(1500);
    IGUAL((int)ambiente::C().leiturasAvisos, antes);
    // Uma janela que some sem avisar (o processo caiu) também para a releitura.
    ToastWindow(n.janela, true);
    ShowWindow(n.janela, SW_HIDE);
    DestroyWindow(n.janela);
    ambiente::Esperar(1500);
    antes = ambiente::C().leiturasAvisos;
    ambiente::Esperar(1500);
    IGUAL((int)ambiente::C().leiturasAvisos, antes);
    n.janela = ambiente::JanelaDeExemplo(L"Aviso de mentira");
}

CASO(notas_dispensar_so_por_acao_da_pessoa) {
    ComNotas n;
    n.Chegar(DoCorreio(1));
    // O tempo acabar não dispensa nada.
    Aguardar(9000, [] { return I.view != IslandView::Event; });
    CONFERE(I.view != IslandView::Event && ambiente::C().dispensados.empty());
    n.Chegar(DoCorreio(2, L"Segunda"));
    n.Chegar(DoCorreio(3, L"Terceira"));
    IGUAL(NoCartao(), L"3;2;");
    IGUAL(I.regs.size(), (size_t)4);  // botão e linha, duas vezes
    Clicar(0);                         // o botão da primeira linha
    Aguardar(1000, [] { return !ambiente::C().dispensados.empty(); });
    CONFERE(ambiente::C().dispensados == std::vector<uint32_t>{3});  // só aquela
    IGUAL(NoCartao(), L"2;");
    IGUAL(Aberturas(L"abrir "), 0);
    // Dispensada na central do Windows: sai da ilha sem dispensar mais nada.
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().avisos.items.clear();
    }
    ToastWindow(n.janela, true);
    ambiente::Esperar(200);
    CONFERE(I.view != IslandView::Event);
    IGUAL(ambiente::C().dispensados.size(), (size_t)1);
}

CASO(notas_clique_abre_o_app) {
    ComNotas n;
    n.Chegar(DoCorreio(1));
    Clicar(1);  // o cartão, fora do botão
    Aguardar(1000, [] { return Aberturas(L"abrir exemplo:exemplo.correio") > 0; });
    IGUAL(Aberturas(L"abrir exemplo:exemplo.correio"), 1);
    CONFERE(I.view != IslandView::Event && ambiente::C().dispensados.empty());
    // Sem identidade, não há o que abrir: vai para a central de notificações.
    int teclas = falso::S().entradas;
    n.Chegar(Nota(2, L"", L"Sem identidade", L""));
    Clicar(1);
    CONFERE(falso::S().entradas > teclas);
    IGUAL(Aberturas(L"abrir "), 1);
}

CASO(notas_varias_seguidas_sem_perder_nenhuma) {
    ComNotas n;
    for (uint32_t i = 1; i <= 6; i++)
        n.Chegar(DoCorreio(i));
    IGUAL(NoCartao(), L"6;5;4;3;2;1;");
    IGUAL(I.regs.size(), (size_t)7);  // três linhas com botão, e o resto na central
    CONFERE(I.size.height <= kNoteTall);
    RECT r;
    Aguardar(1000, [] {
        RECT h;
        GetWindowRect(I.input, &h);
        return h.bottom - h.top == (int)(I.size.height * g_scale + .5f);
    });
    GetWindowRect(I.input, &r);
    IGUAL(r.bottom - r.top, (LONG)(I.size.height * g_scale + .5f));  // o mouse alcança o cartão inteiro
    CONFERE(ambiente::C().dispensados.empty());
    int teclas = falso::S().entradas;
    Clicar(6);
    CONFERE(falso::S().entradas > teclas);  // abre a central do Windows
    CONFERE(ambiente::C().dispensados.empty());
}

CASO(notas_tela_cheia_bloqueada_e_nao_perturbe) {
    ComNotas n;
    uint32_t id = 1;
    for (int modo = 0; modo < 4; modo++) {
        if (modo == 0)
            g_fullscreen = true;
        else if (modo == 1)
            SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0);
        else if (modo == 2)
            ambiente::C().avisos.quiet = true;
        else
            g_screenOff = true;
        NoticeVisibility();
        IslandUpdate(false);
        n.Chegar(DoCorreio(id++));
        CONFERE(I.view != IslandView::Event);
        g_fullscreen = g_screenOff = false;
        ambiente::C().avisos.quiet = false;
        SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_UNLOCK, 0);
        ambiente::Esperar(150);
        CONFERE(I.view != IslandView::Event);  // não volta depois
    }
    n.Chegar(DoCorreio(id));
    IGUAL(NoCartao(), std::to_wstring(id) + L";");
    // Um cartão à mostra sai quando a tela cheia começa ou a sessão bloqueia.
    SendMessageW(g_ctl, WM_WTSSESSION_CHANGE, WTS_SESSION_LOCK, 0);
    CONFERE(!g_island.Find(L"note") && I.view == IslandView::Hidden);
    CONFERE(ambiente::C().dispensados.empty());
}

CASO(notas_trocar_de_janela_nao_engole_nem_le) {
    ComNotas n;
    int antes = ambiente::C().leiturasAvisos;
    for (int i = 0; i < 5; i++)
        NoticeVisibility();  // o que cada troca de janela chama
    ambiente::Esperar(150);
    IGUAL((int)ambiente::C().leiturasAvisos, antes);
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().avisos.items.push_back(DoCorreio(1));
    }
    ToastWindow(n.janela, true);
    NoticeVisibility();  // a janela trocada antes de a leitura chegar
    ambiente::Esperar(150);
    IGUAL(NoCartao(), L"1;");
}

CASO(notas_repouso_nao_anuncia_o_que_ja_existe) {
    ComNotas n("on", {DoCorreio(1)});
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMSUSPEND, 0);
    {
        std::lock_guard l(ambiente::C().trava);
        ambiente::C().avisos.items.push_back(DoCorreio(2));
    }
    SendMessageW(g_ctl, WM_POWERBROADCAST, PBT_APMRESUMEAUTOMATIC, 0);
    ambiente::Esperar(150);
    n.Chegar(DoCorreio(3));  // logo ao acordar, ainda no silêncio
    CONFERE(I.view != IslandView::Event);
    g_notes.quietUntil = 0;
    ToastWindow(n.janela, true);
    ambiente::Esperar(150);
    CONFERE(I.view != IslandView::Event);
    n.Chegar(DoCorreio(4));
    IGUAL(NoCartao(), L"4;");
}

CASO(notas_conteudo_escondido) {
    falso::Definir("islandHideContent", "true");
    ComNotas n;
    n.Chegar(DoCorreio(1, L"Segredo", L"Texto que não pode aparecer"));
    IGUAL(NoCartao(), L"1;");
    CONFERE(g_island.now && NoteBare(*g_island.now->cards[0]));  // nem chega a ficar na memória
    NoteText w = NoteWords(*g_island.now->cards[0], 1);
    IGUAL(w.title, L"Correio de exemplo");
    IGUAL(w.text, Tr(L"Nova notificação", L"New notification"));
    n.Chegar(DoCorreio(2));
    IGUAL(I.regs.size(), (size_t)2);  // um app só: um cartão, com a conta
    // Ligar a opção apaga o conteúdo que estiver à mostra.
    falso::Definir("islandHideContent", "false");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    ambiente::Esperar(150);
    n.Chegar(DoCorreio(3));
    CONFERE(g_island.now && !NoteBare(*g_island.now->cards[0]));
    falso::Definir("islandHideContent", "true");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    CONFERE(!g_island.now || std::all_of(g_island.now->cards.begin(), g_island.now->cards.end(), [](auto& c) { return NoteBare(*c); }));
}

CASO(notas_opcao_desligada_para_de_vigiar) {
    ComNotas n;
    n.Chegar(DoCorreio(1));
    for (const char* opcao : {"off", "on"}) {
        falso::Definir("islandNotifications", opcao);
        SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
        ambiente::Esperar(150);
        IGUAL((int)ambiente::C().vigiaAvisos, strcmp(opcao, "on") ? 0 : 1);
        CONFERE(!g_island.Find(L"note"));
    }
    // Ao religar, o que já existe não é notícia; e desligar a ilha também para tudo.
    CONFERE(I.view != IslandView::Event);
    n.Chegar(DoCorreio(2));
    IGUAL(NoCartao(), L"2;");
    falso::Definir("island", "false");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    ambiente::Esperar(100);
    IGUAL((int)ambiente::C().vigiaAvisos, 0);
    int antes = ambiente::C().leiturasAvisos;
    ToastWindow(n.janela, true);
    ambiente::Esperar(150);
    IGUAL((int)ambiente::C().leiturasAvisos, antes);
}

CASO(notas_saida_do_mod_desfaz_tudo) {
    {
        ComNotas n;
        n.Chegar(DoCorreio(1));
    }
    IGUAL((int)ambiente::C().vigiaAvisos, 0);
    CONFERE(g_toasts.empty() && !g_island.Find(L"note") && g_notes.seen.empty());
}

CASO(notas_ganchos_de_verdade) {
    WatchToasts(true);
    CONFERE(g_toastHook && !g_toastMove);  // o de movimento, só com o aviso à vista
    HWND h = ambiente::JanelaDeExemplo(L"Outra janela");
    ToastEvent(nullptr, EVENT_OBJECT_UNCLOAKED, h, OBJID_WINDOW, CHILDID_SELF, 0, 0);
    CONFERE(g_toasts.empty() && !g_toastMove);  // não é a janela de aviso do Windows
    WatchToasts(false);
    CONFERE(!g_toastHook && !g_toastMove);
    DestroyWindow(h);
}

CASO(notas_sem_permissao_explica_uma_vez) {
    ambiente::C().avisos.access = NoteList::Denied;
    {
        ComNotas n;
        CONFERE(g_island.Find(L"denied") && I.view == IslandView::Event);
        IGUAL(I.regs.size(), (size_t)2);
        Clicar(0);  // Abrir Ajustes
        Aguardar(1000, [] { return Aberturas(L"abrir ms-settings:privacy-notifications") > 0; });
        IGUAL(Aberturas(L"abrir ms-settings:privacy-notifications"), 1);
        CONFERE(!g_island.Find(L"denied"));
        n.Chegar(DoCorreio(1));
        CONFERE(I.view != IslandView::Event);  // não insiste, e não mostra nada
    }
    {
        ComNotas n;  // outra partida: já explicou
        CONFERE(!g_island.Find(L"denied"));
        // A permissão chega depois: começa a funcionar, sem anunciar o que já havia.
        ambiente::C().avisos.access = NoteList::Allowed;
        n.Chegar(DoCorreio(2));
        CONFERE(I.view != IslandView::Event);
        n.Chegar(DoCorreio(3));
        IGUAL(NoCartao(), L"3;");
    }
}

CASO(notas_leitura_com_erro_nao_derruba) {
    ComNotas n;
    ambiente::C().avisos.access = NoteList::Failed;
    n.Chegar(DoCorreio(1));
    CONFERE(I.view != IslandView::Event && !g_island.Find(L"denied"));
    ambiente::C().avisos.access = NoteList::Allowed;
    n.Chegar(DoCorreio(2));
    IGUAL(NoCartao(), L"2;1;");
}

// O convite: só com alguém olhando, e uma única vez.
static void Convidar() {
    g_inviteFrom = 0;
    NoteInvite();
    ambiente::Esperar(100);
}

CASO(notas_convite_so_com_alguem_olhando) {
    ComNotas n("invite");
    Convidar();
    CONFERE(!g_island.Find(L"invite"));  // ninguém, ou Não Perturbe
    ambiente::C().presente = true;
    g_inviteFrom = GetTickCount64() + 10000;  // logo na partida, ainda não
    NoteInvite();
    g_fullscreen = true;
    Convidar();
    g_fullscreen = false;
    CONFERE(!g_island.Find(L"invite"));
    Convidar();
    CONFERE(g_island.Find(L"invite") && I.view == IslandView::Event);
    IGUAL(I.regs.size(), (size_t)2);
    CONFERE(I.size.height <= kNoteTall && I.size.height > 100);
    IGUAL((int)ambiente::C().leiturasAvisos, 0);  // nada é lido antes do sim
}

CASO(notas_convite_coberto_nao_se_perde_nem_repete) {
    ambiente::C().presente = true;
    ComNotas n("invite");
    Convidar();
    IslandVolume();  // o volume passa na frente
    InviteShown();
    CONFERE(g_island.Find(L"invite") && S.invite == INVITE_NONE);
    Aguardar(9000, [] { return S.invite == INVITE_SEEN; });  // voltou, ficou à vista
    IGUAL(S.invite, (int)INVITE_SEEN);
    FecharAviso();
    Convidar();
    CONFERE(!g_island.Find(L"invite"));
}

CASO(notas_convite_aceito_liga) {
    ambiente::C().presente = true;
    {
        ComNotas n("invite", {DoCorreio(1)});
        Convidar();
        Clicar(0);  // Ativar
        CONFERE(!g_island.Find(L"invite"));
        IGUAL(S.invite, (int)INVITE_YES);
        IGUAL((int)ambiente::C().vigiaAvisos, 1);
        CONFERE(I.view != IslandView::Event);
        n.Chegar(DoCorreio(2));
        Aguardar(3000, [] { return NoCartao() == L"2;"; });  // a leitura corre em outra thread
        IGUAL(NoCartao(), L"2;");
    }
    ComNotas n("invite");  // a resposta continua valendo
    IGUAL((int)ambiente::C().vigiaAvisos, 1);
    Convidar();
    CONFERE(!g_island.Find(L"invite"));
}

CASO(notas_convite_recusado_ou_ignorado_nao_volta) {
    ambiente::C().presente = true;
    for (bool recusa : {true, false}) {
        falso::Guardados().erase(L"noteInvite");
        {
            ComNotas n("invite");
            Convidar();
            if (recusa) {
                Clicar(1);  // Agora não
            } else {
                Aguardar(8000, [] { return S.invite == INVITE_SEEN; });  // ficou à vista, sem resposta
                FecharAviso();
            }
            CONFERE(!g_island.Find(L"invite"));
            IGUAL(S.invite, recusa ? (int)INVITE_NO : (int)INVITE_SEEN);
        }
        ComNotas n("invite");
        Convidar();
        CONFERE(!g_island.Find(L"invite"));
        IGUAL((int)ambiente::C().vigiaAvisos, 0);
    }
}

CASO(notas_a_opcao_manda_sobre_o_convite) {
    ambiente::C().presente = true;
    falso::Guardados()[L"noteInvite"] = std::to_wstring((int)INVITE_NO);
    {
        ComNotas n("on");  // recusou o convite, mas ligou nas opções
        IGUAL((int)ambiente::C().vigiaAvisos, 1);
    }
    falso::Guardados()[L"noteInvite"] = std::to_wstring((int)INVITE_YES);
    {
        ComNotas n("off");  // aceitou o convite, mas desligou nas opções
        IGUAL((int)ambiente::C().vigiaAvisos, 0);
        Convidar();
        CONFERE(!g_island.Find(L"invite"));
    }
    IGUAL(falso::Guardados()[L"noteInvite"], std::to_wstring((int)INVITE_YES));  // nada apaga a escolha
    // Um convite à mostra sai quando a pessoa decide pelas opções.
    falso::Guardados().erase(L"noteInvite");
    ComNotas n("invite");
    Convidar();
    CONFERE(g_island.Find(L"invite"));
    falso::Definir("islandNotifications", "off");
    SendMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    CONFERE(!g_island.Find(L"invite"));
    IGUAL(S.invite, (int)INVITE_NONE);
}

////////////////////////////////////////////////////////////////////////////////
// Ocultar o aviso do Windows: só com a ilha confirmando. A árvore do aviso é de mentira.

CASO(veu_resumo_dos_textos) {
    IGUAL(Veil::Hash(L""), (uint64_t)0);
    IGUAL(Veil::Hash(L" \r\n\t\x200F "), (uint64_t)0);
    CONFERE(Veil::Hash(L"Vamos almoçar?") == Veil::Hash(L"\x202BVamos\r\nalmoçar? "));
    CONFERE(Veil::Hash(L"Vamos almoçar?") != Veil::Hash(L"Vamos almoçar!"));
}

struct Peca {
    Veil::Role papel = Veil::Role::Other;
    std::wstring texto;
    std::vector<Peca> dentro;
};

static std::vector<uint64_t> LerPecas(const Peca& p, bool& acoes) {
    std::vector<uint64_t> textos;
    acoes = false;
    Veil::Read(&p, [](const Peca* n) { return Veil::Part{n->papel, n->texto}; },
               [](const Peca* n) {
                   std::vector<const Peca*> v;
                   for (auto& f : n->dentro)
                       v.push_back(&f);
                   return v;
               },
               textos, acoes);
    return textos;
}

CASO(veu_leitura_do_aviso) {
    using R = Veil::Role;
    const Peca titulo{R::Text, L"Ana Exemplo"}, corpo{R::Text, L"Texto inventado"};
    // Os botões de fechar e de opções têm só o desenho: não são ações.
    Peca aviso{R::Other, L"", {titulo, corpo, {R::Button, L"", {{R::Text, L"\uE711"}}}, {R::Collapsed, L"", {{R::Text, L"escondido"}, {R::Input}}}}};
    bool acoes;
    auto textos = LerPecas(aviso, acoes);
    CONFERE(!acoes);
    CONFERE((textos == std::vector<uint64_t>{Veil::Hash(L"Ana Exemplo"), Veil::Hash(L"Texto inventado")}));
    // Botão com nome, escrito dentro dele ou direto, e campos: nunca se esconde.
    for (Peca extra : {Peca{R::Button, L"", {{R::Other, L"", {{R::Text, L"Responder"}}}}}, Peca{R::Button, L"Adiar"}, Peca{R::Input}}) {
        Peca com = aviso;
        com.dentro.push_back(extra);
        textos = LerPecas(com, acoes);
        CONFERE(acoes);
        IGUAL(textos.size(), (size_t)2);  // o nome do botão não conta como texto do aviso
    }
    // Fundo demais, ou textos demais: na dúvida, não.
    Peca funda = titulo;
    for (int i = 0; i < 80; i++)
        funda = Peca{R::Other, L"", {funda}};
    LerPecas(funda, acoes);
    CONFERE(acoes);
    Peca larga;
    larga.dentro.assign(Veil::kMax + 1, titulo);
    LerPecas(larga, acoes);
    CONFERE(acoes);
}

CASO(veu_so_esconde_enquanto_confirmado) {
    Veil::Lease l;
    bool sim = false;
    int perguntas = 0;
    auto confirma = [&](const std::vector<uint64_t>&) { return perguntas++, sim; };
    const std::vector<uint64_t> a{1, 2}, b{3};
    IGUAL((int)l.Step({}, false, 0, confirma), (int)Veil::Lease::Keep);  // ainda vazio
    IGUAL((int)l.Step(a, false, 100, confirma), (int)Veil::Lease::Keep);
    sim = true;  // a ilha leu a central
    IGUAL((int)l.Step(a, false, 200, confirma), (int)Veil::Lease::Hide);
    int antes = perguntas;
    IGUAL((int)l.Step(a, false, 300, confirma), (int)Veil::Lease::Keep);
    IGUAL(perguntas, antes);  // renova de meio em meio segundo
    IGUAL((int)l.Step(a, false, 700, confirma), (int)Veil::Lease::Keep);
    IGUAL(perguntas, antes + 1);
    sim = false;  // a interface fechou, travou, ou a ilha tirou o aviso
    IGUAL((int)l.Step(a, false, 1200, confirma), (int)Veil::Lease::Show);
    CONFERE(!l.hidden);
    sim = true;
    IGUAL((int)l.Step(a, false, 1300, confirma), (int)Veil::Lease::Keep);  // não some de novo
    // Outro aviso na mesma caixa começa do zero.
    IGUAL((int)l.Step(b, false, 1400, confirma), (int)Veil::Lease::Hide);
    IGUAL((int)l.Step(a, false, 1500, confirma), (int)Veil::Lease::Show);  // o conteúdo mudou: aparece já
    IGUAL((int)l.Step(a, false, 1600, confirma), (int)Veil::Lease::Hide);
    // Um botão que só carregou depois devolve o aviso.
    IGUAL((int)l.Step(a, true, 1700, confirma), (int)Veil::Lease::Show);
    IGUAL((int)l.Step(a, false, 1800, confirma), (int)Veil::Lease::Keep);
    // Sem resposta por muito tempo, desiste.
    sim = false;
    for (ULONGLONG t = 2000; t <= 2000 + Veil::kTry + 200; t += 100)
        l.Step(b, false, t, confirma);
    antes = perguntas;
    sim = true;
    IGUAL((int)l.Step(b, false, 5000, confirma), (int)Veil::Lease::Keep);
    IGUAL(perguntas, antes);
}

static std::vector<uint64_t> Marcas(std::initializer_list<const wchar_t*> textos) {
    std::vector<uint64_t> v;
    for (auto t : textos)
        v.push_back(Veil::Hash(t));
    return v;
}

// A pergunta da DLL, pelo mesmo caminho: WM_COPYDATA até a janela de controle.
static bool Pergunta(std::initializer_list<const wchar_t*> textos) { return Veil::Confirm(Marcas(textos)); }

CASO(veu_interface_confirma_so_o_que_esta_a_vista) {
    CONFERE(!Pergunta({L"Ana Exemplo", L"Texto inventado"}));  // sem interface
    falso::Definir("islandHideWindowsToast", "true");
    ComNotas n;
    CONFERE(!Pergunta({L"Ana Exemplo", L"Texto inventado"}));  // nada na ilha
    n.Chegar(DoCorreio(1));
    // O aviso do Windows tem mais textos (o nome do app, a hora): basta ter os da notificação.
    CONFERE(Pergunta({L"Correio de exemplo", L"Ana Exemplo", L"Texto inventado"}));
    CONFERE(!Pergunta({L"Ana Exemplo"}));  // falta o corpo
    CONFERE(!Pergunta({L"Ana Exemplo", L"Outro texto"}));
    CONFERE(!Veil::Confirm({}));
    // Outra versão do mod na DLL: não.
    Veil::Ask a{Veil::kMagic, Veil::kProtocol, 2, 0, Veil::Build() + 1, {Veil::Hash(L"Ana Exemplo"), Veil::Hash(L"Texto inventado")}};
    ULONGLONG t = GetTickCount64();
    CONFERE(!VeilConfirm(a, t));
    a.build = Veil::Build();
    CONFERE(VeilConfirm(a, t));
    // Qualquer dúvida: não.
    for (bool* b : {&g_fullscreen, &g_locked, &g_screenOff, &g_noteQuiet}) {
        *b = true;
        CONFERE(!VeilConfirm(a, t));
        *b = false;
    }
    g_noteOk = false;
    CONFERE(!VeilConfirm(a, t));
    g_noteOk = true;
    ToggleControl(PAGE_MAIN, B_CONTROL);  // um painel por cima
    CONFERE(!VeilConfirm(a, t));
    CloseControl();
    ambiente::Esperar(100);
    g_island.Publish(Aviso(Notice::Alert, L"low", 3000), GetTickCount64());  // outro aviso tomou a frente
    IslandUpdate(true);
    CONFERE(!VeilConfirm(a, t));
    FecharAviso();
    ambiente::Esperar(100);
    // Leitura que falhou ou permissão tirada.
    ambiente::C().avisos.access = NoteList::Failed;
    ToastWindow(n.janela, true);
    ambiente::Esperar(150);
    CONFERE(!Pergunta({L"Ana Exemplo", L"Texto inventado"}));
}

CASO(veu_depois_do_clique_e_com_varias) {
    falso::Definir("islandHideWindowsToast", "true");
    ComNotas n;
    for (uint32_t i = 1; i <= 5; i++) {
        std::wstring titulo = L"Título " + std::to_wstring(i);
        n.Chegar(DoCorreio(i, titulo.c_str()));
    }
    CONFERE(Pergunta({L"Título 5", L"Texto inventado"}));
    CONFERE(Pergunta({L"Título 3", L"Texto inventado"}));
    CONFERE(!Pergunta({L"Título 1", L"Texto inventado"}));  // ficou no "Mais N": o do Windows aparece
    Clicar(1);                                              // abre o app pela primeira linha
    CONFERE(Pergunta({L"Título 5", L"Texto inventado"}));   // já visto: não volta
    FecharAviso();
    CONFERE(Pergunta({L"Título 5", L"Texto inventado"}));
    CONFERE(!Pergunta({L"Título 4", L"Texto inventado"}));  // o tempo acabou sem ação
}

CASO(veu_opcao_desligada_ou_conteudo_escondido) {
    {
        ComNotas n;
        n.Chegar(DoCorreio(1));
        CONFERE(!Pergunta({L"Ana Exemplo", L"Texto inventado"}));  // a opção é desligada por padrão
        CONFERE(g_island.now && g_island.now->cards[0]->marks.empty());
    }
    falso::Definir("islandHideWindowsToast", "true");
    falso::Definir("islandHideContent", "true");
    ComNotas n;
    n.Chegar(DoCorreio(2));
    CONFERE(g_island.now && NoteBare(*g_island.now->cards[0]));
    CONFERE(Pergunta({L"Ana Exemplo", L"Texto inventado"}));  // sem guardar o texto, dá para reconhecê-lo
}

CASO(veu_interface_travada_nao_prende_a_dll) {
    HANDLE pronta = CreateEventW(nullptr, TRUE, FALSE, nullptr), solta = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    std::thread travada([&] {
        WNDCLASSW c{};
        c.lpfnWndProc = DefWindowProcW;
        c.lpszClassName = L"MacUI.Control";
        c.hInstance = GetModuleHandleW(nullptr);
        bool minha = RegisterClassW(&c);
        HWND h = CreateWindowExW(0, L"MacUI.Control", L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, c.hInstance, nullptr);
        SetEvent(pronta);
        WaitForSingleObject(solta, 5000);  // sem atender mensagens
        DestroyWindow(h);
        if (minha)
            UnregisterClassW(L"MacUI.Control", c.hInstance);
    });
    WaitForSingleObject(pronta, 5000);
    ULONGLONG t = GetTickCount64();
    CONFERE(!Pergunta({L"Ana Exemplo"}));
    CONFERE(GetTickCount64() - t < 1000);
    SetEvent(solta);
    travada.join();
    CloseHandle(pronta);
    CloseHandle(solta);
}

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

////////////////////////////////////////////////////////////////////////////////
// Dock: arrastar, prévias, arquivos soltos e número de notificações

// Uma mensagem do mouse para o Dock, num ponto da tela.
static void NoDockMouse(UINT m, POINT tela, WPARAM w = 0) {
    falso::S().mouse = tela;
    POINT p = tela;
    ScreenToClient(D.hit, &p);
    SendMessageW(D.hit, m, w, MAKELPARAM(p.x, p.y));
}
static POINT SobreIcone(PCWSTR chave) {
    auto i = NoDock(chave);
    CONFERE(i != nullptr);
    float x = i ? i->x + i->w / 2 : 0;
    return {g_mon.left + (int)x, g_mon.bottom - (int)(DockMargin() + DockHeight() / 2)};
}
// Os itens antes do separador, com nomes curtos.
static std::wstring Ordem() {
    std::wstring s;
    for (auto& i : D.items) {
        if (i->kind == Kind::Sep)
            break;
        std::wstring k = i->kind == Kind::Start ? L"start" : i->key;
        if (k.starts_with(L"exemplo."))
            k = k.substr(8);
        else if (k == L"microsoft.windows.explorer")
            k = L"explorador";
        s += k.substr(0, k.find_first_of(L"_!")) + L" ";
    }
    return s;
}
static bool Comeca(const std::wstring& s, const std::wstring& inicio) { return s.starts_with(inicio); }

// Aperta em `de` e leva até `para`, sem soltar.
static void Puxar(POINT de, POINT para) {
    NoDockMouse(WM_MOUSEMOVE, de);
    NoDockMouse(WM_LBUTTONDOWN, de, MK_LBUTTON);
    NoDockMouse(WM_MOUSEMOVE, {(de.x + para.x) / 2, (de.y + para.y) / 2}, MK_LBUTTON);
    NoDockMouse(WM_MOUSEMOVE, para, MK_LBUTTON);
}
static void Arrastar(PCWSTR de, PCWSTR para) {
    POINT a = SobreIcone(de), b = SobreIcone(para);
    Puxar(a, b);
    NoDockMouse(WM_LBUTTONUP, b);
}
static void Reiniciar() {  // como o MacUI fechado e aberto de novo: só fica o que foi guardado
    DestroyDock();
    g_lists.clear();
    CreateDock();
}
static bool Aberto(PCWSTR o) {
    return std::find(falso::S().efeitos.begin(), falso::S().efeitos.end(), o) != falso::S().efeitos.end();
}

struct ComDock {
    ComDock() {
        CreateUi();
        ambiente::Esperar(30);
    }
    ~ComDock() {
        ClosePopup();
        DestroyUi();
    }
};

const std::wstring kOrdem = L"start explorador navegador correio musica notas ";

CASO(dock_clique_continua_abrindo) {
    ComDock ui;
    CONFERE(Comeca(Ordem(), kOrdem));
    POINT p = SobreIcone(L"exemplo.navegador");
    const int folga = (int)(4 * g_scale);
    NoDockMouse(WM_MOUSEMOVE, p);
    NoDockMouse(WM_LBUTTONDOWN, p, MK_LBUTTON);
    NoDockMouse(WM_MOUSEMOVE, {p.x + folga, p.y}, MK_LBUTTON);  // dentro da folga do Windows
    CONFERE(!g_drag.on);
    NoDockMouse(WM_LBUTTONUP, {p.x + folga, p.y});
    CONFERE(Aguardar(3000, [] { return Aberto(L"abrir exemplo:exemplo.navegador"); }) < 3000);
    CONFERE(Comeca(Ordem(), kOrdem) && StoredList(L"dockOrder").empty());
    // Um pouco além da folga já é arraste, e não abre nada.
    falso::S().efeitos.clear();
    p = SobreIcone(L"exemplo.navegador");
    Puxar(p, {p.x + folga + 1, p.y});
    CONFERE(g_drag.on);
    NoDockMouse(WM_LBUTTONUP, {p.x + folga + 1, p.y});
    ambiente::Esperar(100);
    CONFERE(!g_drag.on && falso::S().efeitos.empty() && Comeca(Ordem(), kOrdem));
}

CASO(dock_arrastar_reordena_e_guarda) {
    ComDock ui;
    const std::wstring antes = Ordem();
    Arrastar(L"exemplo.navegador", L"exemplo.musica");
    const std::wstring depois = Ordem();
    CONFERE(Comeca(depois, L"start explorador correio musica navegador notas "));
    IGUAL(depois.size(), antes.size());
    CONFERE(!g_drag.on && !g_drag.item && !g_drag.ghost.hwnd);
    CONFERE(falso::S().efeitos.empty());  // arrastar não abre
    Reiniciar();
    IGUAL(Ordem(), depois);
    // De volta para o começo, e o Iniciar também muda de lugar.
    Arrastar(L"exemplo.navegador", L"microsoft.windows.explorer");
    CONFERE(Comeca(Ordem(), L"start navegador explorador "));
    Arrastar(L":start", L"microsoft.windows.explorer");
    CONFERE(Comeca(Ordem(), L"navegador explorador start "));
    Reiniciar();
    CONFERE(Comeca(Ordem(), L"navegador explorador start "));
    // O que for fixado depois entra no fim, venha de onde vier.
    PinToDock(L"exemplo.agenda", true);
    CONFERE(Ordem().ends_with(L" agenda "));
    falso::Definir("dockExtraApps", "[Exemplo.Calculadora, start, explorer, Exemplo.Navegador]");
    LoadSettings();
    RefreshDock();
    CONFERE(Comeca(Ordem(), L"navegador explorador start "));
    CONFERE(Ordem().ends_with(L" agenda calculadora ") || Ordem().ends_with(L" calculadora agenda "));
}

// Os apps fixados na barra de tarefas, como o Windows os guarda.
static void Barra(const std::vector<std::wstring>& atalhos) {
    std::vector<BYTE> v;
    for (auto& a : atalhos) {
        PIDLIST_ABSOLUTE id = nullptr;
        CONFERE(SUCCEEDED(SHParseDisplayName(a.c_str(), nullptr, &id, 0, nullptr)));
        if (!id)
            continue;
        const DWORD n = ILGetSize(id);
        v.push_back(0);
        v.insert(v.end(), (const BYTE*)&n, (const BYTE*)&n + 4);
        v.insert(v.end(), (const BYTE*)id, (const BYTE*)id + n);
        CoTaskMemFree(id);
    }
    v.push_back(0xFF);
    falso::Registro()[falso::ChaveReg(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband", L"Favorites")] = v;
}

// Arquivos do próprio teste, numa pasta temporária que some no fim.
struct Pasta {
    std::wstring raiz;
    std::vector<std::wstring> feitos;
    Pasta() {
        WCHAR t[MAX_PATH], longa[MAX_PATH];
        GetTempPathW(MAX_PATH, t);
        // No GitHub a pasta temporária vem no formato curto (RUNNER~1), e o Windows devolve
        // os atalhos no formato longo: os caminhos precisam ser escritos do mesmo jeito.
        const DWORD n = GetLongPathNameW(t, longa, MAX_PATH);
        raiz = std::wstring(n && n < MAX_PATH ? longa : t) + L"macui-teste-dock-" + std::to_wstring(GetCurrentProcessId());
        CreateDirectoryW(raiz.c_str(), nullptr);
    }
    std::wstring Arquivo(const std::wstring& nome, size_t bytes = 3) {
        std::wstring p = raiz + L"\\" + nome;
        HANDLE f = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
        CONFERE(f != INVALID_HANDLE_VALUE);
        std::vector<char> b(bytes, 'x');
        DWORD n;
        WriteFile(f, b.data(), (DWORD)b.size(), &n, nullptr);
        CloseHandle(f);
        feitos.push_back(p);
        return p;
    }
    std::wstring Dentro(const std::wstring& nome) {
        std::wstring p = raiz + L"\\" + nome;
        CreateDirectoryW(p.c_str(), nullptr);
        feitos.push_back(p);
        return p;
    }
    ~Pasta() {
        for (auto i = feitos.rbegin(); i != feitos.rend(); ++i)
            DeleteFileW(i->c_str()) || RemoveDirectoryW(i->c_str());
        RemoveDirectoryW(raiz.c_str());
    }
};

// Um atalho, como os que a barra de tarefas guarda.
static std::wstring Atalho(Pasta& p, const std::wstring& nome, const std::wstring& alvo) {
    const std::wstring caminho = p.raiz + L"\\" + nome;
    com_ptr<IShellLinkW> l;
    CONFERE(SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(l.put()))));
    l->SetPath(alvo.c_str());
    CONFERE(SUCCEEDED(l.as<IPersistFile>()->Save(caminho.c_str(), TRUE)));
    p.feitos.push_back(caminho);
    return caminho;
}

CASO(dock_ordem_sobrevive_a_barra_de_tarefas) {
    Pasta p;
    const std::wstring um = p.Arquivo(L"um.exe"), dois = p.Arquivo(L"dois.exe");
    const std::wstring a = Atalho(p, L"um.lnk", um), b = Atalho(p, L"dois.lnk", dois);
    falso::Definir("dockTaskbarPins", "true");
    LoadSettings();
    Barra({a});
    ComDock ui;
    const std::wstring ku = Lower(um), kd = Lower(dois);
    auto posicao = [](const std::wstring& k) {
        for (size_t i = 0; i < D.items.size(); i++)
            if (D.items[i]->key == k)
                return (int)i;
        return -1;
    };
    const int fim = posicao(L":sep") - 1;
    CONFERE(posicao(ku) >= 0 && posicao(kd) < 0);
    // Um arraste qualquer passa a ordem para o MacUI, com o app da barra no meio.
    POINT de = SobreIcone(ku.c_str()), para = SobreIcone(L"exemplo.navegador");
    Puxar(de, para);
    NoDockMouse(WM_LBUTTONUP, para);
    const int onde = posicao(ku);
    CONFERE(onde >= 0 && onde < fim);
    Barra({b, a});  // fixado na barra depois, e antes do outro lá
    RefreshDock();
    IGUAL(posicao(ku), onde);
    IGUAL(posicao(kd), posicao(L":sep") - 1);
    Barra({});  // tirado da barra, some; fixado de novo, volta ao mesmo lugar
    RefreshDock();
    CONFERE(posicao(ku) < 0 && posicao(kd) < 0);
    Arrastar(L"exemplo.correio", L"exemplo.navegador");  // arrastar sem ele não o esquece
    Barra({a});
    Reiniciar();
    CONFERE(posicao(ku) >= 0 && posicao(ku) <= onde + 1);
}

CASO(dock_arrastar_para_fora_remove) {
    ComDock ui;
    const size_t itens = D.items.size();
    POINT de = SobreIcone(L"exemplo.navegador"), fora{de.x, g_mon.bottom - (int)(350 * g_scale)};
    Puxar(de, fora);
    CONFERE(g_drag.on && g_drag.out && g_drag.removable && IsWindowVisible(g_drag.ghost.hwnd));
    NoDockMouse(WM_LBUTTONUP, fora);
    CONFERE(!NoDock(L"exemplo.navegador"));
    IGUAL(D.items.size(), itens - 1);
    CONFERE(Contains(StoredList(L"dockRemoved"), L"exemplo.navegador"));
    CONFERE(!g_drag.ghost.hwnd);
    Reiniciar();
    CONFERE(!NoDock(L"exemplo.navegador"));
    PinToDock(L"exemplo.navegador", true);  // "Manter no Dock" o devolve
    // Sem arraste de ordem, ela ainda é a da barra de tarefas e das opções: volta ao lugar.
    CONFERE(Comeca(Ordem(), kOrdem));
    // Com a ordem já do MacUI, quem volta entra no fim.
    Arrastar(L"exemplo.musica", L"exemplo.navegador");
    PinToDock(L"exemplo.navegador", false);
    PinToDock(L"exemplo.navegador", true);
    CONFERE(Ordem().ends_with(L" navegador "));
    // O Iniciar volta ao lugar; o separador e a Lixeira nem saem do deles.
    const std::wstring antes = Ordem();
    de = SobreIcone(L":start");
    Puxar(de, {de.x, fora.y});
    CONFERE(g_drag.on && !g_drag.removable);
    NoDockMouse(WM_LBUTTONUP, {de.x, fora.y});
    IGUAL(Ordem(), antes);
    de = SobreIcone(L":trash");
    Puxar(de, {de.x - 200, de.y});
    CONFERE(!g_drag.on);
    NoDockMouse(WM_LBUTTONUP, {de.x - 200, de.y});
    IGUAL(Ordem(), antes);
}

CASO(dock_esc_cancela_o_arraste) {
    ComDock ui;
    const std::wstring antes = Ordem();
    auto esc = [] {
        KBDLLHOOKSTRUCT k{};
        k.vkCode = VK_ESCAPE;
        IGUAL((int)DragKeyHook(HC_ACTION, WM_KEYDOWN, (LPARAM)&k), 1);  // o Esc não vai para o app
        ambiente::Esperar(40);
    };
    POINT de = SobreIcone(L"exemplo.navegador"), para = SobreIcone(L"exemplo.musica");
    Puxar(de, para);
    CONFERE(g_drag.on && Ordem() != antes);
    PinToDock(L"exemplo.agenda", true);  // o Dock só é relido depois do arraste
    CONFERE(!NoDock(L"exemplo.agenda") && g_drag.stale);
    esc();
    CONFERE(!g_drag.on && !g_drag.item && !g_drag.ghost.hwnd);
    CONFERE(Comeca(Ordem(), antes.substr(0, 30)) && NoDock(L"exemplo.agenda"));
    CONFERE(StoredList(L"dockOrder").empty());
    NoDockMouse(WM_LBUTTONUP, para);  // o botão solto depois não abre nada
    ambiente::Esperar(100);
    CONFERE(falso::S().efeitos.empty());
    // Arrastando para fora, o Esc também desfaz; perder o mouse, idem.
    de = SobreIcone(L"exemplo.navegador");
    Puxar(de, {de.x, g_mon.bottom - (int)(350 * g_scale)});
    esc();
    CONFERE(NoDock(L"exemplo.navegador") && StoredList(L"dockRemoved").empty());
    Puxar(SobreIcone(L"exemplo.navegador"), SobreIcone(L"exemplo.musica"));
    SendMessageW(D.hit, WM_CAPTURECHANGED, 0, 0);
    CONFERE(!g_drag.on && StoredList(L"dockOrder").empty());
    CONFERE(Comeca(Ordem(), antes.substr(0, 30)));
}

// Janelas de mentira de um app do Dock, como se fossem de outro processo.
struct Janelas {
    std::vector<HWND> v;
    HWND Nova(PCWSTR app, const std::wstring& titulo) {
        HWND h = ambiente::JanelaDeExemplo(titulo.c_str());
        falso::S().deOutros.insert(h);
        g_resolved[h] = {4, ficticio::App_(app), GetTickCount64(), true};
        v.push_back(h);
        return h;
    }
    ~Janelas() {
        for (HWND h : v)
            if (IsWindow(h))
                DestroyWindow(h);
        g_resolved.clear();
    }
};

// Deixa o mouse parado no ícone até a prévia aparecer.
static bool PararSobre(PCWSTR chave) {
    NoDockMouse(WM_MOUSEMOVE, SobreIcone(chave));
    return Aguardar(3000, [] { return PeekShowing(); }) < 3000;
}
static void NaPrevia(UINT m, const Rect& r) {
    const int x = (int)((r.left + r.right) / 2 * g_scale), y = (int)((r.top + r.bottom) / 2 * g_scale);
    falso::S().mouse = {g_peek.rc.left + x, g_peek.rc.top + y};
    SendMessageW(g_peek.win.hwnd, m, 0, MAKELPARAM(x, y));
}
static PeekCard* Cartao(HWND h) {
    for (auto& c : g_peek.cards)
        if (c.window == h)
            return &c;
    return nullptr;
}
// A prévia cabe na tela, entre a barra de menus e o ícone ampliado.
static void ConfereLugar() {
    CONFERE(g_peek.rc.left >= g_mon.left && g_peek.rc.right <= g_mon.right);
    CONFERE(g_peek.rc.top >= g_mon.top + (int)(S.barHeight * g_scale));
    CONFERE(g_peek.rc.bottom <= g_mon.bottom - (int)(DockMargin() + DockPadY() + IconPx() * S.magnification / 100));
}

CASO(dock_previas_das_janelas) {
    ComDock ui;
    Janelas j;
    HWND a = j.Nova(L"Exemplo.Navegador", L"Primeira página de exemplo");
    HWND b = j.Nova(L"Exemplo.Navegador", L"Segunda página, com um título comprido demais para o cartão");
    HWND c = j.Nova(L"Exemplo.Navegador", L"Terceira");
    ShowWindow(c, SW_SHOWMINNOACTIVE);
    RefreshDock();
    IGUAL(NoDock(L"exemplo.navegador")->windows.size(), (size_t)3);
    CONFERE(PararSobre(L"exemplo.navegador"));
    IGUAL(g_peek.cards.size(), (size_t)3);
    IGUAL(falso::Miniaturas().size(), (size_t)3);
    ConfereLugar();
    CONFERE(!D.tip.IsVisible());  // o nome do ícone não fica sob a prévia
    for (HWND h : {a, b, c}) {
        PeekCard* k = Cartao(h);
        CONFERE(k && k->live);
        if (!k || !k->live)
            continue;
        auto& m = falso::Miniaturas()[k->thumb];
        CONFERE(m.destino == g_peek.win.hwnd && m.origem == h && m.visivel);
        CONFERE(fabsf(m.onde.left - k->picture.left * g_scale) <= 1 && fabsf(m.onde.bottom - k->picture.bottom * g_scale) <= 1);
        CONFERE(k->picture.top >= k->card.top + kPeekHead - 1 && k->picture.bottom <= k->card.bottom);  // sem cobrir o título
        const float proporcao = (float)(m.onde.right - m.onde.left) / std::max(1l, m.onde.bottom - m.onde.top);
        CONFERE(fabsf(proporcao - 500.f / 350) < .05f);
        CONFERE(k->close.right < k->card.right && k->close.bottom < k->picture.top);
    }
    CONFERE(Cartao(c) && Cartao(c)->minimized);
    // Clicar traz para a frente, também a minimizada.
    NaPrevia(WM_LBUTTONUP, Cartao(c)->picture);
    CONFERE(Aguardar(2000, [] { return !PeekShowing(); }) < 2000);
    CONFERE(falso::S().emFoco == c && !IsIconic(c));
    IGUAL(falso::Miniaturas().size(), (size_t)0);
}

CASO(dock_previas_sem_miniatura) {
    ComDock ui;
    Janelas j;
    HWND a = j.Nova(L"Exemplo.Correio", L"Mensagem"), b = j.Nova(L"Exemplo.Correio", L"Rascunho");
    falso::S().semMiniatura.insert(a);
    ShowWindow(b, SW_SHOWMINNOACTIVE);
    falso::S().tamanhoFonte[b] = {160, 28};  // o Windows não guardou o conteúdo dela
    RefreshDock();
    CONFERE(PararSobre(L"exemplo.correio"));
    CONFERE(Cartao(a) && !Cartao(a)->live && Cartao(b) && !Cartao(b)->live);
    IGUAL(falso::Miniaturas().size(), (size_t)0);
    // Restaurada, a miniatura volta.
    falso::S().tamanhoFonte.clear();
    ShowWindow(b, SW_SHOWNOACTIVATE);
    RefreshDock();
    CONFERE(Cartao(b) && Cartao(b)->live && !Cartao(b)->minimized);
}

static LRESULT CALLBACK Teimosa(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_CLOSE) {  // "Deseja salvar?": não fecha sem a resposta
        SetPropW(h, L"pediram", (HANDLE)((INT_PTR)GetPropW(h, L"pediram") + 1));
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

CASO(dock_previas_fechar_e_pedir) {
    ComDock ui;
    Janelas j;
    HWND a = j.Nova(L"Exemplo.Notas", L"Sem alterações"), b = j.Nova(L"Exemplo.Notas", L"Com alterações");
    SetWindowLongPtrW(b, GWLP_WNDPROC, (LONG_PTR)Teimosa);
    RefreshDock();
    CONFERE(PararSobre(L"exemplo.notas"));
    NaPrevia(WM_LBUTTONUP, Cartao(a)->close);
    CONFERE(Aguardar(2000, [a] { return !IsWindow(a); }) < 2000);
    RefreshDock();  // o aviso do Windows de que a janela sumiu
    CONFERE(PeekShowing());
    IGUAL(g_peek.cards.size(), (size_t)1);
    ambiente::Esperar(kPeekAsk + 200);
    CONFERE(PeekShowing());  // fechou sem perguntar: nada muda
    NaPrevia(WM_MBUTTONUP, Cartao(b)->picture);
    CONFERE(Aguardar(3000, [b] { return falso::S().emFoco == b; }) < 3000);
    CONFERE(IsWindow(b) && GetPropW(b, L"pediram") == (HANDLE)1);  // só o pedido normal, uma vez
    CONFERE(!PeekShowing());  // a pergunta do app fica à vista
    RemovePropW(b, L"pediram");
}

CASO(dock_previas_somem_quando_devem) {
    ComDock ui;
    Janelas j;
    j.Nova(L"Exemplo.Notas", L"Uma");
    j.Nova(L"Exemplo.Musica", L"Outra");
    RefreshDock();
    // Passando depressa, nada aparece.
    NoDockMouse(WM_MOUSEMOVE, SobreIcone(L"exemplo.notas"));
    ambiente::Esperar(100);
    CONFERE(!PeekShowing());
    SendMessageW(D.hit, WM_MOUSELEAVE, 0, 0);
    falso::S().mouse = {10, 10};
    SendMessageW(D.hit, WM_MOUSELEAVE, 0, 0);
    ambiente::Esperar(kPeekWait + 150);
    CONFERE(!PeekShowing());
    // Esc.
    CONFERE(PararSobre(L"exemplo.notas"));
    KBDLLHOOKSTRUCT k{};
    k.vkCode = VK_ESCAPE;
    IGUAL((int)PeekKeyHook(HC_ACTION, WM_KEYDOWN, (LPARAM)&k), 1);
    CONFERE(Aguardar(2000, [] { return !PeekShowing(); }) < 2000);
    // De um app para outro, e para um ícone sem janelas.
    CONFERE(PararSobre(L"exemplo.notas"));
    NoDockMouse(WM_MOUSEMOVE, SobreIcone(L"exemplo.musica"));
    CONFERE(Aguardar(2000, [] { return g_peek.key == L"exemplo.musica"; }) < 2000);
    NoDockMouse(WM_MOUSEMOVE, SobreIcone(L"exemplo.correio"));
    CONFERE(!PeekShowing());
    // O menu do ícone toma o lugar dela.
    CONFERE(PararSobre(L"exemplo.notas"));
    NoDockMouse(WM_RBUTTONUP, SobreIcone(L"exemplo.notas"));
    CONFERE(!PeekShowing() && P.win.hwnd);
    ClosePopup();
    // O mouse foi embora; se ele chega à prévia, ela fica.
    CONFERE(PararSobre(L"exemplo.notas"));
    falso::S().mouse = {10, 10};
    SendMessageW(D.hit, WM_MOUSELEAVE, 0, 0);
    // Sem esperar no meio: numa máquina ocupada, a espera passava da tolerância.
    NaPrevia(WM_MOUSEMOVE, g_peek.cards[0].picture);
    ambiente::Esperar(kPeekGrace + 150);
    CONFERE(PeekShowing());
    falso::S().mouse = {10, 10};
    SendMessageW(g_peek.win.hwnd, WM_MOUSELEAVE, 0, 0);
    CONFERE(Aguardar(2000, [] { return !PeekShowing(); }) < 2000);
    // Tema novo.
    CONFERE(PararSobre(L"exemplo.notas"));
    falso::DefinirModoEscuro(!T.dark);
    ApplyTheme();
    CONFERE(!PeekShowing());
    IGUAL(falso::Miniaturas().size(), (size_t)0);
    // Desligada nas opções.
    falso::Definir("dockPreviews", "false");
    LoadSettings();
    NoDockMouse(WM_MOUSEMOVE, SobreIcone(L"exemplo.notas"));
    ambiente::Esperar(kPeekWait + 250);
    CONFERE(!PeekShowing());
}

CASO(dock_previas_muitas_janelas) {
    for (RECT tela : {RECT{0, 0, 1366, 768}, RECT{0, 0, 800, 480}}) {
        falso::S().tela = tela;
        ComDock ui;
        Janelas j;
        for (int i = 0; i < 14; i++)
            j.Nova(L"Exemplo.Notas", L"Nota " + std::to_wstring(i + 1));
        RefreshDock();
        CONFERE(PararSobre(L"exemplo.notas"));
        ConfereLugar();
        IGUAL((int)g_peek.cards.size() + g_peek.more, 14);
        for (auto& c : g_peek.cards)
            CONFERE(c.card.left >= 0 && c.card.right <= g_peek.w && c.card.bottom <= g_peek.h);
        if (tela.right == 800)
            CONFERE(g_peek.more > 0);
    }
}

// O que o programa de origem entrega ao arrastar arquivos.
static com_ptr<IDataObject> Arrastados(const std::vector<std::wstring>& arquivos) {
    com_ptr<IDataObject> d;
    CONFERE(SUCCEEDED(SHCreateDataObject(nullptr, 0, nullptr, nullptr, IID_PPV_ARGS(d.put()))));
    std::wstring todos;
    for (auto& a : arquivos)
        todos += a + L'\0';
    todos += L'\0';
    HGLOBAL g = GlobalAlloc(GHND, sizeof(DROPFILES) + todos.size() * sizeof(wchar_t));
    auto* df = (DROPFILES*)GlobalLock(g);
    df->pFiles = sizeof(DROPFILES);
    df->fWide = TRUE;
    memcpy(df + 1, todos.data(), todos.size() * sizeof(wchar_t));
    GlobalUnlock(g);
    FORMATETC f{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM s{};
    s.tymed = TYMED_HGLOBAL;
    s.hGlobal = g;
    CONFERE(SUCCEEDED(d->SetData(&f, &s, TRUE)));
    return d;
}

constexpr DWORD kTudo = DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK;

// Passa os arquivos por cima de um ícone e devolve o efeito mostrado; `soltar` solta.
static DWORD Arquivos(const std::vector<std::wstring>& v, PCWSTR icone, bool soltar = false, DWORD permitido = kTudo) {
    auto alvo = winrt::make<DockDropTarget>();
    auto d = Arrastados(v);
    D.inside = false;
    DockLayout();
    POINT p = SobreIcone(icone);
    DWORD efeito = permitido;
    alvo->DragEnter(d.get(), MK_LBUTTON, {p.x, p.y}, &efeito);
    p = SobreIcone(icone);  // o ícone pode ter andado com a ampliação
    efeito = permitido;
    alvo->DragOver(MK_LBUTTON, {p.x, p.y}, &efeito);
    static std::wstring ultimo;
    if (soltar) {
        DWORD e = permitido;
        alvo->Drop(d.get(), 0, {p.x, p.y}, &e);
        return e;
    }
    ultimo = g_drop.hint;
    alvo->DragLeave();
    g_drop.hint = ultimo;  // para o teste conferir o que a pessoa leu
    return efeito;
}

CASO(dock_soltar_arquivo_em_um_app) {
    Pasta p;
    const std::wstring a = p.Arquivo(L"a.txt"), b = p.Arquivo(L"nota dois.txt"), exe = p.Arquivo(L"editor.exe"), dir = p.Dentro(L"pasta");
    ComDock ui;
    CONFERE(GetPropW(D.hit, L"OleDropTargetInterface") != nullptr);  // o Dock aceita arquivos
    ficticio::App_(L"Exemplo.Navegador")->target = exe;
    IGUAL(Arquivos({a, b}, L"exemplo.navegador"), (DWORD)DROPEFFECT_LINK);  // nunca mover para um app
    CONFERE(Comeca(g_drop.hint, Tr(L"Abrir com ", L"Open with ")));
    IGUAL(Arquivos({a}, L"exemplo.navegador", false, DROPEFFECT_COPY), (DWORD)DROPEFFECT_COPY);
    IGUAL(Arquivos({a}, L"exemplo.navegador", false, DROPEFFECT_MOVE), (DWORD)DROPEFFECT_NONE);
    CONFERE(falso::S().efeitos.empty());  // só passar por cima não faz nada
    Arquivos({a, b}, L"exemplo.navegador", true);
    CONFERE(Aguardar(3000, [&] { return Aberto((L"abrir " + exe).c_str()); }) < 3000);
    IGUAL(falso::S().parametros, L"\"" + a + L"\" \"" + b + L"\"");
    CONFERE(g_drop.files.empty());
    // Um app sem programa conhecido, o Iniciar e um interpretador não recebem.
    falso::S().efeitos.clear();
    IGUAL(Arquivos({a}, L"exemplo.correio", true), (DWORD)DROPEFFECT_NONE);
    IGUAL(Arquivos({a}, L":start", true), (DWORD)DROPEFFECT_NONE);
    WCHAR sys[MAX_PATH];
    GetSystemDirectoryW(sys, MAX_PATH);
    ficticio::App_(L"Exemplo.Correio")->target = std::wstring(sys) + L"\\cmd.exe";
    IGUAL(Arquivos({a}, L"exemplo.correio", true), (DWORD)DROPEFFECT_NONE);
    ambiente::Esperar(100);
    CONFERE(falso::S().efeitos.empty() && ambiente::C().reciclados.empty());
    // App da Loja: só os tipos que ele declarou, e nunca uma pasta.
    auto terminal = ficticio::App_(L"Microsoft.WindowsTerminal_8wekyb3d8bbwe!App");
    ambiente::C().tipos[terminal->aumid] = {L".txt"};
    PCWSTR t = terminal->key.c_str();
    IGUAL(Arquivos({a, exe}, t), (DWORD)DROPEFFECT_NONE);
    IGUAL(Arquivos({dir}, t), (DWORD)DROPEFFECT_NONE);
    Arquivos({a, b}, t, true);
    IGUAL(ambiente::C().abertos.size(), (size_t)1);
    CONFERE(ambiente::C().abertos.size() == 1 && ambiente::C().abertos[0].first == terminal->aumid &&
            ambiente::C().abertos[0].second == std::vector<std::wstring>({a, b}));
    // Explorador: a pasta abre; o arquivo é mostrado onde está.
    Arquivos({dir}, L"microsoft.windows.explorer", true);
    CONFERE(Aguardar(3000, [&] { return Aberto((L"abrir " + dir).c_str()); }) < 3000);
    Arquivos({a}, L"microsoft.windows.explorer", true);
    CONFERE(Aguardar(3000, [] { return Aberto(L"abrir explorer.exe"); }) < 3000);
    IGUAL(falso::S().parametros, L"/select,\"" + a + L"\"");
    // Texto arrastado de um programa não é conosco.
    auto alvo = winrt::make<DockDropTarget>();
    com_ptr<IDataObject> texto;
    SHCreateDataObject(nullptr, 0, nullptr, nullptr, IID_PPV_ARGS(texto.put()));
    DWORD efeito = kTudo;
    alvo->DragEnter(texto.get(), MK_LBUTTON, {100, 100}, &efeito);
    IGUAL(efeito, (DWORD)DROPEFFECT_NONE);
    alvo->DragLeave();
}

CASO(dock_soltar_na_lixeira) {
    Pasta p;
    const std::wstring a = p.Arquivo(L"a.txt"), b = p.Arquivo(L"b.txt");
    ComDock ui;
    IGUAL(Arquivos({a, b}, L":trash"), (DWORD)DROPEFFECT_MOVE);
    IGUAL(g_drop.hint, std::wstring(Tr(L"Mover para a Lixeira", L"Move to Recycle Bin")));
    CONFERE(ambiente::C().reciclados.empty());
    // A origem vê "nada feito": quem tira o arquivo é só a Lixeira.
    IGUAL(Arquivos({a, b}, L":trash", true), (DWORD)DROPEFFECT_NONE);
    CONFERE(ambiente::C().reciclados == std::vector<std::vector<std::wstring>>({{a, b}}));
    ambiente::C().reciclados.clear();
    // Recusados: sem permissão de mover, rede, raiz de disco e o que já está na Lixeira.
    IGUAL(Arquivos({a}, L":trash", true, DROPEFFECT_COPY | DROPEFFECT_LINK), (DWORD)DROPEFFECT_NONE);
    for (std::wstring ruim : {std::wstring(L"\\\\servidor.invalid\\pasta\\a.txt"), a.substr(0, 3), a.substr(0, 3) + L"$Recycle.Bin\\x\\a.txt"}) {
        IGUAL(Arquivos({a, ruim}, L":trash", true), (DWORD)DROPEFFECT_NONE);
        CONFERE(!CanRecycle(ruim));
    }
    CONFERE(ambiente::C().reciclados.empty());
    CONFERE(CanRecycle(a) && CanRecycle(p.raiz));
}

CASO(dock_lixeira_nunca_apaga_de_vez) {
    Pasta p;
    const std::wstring a = p.Arquivo(L"pequeno.bin", 100), dir = p.Dentro(L"pasta"), g = p.Arquivo(L"pasta\\grande.bin", 3 << 20);
    CONFERE(FitsInBin({a, g}));
    // Maior que a Lixeira do disco: o Windows apagaria de vez.
    const WCHAR raiz[] = {a[0], L':', L'\\', 0};
    WCHAR volume[64]{};
    CONFERE(GetVolumeNameForVolumeMountPointW(raiz, volume, 64));
    std::wstring guid = volume;
    guid = guid.substr(guid.find(L'{'), guid.find(L'}') - guid.find(L'{') + 1);
    const std::wstring chave = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\BitBucket\\Volume\\" + guid;
    falso::RegistrarDword(HKEY_CURRENT_USER, chave.c_str(), L"MaxCapacity", 1);  // 1 MB
    CONFERE(FitsInBin({a}));
    CONFERE(!FitsInBin({dir}));
    CONFERE(!FitsInBin({a, g}));
    // "Não mover arquivos para a Lixeira".
    falso::RegistrarDword(HKEY_CURRENT_USER, chave.c_str(), L"NukeOnDelete", 1);
    CONFERE(!FitsInBin({a}));
    {
        ComDock ui;
        IGUAL(Arquivos({a}, L":trash", true), (DWORD)DROPEFFECT_NONE);
        CONFERE(ambiente::C().reciclados.empty());
    }
    CONFERE(!Recycle({a}) && GetFileAttributesW(a.c_str()) != INVALID_FILE_ATTRIBUTES);
    // A última palavra é do Windows: sem Lixeira para aquele arquivo, a operação é recusada.
    auto s = winrt::make_self<OnlyRecycle>();
    IGUAL(s->PreDeleteItem(0, nullptr), E_ABORT);
    IGUAL(s->refused, 1);
    IGUAL(s->PreDeleteItem(TSF_DELETE_RECYCLE_IF_POSSIBLE, nullptr), S_OK);
    IGUAL(s->refused, 1);
}

static int Numero(PCWSTR chave) {
    auto i = NoDock(chave);
    return i ? i->badge : -1;
}
static bool Chega(PCWSTR chave, int n) {
    return Aguardar(3000, [=] { return Numero(chave) == n; }) < 3000;
}

CASO(dock_numero_de_notificacoes) {
    ComNotas n("on", {DoCorreio(1), DoCorreio(2), Nota(3, L"Música de exemplo", L"t", L"x", L"Exemplo.Musica")});
    CONFERE(Chega(L"exemplo.correio", 2));  // as que já estavam na central também contam
    IGUAL(Numero(L"exemplo.musica"), 1);
    IGUAL(Numero(L"exemplo.notas"), 0);
    CONFERE(I.view != IslandView::Event);
    n.Chegar(DoCorreio(4));
    CONFERE(Chega(L"exemplo.correio", 3));
    NoteDismiss(4);
    IGUAL(Numero(L"exemplo.correio"), 2);
    // A leitura só da contagem não lê o conteúdo nem anuncia nada.
    FecharAviso();
    ambiente::Esperar(100);
    {
        std::lock_guard l(ambiente::C().trava);
        std::erase_if(ambiente::C().avisos.items, [](const NoteItem& i) { return i.id == 1 || i.id == 3; });  // lidas no app
        ambiente::C().avisos.items.push_back(DoCorreio(5));
        ambiente::C().avisos.items.push_back(DoCorreio(6));
    }
    const int comConteudo = ambiente::C().comConteudo;
    BadgeRefresh();
    CONFERE(Chega(L"exemplo.correio", 3));
    CONFERE(Chega(L"exemplo.musica", 0));
    IGUAL(ambiente::C().comConteudo.load(), comConteudo);
    CONFERE(I.view != IslandView::Event);
    n.Chegar(DoCorreio(7));  // e o que ela contou continua sendo novidade para a ilha
    CONFERE(NoCartao().find(L"5;") != std::wstring::npos && NoCartao().find(L"7;") != std::wstring::npos);
    // Bloqueado, nada é lido.
    g_locked = true;
    const int leituras = ambiente::C().leiturasAvisos;
    BadgeRefresh();
    ambiente::Esperar(100);
    IGUAL(ambiente::C().leiturasAvisos.load(), leituras);
    g_locked = false;
    // O Dock recriado já nasce com o número.
    DestroyDock();
    CreateDock();
    IGUAL(Numero(L"exemplo.correio"), 4);
    // Opção desligada, ou notificações desligadas: o número some.
    S.badges = false;
    RefreshDock();
    IGUAL(Numero(L"exemplo.correio"), 0);
    S.badges = true;
    RefreshDock();
    IGUAL(Numero(L"exemplo.correio"), 4);
    S.notes = L"off";
    NotesApply();
    IGUAL(Numero(L"exemplo.correio"), 0);
    CONFERE(g_noteApps.empty());
}

CASO(dock_sem_numero_sem_aceitar) {
    for (const char* opcao : {"invite", "off"}) {
        ComNotas n(opcao, {DoCorreio(1)});
        for (int i = 0; i < 12; i++)
            Verificacao();
        BadgeRefresh();
        ambiente::Esperar(150);
        IGUAL((int)ambiente::C().leiturasAvisos, 0);
        IGUAL(Numero(L"exemplo.correio"), 0);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Vários monitores (falsos): o principal é o dos testes, o outro fica à direita

static void SegundaTela(float escala = 1.5f) {
    falso::S().outras = {{RECT{1366, 0, 3926, 1600}, escala, L"TELA2"}};
}

// Quantas janelas desta classe a interface tem abertas.
static BOOL CALLBACK ContarClasse(HWND h, LPARAM l) {
    auto* c = (std::pair<PCWSTR, int>*)l;
    c->second += ClassOf(h) == c->first;
    return TRUE;
}
static int Abertas(PCWSTR classe) {
    std::pair<PCWSTR, int> c{classe, 0};
    EnumThreadWindows(GetCurrentThreadId(), ContarClasse, (LPARAM)&c);
    return c.second;
}
static RECT Onde(HWND h) {
    RECT r{};
    GetWindowRect(h, &r);
    return r;
}
static std::wstring Texto(const RECT& r) {
    return std::to_wstring(r.left) + L" " + std::to_wstring(r.top) + L" " + std::to_wstring(r.right) + L" " + std::to_wstring(r.bottom);
}
// O espaço que a janela reservou na tela.
static std::wstring Reservado(HWND h) {
    auto i = falso::S().barras.find(h);
    return i == falso::S().barras.end() ? L"nenhum" : Texto(i->second);
}
static void MudouAsTelas() { SendMessageW(g_ctl, WM_DISPLAYCHANGE, 32, MAKELPARAM(1366, 768)); }
static bool Barras(size_t n) {
    Aguardar(3000, [n] { return Bars().size() == n; });
    return Bars().size() == n;
}
// Um clique no item `id` da barra de uma tela.
static void NaBarra(BarWin& b, int id, UINT m) {
    const int x = (int)((b.hit[id].left + b.hit[id].right) / 2 * b.at.scale), y = (int)(S.barHeight / 2 * b.at.scale);
    falso::S().mouse = {b.at.mon.left + x, b.at.mon.top + y};
    SendMessageW(b.win.hwnd, m, 0, MAKELPARAM(x, y));
}

CASO(telas_uma_barra_por_monitor) {
    SegundaTela();
    ComIlha ui;
    IGUAL(g_screens.size(), (size_t)2);
    CONFERE(Barras(2));
    IGUAL(Abertas(L"MacUI.Bar"), 2);
    BarWin& b = *g_otherBars[0];
    IGUAL(Texto(Onde(B.win.hwnd)), std::wstring(L"0 0 1366 34"));
    IGUAL(Texto(Onde(b.win.hwnd)), std::wstring(L"1366 0 3926 51"));
    IGUAL(Reservado(B.win.hwnd), std::wstring(L"0 0 1366 34"));
    IGUAL(Reservado(b.win.hwnd), std::wstring(L"1366 0 3926 51"));
    // Cada barra se arruma na largura e na escala dela; a ilha só abre espaço na principal.
    CONFERE(b.hit[B_CONTROL].right > 1366 && b.hit[B_CLOCK].right <= 2560 / 1.5f);
    CONFERE(B.hit[B_CONTROL].right > 0 && B.hit[B_CLOCK].right <= 1366);
    // Os widgets e a ilha ficam na principal.
    CONFERE(Onde(W1.hwnd).right <= 1366 && Onde(I.win).left < 1366);
}

CASO(telas_ligar_desligar_e_trocar) {
    falso::Definir("dockBehavior", "always");
    LoadSettings();
    {
        ComIlha ui;
        CONFERE(Barras(1));
        IGUAL(falso::S().barras.size(), (size_t)2);  // a barra e o Dock
        const HWND janelaDaBarra = B.win.hwnd;

        SegundaTela();
        MudouAsTelas();
        CONFERE(Barras(2));
        CONFERE(!IsWindow(janelaDaBarra));
        IGUAL(falso::S().barras.size(), (size_t)3);
        IGUAL(Abertas(L"MacUI.DockEdge"), 1);

        // A escala da segunda tela muda sem mudar a resolução.
        falso::S().outras[0].escala = 1;
        SendMessageW(g_otherBars[0]->win.hwnd, WM_DPICHANGED, MAKEWPARAM(96, 96), 0);
        Aguardar(3000, [] { return g_otherBars.size() == 1 && g_otherBars[0]->at.scale == 1; });
        IGUAL(Texto(Onde(g_otherBars[0]->win.hwnd)), std::wstring(L"1366 0 3926 34"));

        // Desligada.
        falso::S().outras.clear();
        MudouAsTelas();
        CONFERE(Barras(1));
        IGUAL(Abertas(L"MacUI.Bar"), 1);
        IGUAL(Abertas(L"MacUI.Dock"), 1);
        IGUAL(Abertas(L"MacUI.DockInput"), 1);
        IGUAL(Abertas(L"MacUI.DockEdge"), 0);
        IGUAL(falso::S().barras.size(), (size_t)2);

        // Outra tela passa a ser a principal, em 150%, e a antiga fica à esquerda.
        falso::S().tela = {0, 0, 2560, 1600};
        falso::S().escala = 1.5f;
        falso::S().outras = {{RECT{-1366, 0, 0, 768}, 1, L"TELA2"}};
        MudouAsTelas();
        CONFERE(Barras(2));
        IGUAL(Reservado(B.win.hwnd), std::wstring(L"0 0 2560 51"));
        IGUAL(Reservado(g_otherBars[0]->win.hwnd), std::wstring(L"-1366 0 0 34"));
        IGUAL(falso::S().barras.size(), (size_t)3);
        for (auto& [h, r] : falso::S().barras)
            CONFERE(IsWindow(h));
    }
    // Nada sobra: nem janela, nem espaço reservado.
    CONFERE(falso::S().barras.empty());
    IGUAL(falso::S().barrasRegistradas, falso::S().barrasRemovidas);
    for (PCWSTR c : {L"MacUI.Bar", L"MacUI.Dock", L"MacUI.DockInput", L"MacUI.DockEdge"})
        IGUAL(Abertas(c), 0);
}

CASO(telas_barra_so_na_principal) {
    falso::Definir("menuBarAllScreens", "false");
    LoadSettings();
    SegundaTela();
    ComIlha ui;
    CONFERE(Barras(1));
    IGUAL(Abertas(L"MacUI.Bar"), 1);
    IGUAL(falso::S().barras.size(), (size_t)2);  // a barra e o Dock, na principal
}

CASO(telas_menus_e_paineis_na_tela_certa) {
    SegundaTela();
    ComIlha ui;
    CONFERE(Barras(2));
    BarWin& b = *g_otherBars[0];
    // O menu da maçã, na barra da segunda tela.
    NaBarra(b, B_LOGO, WM_LBUTTONDOWN);
    CONFERE(Aguardar(2000, [] { return P.win.hwnd != nullptr; }) < 2000);
    IGUAL(P.at.name, std::wstring(L"TELA2"));
    CONFERE(P.rc.left >= 1366 && P.rc.right <= 3926);
    IGUAL((int)P.rc.top, (int)((S.barHeight + 3) * 1.5f));
    // O mesmo menu na barra principal troca de tela, em vez de só fechar.
    NaBarra(B, B_LOGO, WM_LBUTTONDOWN);
    CONFERE(Aguardar(2000, [] { return P.win.hwnd && P.at.name == L"TELA1"; }) < 2000);
    CONFERE(P.rc.right <= 1366);
    ClosePopup();

    // A Central abre sob o ícone da barra clicada.
    NaBarra(b, B_CONTROL, WM_LBUTTONUP);
    CONFERE(Q.p.Open());
    IGUAL(Q.p.at.name, std::wstring(L"TELA2"));
    CONFERE(Q.p.x >= 1366 && Q.p.x + (int)(Q.p.w * 1.5f) <= 3926);
    IGUAL(Q.p.y, (int)((S.barHeight + 8) * 1.5f));
    IGUAL((int)(Onde(Q.p.win.hwnd).right - Onde(Q.p.win.hwnd).left), (int)ceilf(Q.p.w * 1.5f) + 2 * (int)(kMargin * 1.5f));
    // O mesmo ícone na outra barra traz a Central para lá.
    NaBarra(B, B_CONTROL, WM_LBUTTONUP);
    CONFERE(Q.p.Open() && Q.p.at.name == L"TELA1" && Q.p.x + (int)Q.p.w <= 1366);
    NaBarra(B, B_CONTROL, WM_LBUTTONUP);
    CONFERE(!Q.p.Open());

    // Pelo teclado, o Iniciar e a busca abrem na tela do mouse.
    for (int tecla : {KEY_START, KEY_SEARCH}) {
        falso::S().mouse = {2500, 700};
        OnHotkey(tecla);
        CONFERE(StartOpen());
        CONFERE(N.p.x >= 1366 && N.p.y >= 0 && N.p.y + (int)(N.p.h * 1.5f) <= 1600);
        CloseStart();
        N.closedAt = 0;
    }
    falso::S().mouse = {500, 300};
    OnHotkey(KEY_START);
    CONFERE(StartOpen() && N.p.x + (int)(N.p.w) <= 1366);
    CloseStart();

    // Um alerta e a janela "Sobre" abrem onde a pessoa está agindo.
    g_at = b.at;
    OpenAbout();
    CONFERE(Onde(A.win.hwnd).left >= 1366);
    A.win.Destroy();
}

CASO(telas_tela_cheia_em_cada_uma) {
    SegundaTela();
    ComIlha ui;
    Janelas j;
    CONFERE(Barras(2));
    const HWND principal = B.win.hwnd, segunda = g_otherBars[0]->win.hwnd;
    HWND video = j.Nova(L"Exemplo.Musica", L"Filme"), notas = j.Nova(L"Exemplo.Notas", L"Notas");
    SetWindowLongPtrW(video, GWL_STYLE, (LONG_PTR)(WS_POPUP | WS_VISIBLE));  // sem borda, cabe em qualquer tamanho
    auto focar = [](HWND h) {
        falso::S().emFoco = h;
        UpdateForeground();
    };
    // Tela cheia na segunda: só a barra dela sai.
    SetWindowPos(video, nullptr, 1366, 0, 2560, 1600, SWP_NOZORDER | SWP_NOACTIVATE);
    focar(video);
    CONFERE(IsWindowVisible(principal) && !IsWindowVisible(segunda));
    CONFERE(!g_fullscreen && g_focusFull);
    // Trabalhando na principal, o filme continua em tela cheia.
    focar(notas);
    CONFERE(IsWindowVisible(principal) && !IsWindowVisible(segunda));
    CONFERE(!g_fullscreen && !g_focusFull);
    // O filme sai da tela cheia.
    SetWindowPos(video, nullptr, 1500, 100, 800, 600, SWP_NOZORDER | SWP_NOACTIVATE);
    UpdateForeground();
    CONFERE(IsWindowVisible(segunda));
    // Na principal, some o que é dela: barra e ilha.
    SetWindowPos(video, nullptr, 0, 0, 1366, 768, SWP_NOZORDER | SWP_NOACTIVATE);
    focar(video);
    CONFERE(!IsWindowVisible(principal) && IsWindowVisible(segunda));
    CONFERE(g_fullscreen);
    // A interface refeita não volta por cima do filme.
    focar(video);
    Rebuild();
    CONFERE(!IsWindowVisible(B.win.hwnd) && IsWindowVisible(g_otherBars[0]->win.hwnd));
    // Uma janela comum na frente, na mesma tela: a barra volta, como com um monitor só.
    focar(notas);
    CONFERE(IsWindowVisible(B.win.hwnd) && !g_fullscreen);
}

// O mouse na beirada de baixo da outra tela.
static HWND Beirada() {
    CONFERE(g_edges.size() == 1);
    return g_edges.empty() ? nullptr : g_edges[0].hwnd;
}
static void NaBeirada(HWND h) {
    const RECT r = Onde(h);
    falso::S().mouse = {(r.left + r.right) / 2, r.bottom - 1};
    SendMessageW(h, WM_MOUSEMOVE, 0, MAKELPARAM((r.right - r.left) / 2, 0));
}

CASO(telas_dock_vai_para_a_tela_do_mouse) {
    falso::Definir("dockBehavior", "always");
    LoadSettings();
    SegundaTela();
    ComDock ui;
    IGUAL(D.at.name, std::wstring(L"TELA1"));
    IGUAL(Abertas(L"MacUI.DockEdge"), 1);
    RECT r = Onde(Beirada());
    IGUAL((int)r.bottom, 1600);
    CONFERE(r.left >= 1366 && r.right <= 3926 && r.bottom - r.top == 3);
    const HWND antes = D.win.hwnd;
    CONFERE(falso::S().barras[D.hit].bottom == 768);

    // Passar depressa, ou com um botão apertado, não leva o Dock.
    NaBeirada(Beirada());
    SendMessageW(Beirada(), WM_MOUSELEAVE, 0, 0);
    ambiente::Esperar(kEdgeMs + 200);
    CONFERE(D.win.hwnd == antes);
    falso::S().teclas = {VK_LBUTTON};
    NaBeirada(Beirada());
    ambiente::Esperar(kEdgeMs + 200);
    CONFERE(D.win.hwnd == antes);
    falso::S().teclas.clear();
    SendMessageW(Beirada(), WM_MOUSELEAVE, 0, 0);

    // Parado, o Dock vai.
    NaBeirada(Beirada());
    CONFERE(Aguardar(3000, [] { return D.at.name == L"TELA2"; }) < 3000);
    CONFERE(!IsWindow(antes) && D.inside);
    r = Onde(D.hit);
    CONFERE(r.left >= 1366 && r.right <= 3926 && r.bottom == 1600);
    IGUAL((int)falso::S().barras[D.hit].left, 1366);
    IGUAL((int)falso::S().barras[D.hit].bottom, 1600);
    IGUAL(falso::S().barras.size(), (size_t)3);
    IGUAL(Abertas(L"MacUI.Dock"), 1);
    CONFERE(Onde(Beirada()).right <= 1366);

    // A tela escolhida vale depois de refazer a interface, de desligar e de ligar de novo.
    Rebuild();
    IGUAL(D.at.name, std::wstring(L"TELA2"));
    // No Iniciar da outra tela, não há Dock para deixar à mostra.
    g_at = g_screens[0];
    float abaixo = 0;
    StartHeight(abaixo);
    IGUAL(abaixo, 14.f);
    falso::S().outras.clear();
    MudouAsTelas();
    CONFERE(Barras(1));
    IGUAL(D.at.name, std::wstring(L"TELA1"));
    IGUAL(Abertas(L"MacUI.DockEdge"), 0);
    SegundaTela();
    MudouAsTelas();
    CONFERE(Barras(2));
    IGUAL(D.at.name, std::wstring(L"TELA2"));

    // Desligada a opção, ele fica na principal.
    S.dockFollows = false;
    Rebuild();
    IGUAL(D.at.name, std::wstring(L"TELA1"));
    IGUAL(Abertas(L"MacUI.DockEdge"), 0);
}

////////////////////////////////////////////////////////////////////////////////
// Prévia com a barra de espaço

// Um arquivo com este conteúdo.
static std::wstring Conteudo(Pasta& p, const std::wstring& nome, const std::string& bytes) {
    std::wstring caminho = p.Arquivo(nome, 0);
    HANDLE f = CreateFileW(caminho.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    CONFERE(f != INVALID_HANDLE_VALUE);
    DWORD n = 0;
    WriteFile(f, bytes.data(), (DWORD)bytes.size(), &n, nullptr);
    CloseHandle(f);
    return caminho;
}
static std::wstring Figura(Pasta& p, const std::wstring& nome, int w, int h) {
    imagem::Imagem im = ficticio::Paisagem(w, h);
    std::wstring caminho = p.Arquivo(nome, 0);
    imagem::Gravar(im, caminho);
    return caminho;
}

// Como o mod: a leitura fora da thread da interface.
static Win::LookContent LerFora(const std::wstring& caminho, UINT pagina, SIZE max) {
    Win::LookContent c;
    std::thread([&] {
        const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        c = Win::LookLoad(caminho, pagina, max);
        if (SUCCEEDED(com))
            CoUninitialize();
    }).join();
    return c;
}

CASO(previa_tipos_de_arquivo) {
    IGUAL((int)Win::LookKindOf(L"C:\\x\\Foto.PNG"), (int)Win::LookKind::Image);
    IGUAL((int)Win::LookKindOf(L"C:\\x\\foto.jpeg"), (int)Win::LookKind::Image);
    IGUAL((int)Win::LookKindOf(L"C:\\x\\Contrato.pdf"), (int)Win::LookKind::Pdf);
    IGUAL((int)Win::LookKindOf(L"C:\\x\\notas.txt"), (int)Win::LookKind::Text);
    IGUAL((int)Win::LookKindOf(L"C:\\x\\.gitignore"), (int)Win::LookKind::Text);
    // O resto segue com o Espaço de sempre.
    for (PCWSTR n : {L"C:\\x\\planilha.xlsx", L"C:\\x\\programa.exe", L"C:\\x\\pasta", L"C:\\x\\pacote.zip", L"C:\\x\\atalho.lnk", L"C:\\x\\a.p"})
        IGUAL((int)Win::LookKindOf(n), (int)Win::LookKind::None);
}

CASO(previa_o_espaco_de_quem_digita) {
    using Win::LookAct;
    auto faz = [](WPARAM tecla, bool lista, bool com, bool repetida, bool digitando, bool aberta) {
        return (int)Win::LookKeyAct(tecla, lista, com, repetida, digitando, aberta);
    };
    IGUAL(faz(VK_SPACE, true, false, false, false, false), (int)LookAct::Open);
    IGUAL(faz(VK_SPACE, true, false, false, false, true), (int)LookAct::Close);
    IGUAL(faz(VK_ESCAPE, true, false, false, false, true), (int)LookAct::Close);
    // Fora da lista (renomear, busca, endereço, árvore), com Ctrl ou Shift, no meio de um nome.
    IGUAL(faz(VK_SPACE, false, false, false, false, false), (int)LookAct::Pass);
    IGUAL(faz(VK_SPACE, true, true, false, false, false), (int)LookAct::Pass);
    IGUAL(faz(VK_SPACE, true, false, false, true, false), (int)LookAct::Pass);
    IGUAL(faz(VK_ESCAPE, true, false, false, false, false), (int)LookAct::Pass);
    IGUAL(faz(VK_RETURN, true, false, false, false, true), (int)LookAct::Pass);
    // Segurar a tecla não abre e fecha sem parar.
    IGUAL(faz(VK_SPACE, true, false, true, false, true), (int)LookAct::Swallow);
    IGUAL(faz(VK_SPACE, true, false, true, false, false), (int)LookAct::Pass);
}

CASO(previa_texto) {
    std::vector<std::wstring> l;
    CONFERE(Win::LookLines("\xEF\xBB\xBF" "a\xC3\xA7\xC3\xA3o\r\n\tfim\n", false, l));
    IGUAL(l.size(), (size_t)2);
    IGUAL(l[0], std::wstring(L"ação"));
    IGUAL(l[1], std::wstring(L"    fim"));
    l.clear();
    CONFERE(Win::LookLines(std::string("\xFF\xFEo\0i\0", 6), false, l));
    IGUAL(l[0], std::wstring(L"oi"));
    // Um arquivo binário não vira texto.
    l.clear();
    CONFERE(!Win::LookLines(std::string("MZ\0\0\x90", 5), false, l));
    // Cortado no meio de um caractere: nada de lixo, e o aviso de que há mais.
    l.clear();
    CONFERE(Win::LookLines("cora\xC3\xA7\xC3", true, l));
    IGUAL(l.size(), (size_t)2);
    IGUAL(l[0], std::wstring(L"coraç"));
    IGUAL(l[1], std::wstring(L"…"));
    // Uma linha enorme e muitas linhas têm limite.
    l.clear();
    CONFERE(Win::LookLines(std::string(20000, 'a') + std::string(20000, '\n'), false, l));
    IGUAL(l[0].size(), Win::kLookColumns);
    IGUAL(l.size(), Win::kLookLines + 1);
}

CASO(previa_le_o_arquivo) {
    Pasta p;
    const SIZE max{800, 600};
    auto ler = [&](const std::wstring& c, UINT pagina = 0) { return LerFora(c, pagina, max); };

    auto c = ler(Figura(p, L"grande.png", 1600, 900));
    CONFERE(c.problem.empty());
    IGUAL(c.w, 800);
    IGUAL(c.h, 450);
    CONFERE(c.detail.starts_with(L"1600 × 900"));
    c = ler(Figura(p, L"pequena.png", 120, 80));  // não amplia
    IGUAL(c.w, 120);
    IGUAL(c.h, 80);

    c = ler(Conteudo(p, L"quebrada.png", "\x89PNG\r\n\x1a\n lixo"));
    CONFERE(c.px.empty() && !c.problem.empty());
    c = ler(Conteudo(p, L"quebrado.pdf", "%PDF-1.4\nlixo"));
    CONFERE(c.px.empty() && !c.problem.empty());
    c = ler(Conteudo(p, L"vazio.txt", ""));
    CONFERE(c.problem.empty() && c.lines.empty());
    c = ler(Conteudo(p, L"programa.txt", std::string("MZ\0\0", 4)));
    CONFERE(!c.problem.empty());
    c = ler(Conteudo(p, L"longo.txt", std::string(1 << 20, 'a')));
    CONFERE(c.lines.size() == 2 && c.lines.back() == L"…");
    c = ler(p.raiz + L"\\nada.png");
    CONFERE(!c.problem.empty());
    c = ler(p.raiz);
    CONFERE(c.folder && c.problem.empty());
    c = ler(Conteudo(p, L"planilha.xlsx", "xyz"));
    CONFERE(c.kind == Win::LookKind::None && c.problem.empty() && !c.detail.empty());

    // Um arquivo que só está na nuvem não é aberto (e assim não é baixado).
    const std::wstring nuvem = Conteudo(p, L"nuvem.txt", "oi");
    SetFileAttributesW(nuvem.c_str(), FILE_ATTRIBUTE_OFFLINE);
    c = ler(nuvem);
    CONFERE(c.lines.empty() && !c.problem.empty());
    SetFileAttributesW(nuvem.c_str(), FILE_ATTRIBUTE_NORMAL);

    // Enorme: recusado sem ler.
    const std::wstring enorme = Conteudo(p, L"enorme.png", "x");
    HANDLE f = CreateFileW(enorme.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    DWORD n = 0;
    DeviceIoControl(f, FSCTL_SET_SPARSE, nullptr, 0, nullptr, 0, &n, nullptr);
    LARGE_INTEGER fim{};
    fim.QuadPart = (LONGLONG)Win::kLookMaxBytes + 1;
    SetFilePointerEx(f, fim, nullptr, FILE_BEGIN);
    SetEndOfFile(f);
    CloseHandle(f);
    c = ler(enorme);
    CONFERE(c.px.empty() && !c.problem.empty());

    // PDF de duas páginas.
    const std::wstring pdf = Conteudo(p, L"carta.pdf", ficticio::Pdf({"Primeira pagina", "Segunda pagina"}));
    c = ler(pdf);
    CONFERE(c.problem.empty());
    IGUAL(c.pages, 2u);
    CONFERE(c.h == 600 && c.w > 420 && c.w < 430);  // A4 em pé, na altura pedida
    const auto primeira = c.px;
    c = ler(pdf, 1);
    IGUAL(c.page, 1u);
    CONFERE(c.px != primeira);
    c = ler(pdf, 9);
    IGUAL(c.page, 1u);
}

// Uma pasta aberta em um navegador do Explorador de verdade, dentro do teste.
struct Navegador : winrt::implements<Navegador, IShellBrowser> {
    com_ptr<IExplorerBrowser> eb;
    HRESULT __stdcall GetWindow(HWND* h) noexcept override { return *h = nullptr, E_NOTIMPL; }
    HRESULT __stdcall ContextSensitiveHelp(BOOL) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall InsertMenusSB(HMENU, LPOLEMENUGROUPWIDTHS) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetMenuSB(HMENU, HOLEMENU, HWND) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall RemoveMenusSB(HMENU) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetStatusTextSB(LPCWSTR) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall EnableModelessSB(BOOL) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall TranslateAcceleratorSB(MSG*, WORD) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall BrowseObject(PCUIDLIST_RELATIVE, UINT) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetViewStateStream(DWORD, IStream**) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetControlWindow(UINT, HWND*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SendControlMsg(UINT, UINT, WPARAM, LPARAM, LRESULT*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall QueryActiveShellView(IShellView** v) noexcept override { return eb->GetCurrentView(IID_PPV_ARGS(v)); }
    HRESULT __stdcall OnViewWindowActive(IShellView*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetToolbarItems(LPTBBUTTONSB, UINT, UINT) noexcept override { return E_NOTIMPL; }
};
static LRESULT CALLBACK JanelaDoNavegador(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_USER + 7)
        return (LRESULT)(IShellBrowser*)GetWindowLongPtrW(h, GWLP_USERDATA);
    return DefWindowProcW(h, m, w, l);
}

struct PastaAberta {
    HWND h{};
    com_ptr<Navegador> nav;
    PastaAberta(const std::wstring& pasta) {
        h = MakeWindow(L"MacUI.Teste.Pasta", JanelaDoNavegador, 0, WS_OVERLAPPEDWINDOW, {0, 0, 900, 600});
        nav = winrt::make_self<Navegador>();
        nav->eb = winrt::create_instance<IExplorerBrowser>(CLSID_ExplorerBrowser);
        RECT r{0, 0, 880, 560};
        FOLDERSETTINGS fs{FVM_DETAILS, FWF_NOWEBVIEW};
        winrt::check_hresult(nav->eb->Initialize(h, &r, &fs));
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)(IShellBrowser*)nav.get());
        ShowWindow(h, SW_SHOWNOACTIVATE);
        com_ptr<IShellItem> item;
        winrt::check_hresult(SHCreateItemFromParsingName(pasta.c_str(), nullptr, IID_PPV_ARGS(item.put())));
        winrt::check_hresult(nav->eb->BrowseToObject(item.get(), SBSP_ABSOLUTE));
        falso::S().emFoco = h;
    }
    ~PastaAberta() {
        Win::LookStop();
        nav->eb->Destroy();
        DestroyWindow(h);
    }
    com_ptr<IFolderView2> Vista_() {
        com_ptr<IFolderView2> v;
        nav->eb->GetCurrentView(IID_PPV_ARGS(v.put()));
        return v;
    }
    int Itens() {
        int n = 0;
        if (auto v = Vista_())
            v->ItemCount(SVGIO_ALLVIEW, &n);
        return n;
    }
    // A janela da lista de arquivos.
    HWND Lista() { return Achar(h); }
    static HWND Achar(HWND raiz) {
        for (HWND f = nullptr; (f = FindWindowExW(raiz, f, nullptr, nullptr));) {
            if (Win::IsFileList(f))
                return f;
            if (HWND r = Achar(f))
                return r;
        }
        return nullptr;
    }
    void Selecionar(PCWSTR nome) {
        auto v = Vista_();
        const int n = Itens();
        for (int i = 0; i < n; i++) {
            com_ptr<IShellItem> it;
            PWSTR s = nullptr;
            if (SUCCEEDED(v->GetItem(i, IID_PPV_ARGS(it.put()))) && SUCCEEDED(it->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &s))) {
                if (!wcscmp(s, nome))
                    v->SelectItem(i, SVSI_SELECT | SVSI_FOCUSED | SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE);
                CoTaskMemFree(s);
            }
        }
        ambiente::Esperar(50);
    }
};

// Entrega a tecla ao gancho da prévia, como o laço do Explorador. Devolve se ela foi tomada.
static bool Tecla(HWND h, WPARAM k, UINT m = WM_KEYDOWN, LPARAM l = 1) {
    MSG msg{h, m, k, l};
    Win::LookKeys(HC_ACTION, PM_REMOVE, (LPARAM)&msg);
    return msg.message == WM_NULL;
}
static bool PreviaAberta() { return Win::g_look && IsWindowVisible(Win::g_look); }

CASO(previa_no_explorador) {
    Pasta p;
    Figura(p, L"a foto.png", 640, 400);
    Conteudo(p, L"b notas.txt", "uma\nduas\n");
    Conteudo(p, L"c planilha.xlsx", "x");
    PastaAberta pasta(p.raiz);
    CONFERE(Aguardar(5000, [&] { return pasta.Itens() == 3 && pasta.Lista(); }) < 5000);
    const HWND lista = pasta.Lista();
    if (!lista)
        return;
    SetFocus(lista);
    Win::t_typed = 0;

    // Sem nada selecionado, o Espaço segue o caminho dele.
    CONFERE(!Tecla(lista, VK_SPACE));
    pasta.Selecionar(L"a foto.png");
    CONFERE(Win::LookSelected(Win::LookHost(lista)) == p.raiz + L"\\a foto.png");
    CONFERE(Tecla(lista, VK_SPACE));
    CONFERE(Aguardar(5000, PreviaAberta) < 5000);
    CONFERE(Aguardar(5000, [] { return Win::g_lookLoads == 0; }) < 5000);
    ambiente::Esperar(100);

    // A prévia acompanha a seleção.
    pasta.Selecionar(L"b notas.txt");
    CONFERE(Aguardar(3000, [&] { return Win::g_lookPath == p.raiz + L"\\b notas.txt"; }) < 3000);
    CONFERE(Tecla(lista, VK_SPACE));  // e o Espaço fecha
    CONFERE(Aguardar(3000, [] { return !PreviaAberta(); }) < 3000);

    // Esc fecha; fechada, o Esc é do Explorador.
    CONFERE(Tecla(lista, VK_SPACE));
    CONFERE(Aguardar(5000, PreviaAberta) < 5000);
    CONFERE(Tecla(lista, VK_ESCAPE));
    CONFERE(Aguardar(3000, [] { return !PreviaAberta(); }) < 3000);
    CONFERE(!Tecla(lista, VK_ESCAPE));

    // Ao deixar o Explorador, ela some.
    CONFERE(Tecla(lista, VK_SPACE));
    CONFERE(Aguardar(5000, PreviaAberta) < 5000);
    falso::S().emFoco = nullptr;
    CONFERE(Aguardar(3000, [] { return !PreviaAberta(); }) < 3000);
    falso::S().emFoco = pasta.h;

    // Outro tipo de arquivo: nada muda.
    pasta.Selecionar(L"c planilha.xlsx");
    CONFERE(!Tecla(lista, VK_SPACE));

    // Procurando pelo nome, o Espaço é da busca.
    pasta.Selecionar(L"a foto.png");
    CONFERE(!Tecla(lista, L'a', WM_CHAR));
    CONFERE(!Tecla(lista, VK_SPACE));
    CONFERE(!Tecla(lista, L' ', WM_CHAR));
    Win::t_typed = 0;

    // Ctrl+Espaço seleciona, como sempre.
    BYTE teclas[256]{};
    teclas[VK_CONTROL] = 0x80;
    SetKeyboardState(teclas);
    CONFERE(!Tecla(lista, VK_SPACE));
    teclas[VK_CONTROL] = 0;
    SetKeyboardState(teclas);

    // Renomeando, o Espaço é do nome.
    CONFERE(SUCCEEDED(pasta.Vista_()->DoRename()));
    CONFERE(Aguardar(3000, [&] { return GetFocus() && GetFocus() != lista && ClassOf(GetFocus()) == L"Edit"; }) < 3000);
    CONFERE(!Tecla(GetFocus(), VK_SPACE));
    CONFERE(!PreviaAberta());
    Win::LookShutdown();
}

inline int Rodar(const wchar_t* mod) {
    g_mod = mod;
    ambiente::Opcoes(mod);
    ambiente::IniciarThread();
    int com_falha = 0;
    size_t rodados = 0;
    for (auto& c : Todos()) {
        // Nos outros idiomas só os casos deles: os demais esperam texto em português ou inglês.
        if (!falso::Portugues() && falso::Idioma() != "en" && strncmp(c.nome, "idioma_", 7))
            continue;
        rodados++;
        falso::Registro().clear();
        falso::Guardados().clear();
        falso::S() = falso::Sistema();
        LoadContrast();  // sem tema de contraste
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
        g_notes = {};
        g_noteWatching = g_noteDue = false;
        g_noteAsked = g_noteOk = g_noteQuiet = g_noteHidden = false;
        g_handled.clear();
        g_toasts.clear();
        g_noteApps.clear();
        g_closing.clear();
        g_inviteFrom = 0;
        g_brightShown = 0;
        g_track = {};
        g_islandAsked = false;
        g_islandRead.reset();
        g_locked = g_screenOff = g_fullscreen = false;
        g_screens.assign(1, {});
        g_at = {};
        g_covering.clear();
        g_focusFull = false;
        Win::t_typed = 0;
        g_dockScreen.clear();
        Q.closedOn.clear();
        N.closedOn.clear();
        g_appsPending = false;
        g_readings.clear();
        g_lists.clear();
        g_weather = {};
        Q.closedAt = N.closedAt = 0;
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
    fprintf(stderr, "  %zu casos, %d com falha (%s)\n", rodados, com_falha, falso::Idioma().c_str());
    return com_falha ? 1 : 0;
}

}  // namespace casos
