// Preparação comum: a interface do mod criada dentro do teste, com o sistema falso.
#pragma once

namespace ambiente {

using namespace Ui;

inline void Esperar(int ms) {
    ULONGLONG fim = GetTickCount64() + ms;
    MSG m;
    do {
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        Sleep(2);
    } while (GetTickCount64() < fim);
}

////////////////////////////////////////////////////////////////////////////////
// Leituras e comandos da Central: dados de demonstração, com atraso e contagem. Nenhuma
// chamada de verdade aos rádios, ao som ou ao tocador acontece nos testes.

struct Central {
    std::atomic<int> leituras[PART_COUNT];
    std::atomic<DWORD> atraso[PART_COUNT];  // ms, como um driver que demora a responder
    std::atomic<bool> wifi, bt;
    std::atomic<int> midia[3];  // anterior, pausar ou tocar, próxima
    std::atomic<int> vigias;    // avisos do rádio Bluetooth ligados
    std::atomic<int> vigiaMidia;  // avisos da mídia ligados
    std::atomic<bool> tocando;    // o que a leitura da mídia vai dizer
    std::atomic<bool> semMidia;   // nenhum app com mídia
    // O que a ilha vigia. Nada aqui pergunta nada ao computador de verdade.
    std::atomic<int> vigiaAparelhos;  // vigia do Bluetooth ligada
    std::atomic<int> leiturasCarga, leiturasRede, leiturasSaida, leiturasUnidade;
    std::mutex trava;  // das respostas abaixo
    std::vector<std::pair<GUID, int>> cargas;
    WifiLink rede;
    AudioEnd saida;
    std::map<wchar_t, std::wstring> unidades;  // as removíveis com volume, e o nome de cada uma
    // Uma central de notificações de mentira: a do Windows nunca é lida nem mudada.
    NoteList avisos;  // o que a leitura vai dizer
    std::vector<uint32_t> dispensados;
    std::atomic<int> leiturasAvisos, pedidosAcesso, vigiaAvisos;
    std::atomic<int> comConteudo;  // leituras que pediram o texto ou o resumo dele
    std::atomic<bool> presente;  // há alguém olhando, sem Não Perturbe
    std::vector<TrashBin> lixeiras;  // as pastas vigiadas: nenhuma lixeira de verdade
    AppSources fontes;  // onde os avisos de instalação são esperados: pastas do teste
    // A lista de apps e os ícones, lidos em outras threads: nada do computador é lido.
    AppDb apps;  // o que a leitura da lista vai devolver
    std::atomic<DWORD> atrasoApps, atrasoIcone;
    std::atomic<int> leiturasApps, leiturasIcone;
    std::set<std::wstring> semResposta, semIcone;  // chaves: o ícone não chega, ou falha
    std::atomic<bool> soltar;                      // libera os que não respondiam
    // Arquivos soltos no Dock: nada é aberto nem vai para a Lixeira de verdade.
    std::map<std::wstring, std::set<std::wstring>> tipos;  // o que cada app da Loja abre
    std::vector<std::pair<std::wstring, std::vector<std::wstring>>> abertos;  // app e arquivos
    std::vector<std::vector<std::wstring>> reciclados;
    // O mixer: os pedidos de volume e de mudo por app.
    std::vector<std::tuple<std::wstring, float, int>> volumes;
};

inline Central& C() {
    static Central c;
    return c;
}

// Demora como uma chamada de verdade: desiste se o mod estiver saindo.
inline void Demorar(DWORD ms) {
    if (!ms)
        return;
    if (!g_stopEvent)
        Sleep(ms);
    else if (WaitForSingleObject(g_stopEvent, ms) == WAIT_OBJECT_0)
        throw winrt::hresult_canceled();
}

template <int P>
void Ler(SysState& s) {
    C().leituras[P]++;
    SysState d = ficticio::Sistema();
    d.wifiOn = C().wifi;
    d.btOn = C().bt;
    d.playing = C().tocando;
    if (C().semMidia) {
        d.media = d.session = false;
        d.title.clear();
    }
    Demorar(C().atraso[P]);  // depois de olhar o estado: a resposta chega atrasada
    CopyPart(P, d, s);
}

// O que foi pedido ao Explorador (processos de 32 bits). Por padrão ele recusa, e o pedido segue
// para o ShellExecuteEx falso, como com o Explorador reiniciando.
inline bool (*g_explorador)(const std::wstring&, const std::wstring&, const std::wstring&) =
    [](const std::wstring&, const std::wstring&, const std::wstring&) { return false; };

inline void SistemaFalso() {
    g_explorerOpen = g_explorador;
    for (int i = 0; i < PART_COUNT; i++)
        C().leituras[i] = 0, C().atraso[i] = 0;
    for (auto& m : C().midia)
        m = 0;
    C().wifi = C().bt = C().tocando = true;
    C().semMidia = false;
    C().leiturasCarga = C().leiturasRede = C().leiturasSaida = C().leiturasUnidade = 0;
    C().cargas.clear();
    C().rede = {true, L"Rede de exemplo"};
    C().saida = {L"caixas", L"Alto-falantes"};
    C().unidades.clear();
    C().avisos = NoteList();
    C().avisos.access = NoteList::Allowed;
    C().dispensados.clear();
    C().leiturasAvisos = C().pedidosAcesso = C().vigiaAvisos = C().comConteudo = 0;
    C().presente = false;
    C().lixeiras.clear();
    C().fontes = {};
    C().apps = AppDb();
    C().atrasoApps = C().atrasoIcone = 0;
    C().leiturasApps = C().leiturasIcone = 0;
    C().semResposta.clear();
    C().semIcone.clear();
    C().soltar = false;
    C().tipos.clear();
    C().abertos.clear();
    C().reciclados.clear();
    C().volumes.clear();
    g_calls = {{Ler<PART_WIFI>, Ler<PART_NETWORKS>, Ler<PART_BT>, Ler<PART_DEVICES>, Ler<PART_AIR>, Ler<PART_QUIET>, Ler<PART_BRIGHT>, Ler<PART_SOUND>,
                Ler<PART_MEDIA>},
               [](bool on) { C().wifi = on; },
               [](bool on) { C().bt = on; },
               [](int what) { C().midia[what]++; },
               [](bool on) { C().vigias = on; },
               [](bool on) { C().vigiaMidia = on; },
               [](bool on) { C().vigiaAparelhos = on; },
               []() {
                   std::lock_guard l(C().trava);
                   C().leiturasCarga++;
                   return C().cargas;
               },
               [](WifiLink& r) {
                   std::lock_guard l(C().trava);
                   C().leiturasRede++;
                   r = C().rede;
                   return true;
               },
               [](AudioEnd& s) {
                   std::lock_guard l(C().trava);
                   C().leiturasSaida++;
                   s = C().saida;
                   return true;
               },
               [](wchar_t letra, std::wstring& nome) {
                   std::lock_guard l(C().trava);
                   C().leiturasUnidade++;
                   auto i = C().unidades.find(letra);
                   if (i == C().unidades.end())
                       return false;
                   nome = i->second;
                   return true;
               },
               [](const std::set<uint32_t>& conhecidas, bool pedir, bool conteudo, bool marcas) {
                   std::lock_guard l(C().trava);
                   C().leiturasAvisos++;
                   C().pedidosAcesso += pedir;
                   C().comConteudo += conteudo || marcas;
                   NoteList r;
                   r.access = C().avisos.access;
                   r.quiet = C().avisos.quiet;
                   if (r.access != NoteList::Allowed)
                       return r;
                   for (auto& a : C().avisos.items) {
                       NoteItem& n = r.items.emplace_back();
                       n.id = a.id;
                       if (conhecidas.contains(a.id))
                           continue;  // como a de verdade: das conhecidas, só o número
                       n = a;
                       if (marcas)  // como a de verdade: o resumo de cada texto, mesmo sem o conteúdo
                           for (auto* t : {&a.title, &a.text})
                               if (uint64_t h = Veil::Hash(*t))
                                   n.marks.push_back(h);
                       if (!conteudo)
                           n.title.clear(), n.text.clear();
                   }
                   return r;
               },
               [](uint32_t id) {
                   std::lock_guard l(C().trava);
                   C().dispensados.push_back(id);
                   std::erase_if(C().avisos.items, [id](const NoteItem& n) { return n.id == id; });
                   return true;
               },
               [](bool on) { C().vigiaAvisos = on; },
               []() { return C().presente.load(); },
               []() {
                   std::lock_guard l(C().trava);
                   return C().lixeiras;
               },
               []() {
                   std::lock_guard l(C().trava);
                   return C().fontes;
               },
               []() {
                   C().leiturasApps++;
                   Demorar(C().atrasoApps);
                   std::lock_guard l(C().trava);
                   return C().apps;
               },
               [](const App& a, int lado) -> std::shared_ptr<IconImage> {
                   C().leiturasIcone++;
                   bool presa, falha;
                   {
                       std::lock_guard l(C().trava);
                       presa = C().semResposta.contains(a.key);
                       falha = C().semIcone.contains(a.key);
                   }
                   while (presa && !C().soltar && !g_stopping)
                       Sleep(10);
                   Demorar(C().atrasoIcone);
                   return presa || falha ? nullptr : ficticio::Icone(2, 0x60A5FA, 0x1E3A8A, false, lado);
               },
               [](const std::wstring& app, const std::wstring& tipo) { return C().tipos[app].contains(tipo); },
               [](const std::wstring& app, const std::vector<std::wstring>& arquivos) { C().abertos.push_back({app, arquivos}); },
               [](const std::vector<std::wstring>& arquivos) { C().reciclados.push_back(arquivos); },
               [](const std::wstring& app, float volume, int mudo) {
                   std::lock_guard l(C().trava);
                   C().volumes.push_back({app, volume, mudo});
               }};
}

// Padrões do mod mais as opções dos testes.
inline void Opcoes(const wchar_t* mod) {
    if (!falso::CarregarPadroes(mod)) {
        fwprintf(stderr, L"Não li as opções de %s\n", mod);
        ExitProcess(2);
    }
    falso::Definir("dockBehavior", "always");
    falso::Definir("dockTaskbarPins", "false");
    falso::Definir("dockRunningApps", "false");
    falso::Definir("dockExtraApps", ficticio::kDock);
    falso::Definir("wallpaper", "\"\"");
    falso::Definir("font", "Segoe UI Variable Text");
    falso::Definir("weatherLocation", "Cidade");
    falso::Guardados()[L"startImported"] = L"1";
    PCWSTR explorer = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
    falso::RegistrarDword(HKEY_CURRENT_USER, explorer, L"Start_TrackDocs", 0);
}

// O mesmo que a thread da interface faz, sem ganchos, sem a thread que lê o sistema e sem
// mexer no computador.
inline void IniciarThread() {
    g_inst = GetModuleHandleW(nullptr);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    OleInitialize(nullptr);  // como no mod: o Dock recebe arquivos arrastados
    static auto& dq = *new com_ptr<ABI::Windows::System::IDispatcherQueueController>;  // nunca destruído, como no mod
    CreateDispatcherQueueController({sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE}, dq.put());
    g_ctl = MakeWindow(L"MacUI.Control", SafeProc<ControlProc>, WS_EX_TOOLWINDOW, WS_POPUP, {});
    SistemaFalso();
}

inline void CriarInterface(const wchar_t* mod) {
    Opcoes(mod);
    IniciarThread();
    LoadSettings();
    ficticio::Apps();
    CreateUi();
    Esperar(50);
    ficticio::Clima();
    PaintWidgets();
}

// Uma janela qualquer, para fazer o papel do app em uso.
inline HWND JanelaDeExemplo(PCWSTR titulo) {
    HWND h = MakeWindow(L"MacUI.Teste.App", DefWindowProcW, 0, WS_OVERLAPPEDWINDOW, {200, 150, 700, 500});
    SetWindowTextW(h, titulo);
    ShowWindow(h, SW_SHOWNOACTIVATE);
    return h;
}

}  // namespace ambiente
