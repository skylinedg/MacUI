// As telas que viram imagem. Para acrescentar uma, escreva um bloco em Todas(): monte o
// estado, chame Fotografar com um nome novo e rode "testar.ps1 -Atualizar".
//
// Cada foto é recortada em volta do que está em `foco` (vazio: a tela inteira), para as
// referências ficarem pequenas e a diferença apontar o lugar certo.
#pragma once

namespace cenas {

using namespace Ui;

inline std::wstring g_saida;
inline bool g_escuro;
inline compositor::Imagem g_fundo;

inline int Px(float v) { return (int)(v * g_scale + .5f); }

inline RECT Area(Panel& p) {
    RECT r = p.Bounds();
    InflateRect(&r, Px(24), Px(30));
    return r;
}
inline RECT AreaDock() {
    return {(int)D.left - Px(20), g_mon.bottom - (int)(DockHeight() + DockMargin()) - Px(70), (int)(D.left + D.width) + Px(20), g_mon.bottom};
}
inline RECT AreaMenu(float folga = 14) {
    RECT r = P.rc;
    InflateRect(&r, Px(folga), Px(folga));
    return r;
}
inline RECT Canto() { return {g_mon.left, g_mon.top, g_mon.left + 1, g_mon.top + 1}; }

// O que o Windows desenharia numa miniatura: uma janela inventada.
inline void JanelaDesenhada(imagem::Imagem& tela, RECT r, int jeito) {
    auto cor = [&](RECT a, UINT32 c) {
        IntersectRect(&a, &a, &r);
        for (int y = std::max(0L, a.top); y < std::min((LONG)tela.h, a.bottom); y++)
            for (int x = std::max(0L, a.left); x < std::min((LONG)tela.w, a.right); x++) {
                BYTE* p = tela.em(x, y);
                p[0] = (BYTE)c, p[1] = (BYTE)(c >> 8), p[2] = (BYTE)(c >> 16), p[3] = 255;
            }
    };
    const int w = r.right - r.left, h = r.bottom - r.top, barra = h / 8, m = w / 16;
    const UINT32 destaque[] = {0x3D7BE0, 0x57C2A8, 0xF2A65A};
    cor(r, g_escuro ? 0x202226 : 0xFFFFFF);
    cor({r.left, r.top, r.right, r.top + barra}, g_escuro ? 0x34373D : 0xE6E8EC);
    cor({r.left + m, r.top + barra + m, r.left + w / 2, r.top + barra + m + h / 8}, destaque[jeito % 3]);
    for (int i = 0; i < 4; i++) {
        const int y = r.top + barra + m + h / 5 + i * h / 9;
        cor({r.left + m, y, r.right - m - (i * 7 + jeito * 13) % 5 * w / 14, y + std::max(2, h / 28)}, g_escuro ? 0x5A5E66 : 0xC9CDD4);
    }
}

// Em outro idioma, que não o português das referências, só as telas com mais texto, onde um
// corte ou uma sobreposição apareceria.
inline bool MuitoTexto(PCWSTR nome) {
    static const std::set<std::wstring> telas = {
        L"alerta_desligar", L"area_de_trabalho", L"barra_nome_longo", L"busca", L"busca_conta", L"busca_conversao",
        L"busca_resultados", L"calendario", L"central", L"central_bateria", L"central_bluetooth",
        L"central_bluetooth_buscando", L"central_desligada", L"central_som", L"central_som_muitos_apps", L"central_wifi",
        L"central_wifi_senha", L"central_wifi_senha_errada", L"dock_menu", L"dock_previas_muitas", L"dock_remover",
        L"dock_soltar_na_lixeira", L"dock_soltar_no_app", L"ilha_aviso_bateria_fraca", L"ilha_aviso_carregador",
        L"ilha_aviso_desconectado", L"ilha_aviso_sem_wifi", L"ilha_convite", L"ilha_notas_escondidas_apps",
        L"ilha_notas_varios_apps", L"ilha_sem_acesso", L"iniciar", L"iniciar_busca", L"iniciar_energia",
        L"iniciar_menu_recente", L"iniciar_todos", L"menu_arquivo", L"menu_logo", L"menu_logo_versao_nova",
        L"previa_carregando", L"previa_sem_previa", L"previsao", L"previsao_sem_dados", L"sobre", L"widgets_segunda"};
    return telas.contains(nome);
}

inline void Fotografar(PCWSTR nome, std::initializer_list<RECT> foco = {}) {
    if (!falso::Portugues() && !MuitoTexto(nome))
        return;
    if (getenv("MACUI_LOG"))
        fwprintf(stderr, L"  cena %s\n", nome);
    compositor::Quadro q;
    q.tela = g_fundo;
    q.desfoque = 27 * g_scale;
    for (GlassWin* g : {&W1, &W2, &A.win, &B.win, &D.win, &g_peek.win, &g_drag.ghost, &N.p.win, &Q.p.win, &g_osd.win, &g_alert.win, &P.win}) {
        if (g == &N.p.win)  // a ilha fica acima da barra e do Dock, abaixo dos painéis e menus
            q.Arvore(I.win, I.root);
        q.Janela(*g, g == &A.win || g == &P.win || g == &g_peek.win ? 8 * g_scale : 0);
        if (g == &g_peek.win && g->hwnd) {  // as miniaturas, por cima da janela, como no Windows
            RECT w;
            GetWindowRect(g->hwnd, &w);
            int jeito = 0;
            for (auto& [t, m] : falso::Miniaturas())
                if (m.destino == g->hwnd && m.visivel) {
                    RECT a = m.onde;
                    OffsetRect(&a, w.left - g_mon.left, w.top - g_mon.top);
                    JanelaDesenhada(q.tela, a, jeito++);
                }
        }
    }
    RECT tela = g_mon, r{};
    for (auto& f : foco)
        UnionRect(&r, &r, &f);
    if (IsRectEmpty(&r))
        r = tela;
    IntersectRect(&r, &r, &tela);
    imagem::Imagem corte(r.right - r.left, r.bottom - r.top);
    for (int y = 0; y < corte.h; y++)
        memcpy(corte.em(0, y), q.tela.em(r.left - tela.left, r.top - tela.top + y), (size_t)corte.w * 4);
    imagem::Gravar(corte, g_saida + L"\\" + nome + L".png");
    for (auto w : std::vector<GlassWin>(std::move(g_fading)))
        w.Destroy();
    g_fading.clear();
}

inline void FecharTudo() {
    ClosePopup();
    CloseStart();
    CloseControl();
    CloseOsd();
    g_alert.Close();
    A.win.Destroy();
    N.closedAt = Q.closedAt = 0;
    P.closedAt = 0;
    ambiente::Esperar(20);
}

inline void Barra(const std::wstring& app) {
    B.app = app;
    PaintBar();
}

inline void PintarIniciar() {
    N.q.blink = true;
    N.p.Paint();
}

inline void Central(PCWSTR nome, int pagina, int botao, int mes = 0) {
    ToggleControl(pagina, botao);
    Q.month = mes;
    Q.p.Paint();
    ambiente::Esperar(30);
    Fotografar(nome, {Area(Q.p), {Q.p.x, 0, Q.p.x + 1, 1}});
    FecharTudo();
}

inline RECT AreaDe(GlassWin& g) {
    RECT r{};
    GetWindowRect(g.hwnd, &r);
    return r;
}

// A previsão, ao lado do widget de onde ela sai.
inline void Previsao(PCWSTR nome) {
    PaintWidgets();
    ToggleControl(PAGE_WEATHER, FROM_WEATHER);
    Q.p.Paint();
    ambiente::Esperar(30);
    Fotografar(nome, {Area(Q.p), AreaDe(W1), {g_mon.right - 1, 0, g_mon.right, 1}});
    FecharTudo();
}

// Uma busca na tela do meio, como o Alt+Espaço.
inline void Busca(PCWSTR nome, PCWSTR texto) {
    ToggleStart(true);
    N.q.Set(texto);
    Search();
    ambiente::Esperar(250);
    SizeSpot();
    PintarIniciar();
    Fotografar(nome, {Area(N.p)});
    FecharTudo();
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: cada estado, com faixas inventadas

inline void Faixa(PCWSTR titulo, PCWSTR artista, bool capa = true, bool tocando = true) {
    SysState s = ficticio::Sistema();
    s.title = titulo;
    s.artist = artista;
    s.playing = tocando;
    if (!capa)
        s.art = nullptr;
    IslandMedia(s);
    IslandUpdate(true);
}

inline void SemIlha() {
    g_island = {};
    g_track = {};
    S.islandAlways = false;
    IslandUpdate(true);
}

inline void Ilha() {
    Y = ficticio::Sistema();
    RECT area{g_mon.right / 2 - Px(230), 0, g_mon.right / 2 + Px(230), Px(172)};
    RECT barra{0, 0, g_mon.right, Px((float)S.barHeight)};
    const PCWSTR nome = Tr(L"Canção de Exemplo", L"Example Song"), banda = Tr(L"Banda Fictícia", L"Fictional Band");
    auto cartao = [&](PCWSTR arquivo) {
        g_island.Expand(true, GetTickCount64());
        IslandUpdate(true);
        Fotografar(arquivo, {area});
        g_island.Expand(false, GetTickCount64());
        IslandUpdate(true);
    };

    SemIlha();
    Fotografar(L"ilha_oculta", {area});
    S.islandAlways = true;
    IslandUpdate(true);
    Fotografar(L"ilha_repouso", {area});
    S.islandAlways = false;

    Faixa(nome, banda);
    Fotografar(L"ilha_compacta", {area});
    Faixa(nome, banda, true, false);  // pausada há pouco: continua à mão, com a onda parada
    Fotografar(L"ilha_pausada", {area});

    Faixa(nome, banda);
    IslandVolume();
    Fotografar(L"ilha_volume", {area});
    B.muted = true;
    IslandVolume();
    Fotografar(L"ilha_mudo", {area});
    B.muted = false;
    g_island.Dismiss(GetTickCount64());
    IslandUpdate(true);

    // Os avisos do sistema, com o texto que as regras escrevem e nomes inventados.
    auto aviso = [&](PCWSTR arquivo, auto&& preparar, int mouse = -1) {
        NoticeRules r;
        r.Bluetooth({BtSignal::Listed, false}, 0);
        preparar(r);
        if (r.out.empty())
            return;
        g_island.Publish(std::move(r.out.back()), GetTickCount64());
        IslandUpdate(true);
        if (mouse >= 0) {
            I.hot = mouse;
            IslandUpdate(true);
        }
        Fotografar(arquivo, {area});
        I.hot = -1;
        g_island.Dismiss(GetTickCount64());
        IslandUpdate(true);
    };
    auto aparelho = [](NoticeRules& r, PCWSTR nome_, PCWSTR icone, bool desligar, int carga) {
        BtSignal s{BtSignal::Added, false, L"a"};
        s.on = s.paired = true;
        s.container = GUID{1};
        s.name = nome_;
        s.glyph = icone;
        r.Bluetooth(s, 1000);
        if (desligar) {
            r.out.clear();
            BtSignal d{BtSignal::Updated, false, L"a"};
            d.on = false;
            r.Bluetooth(d, 2000);
            r.Advance(2000 + kBtHold);
        }
        if (!r.out.empty())
            r.out.back().level = carga;
    };
    const PCWSTR fone = Tr(L"Fone de exemplo", L"Example headphones");
    aviso(L"ilha_aviso_fone", [&](NoticeRules& r) { aparelho(r, fone, L"\uE7F6", false, 72); });
    aviso(L"ilha_aviso_fone_sem_bateria", [&](NoticeRules& r) { aparelho(r, fone, L"\uE7F6", false, -1); });
    aviso(L"ilha_aviso_desconectado", [&](NoticeRules& r) { aparelho(r, Tr(L"Mouse de exemplo", L"Example mouse"), L"\uE962", true, -1); });
    aviso(L"ilha_aviso_nome_longo", [&](NoticeRules& r) {
        aparelho(r, Tr(L"Teclado de exemplo com um nome que não cabe no aviso", L"Example keyboard with a name too long for the notice"), L"\uE92E", false, 100);
    });
    aviso(L"ilha_aviso_carregador", [](NoticeRules& r) {
        r.Power(64, false, 0);
        r.Power(64, true, 10000);
    });
    aviso(L"ilha_aviso_bateria", [](NoticeRules& r) {
        r.Power(64, true, 0);
        r.Power(64, false, 10000);
    });
    aviso(L"ilha_aviso_bateria_fraca", [](NoticeRules& r) {
        r.Power(30, false, 0);
        r.Power(20, false, 10000);
    });
    auto unidade = [](NoticeRules& r) { r.DriveIn(L'E', Tr(L"Pendrive de exemplo", L"Example drive"), 1000); };
    aviso(L"ilha_aviso_unidade", unidade);
    aviso(L"ilha_aviso_unidade_mouse", unidade, 0);
    aviso(L"ilha_aviso_wifi", [](NoticeRules& r) {
        r.Link({false}, 0);
        r.Link({true, Tr(L"Rede de exemplo", L"Example network")}, 1000);
        r.Advance(1000 + kLinkUp);
    });
    aviso(L"ilha_aviso_sem_wifi", [](NoticeRules& r) {
        r.Link({true, Tr(L"Rede de exemplo", L"Example network")}, 0);
        r.Link({false}, 1000);
        r.Advance(1000 + kLinkDown);
    });
    aviso(L"ilha_aviso_saida", [](NoticeRules& r) {
        r.Output({L"a", Tr(L"Alto-falantes", L"Speakers")}, 0);
        r.Output({L"b", Tr(L"Monitor de exemplo", L"Example monitor"), {}, L"\uE7F4"}, 1000);
        r.Advance(1000 + kOutputSettle);
    });
    g_brightShown = 70;
    IslandIndicator(L"brightness");
    Fotografar(L"ilha_brilho", {area});
    g_island.Dismiss(GetTickCount64());
    IslandUpdate(true);

    cartao(L"ilha_expandida");
    g_island.Expand(true, GetTickCount64());
    IslandUpdate(true);
    I.hot = 1;  // o mouse sobre o botão de pausar
    IslandUpdate(true);
    Fotografar(L"ilha_expandida_mouse", {area});
    I.hot = -1;
    g_island.Expand(false, GetTickCount64());
    IslandUpdate(true);
    Faixa(nome, banda, false);
    cartao(L"ilha_expandida_sem_capa");
    Faixa(Tr(L"Uma faixa de exemplo com um título tão comprido que não cabe de jeito nenhum no cartão", L"An example track with a title so long that it cannot possibly fit on the card"),
          Tr(L"Um grupo inventado, com participação de muita gente que não existe", L"A made-up band, featuring many people who do not exist"));
    cartao(L"ilha_expandida_titulo_longo");
    Faixa(L"例の曲:夜の散歩", L"架空のバンド", false);
    cartao(L"ilha_expandida_japones");
    Faixa(L"أغنية المثال (مباشر)", L"فرقة خيالية", false);
    cartao(L"ilha_expandida_direita_esquerda");

    // A barra inteira, com nome de app longo e a ilha no meio.
    Faixa(nome, banda);
    Barra(std::wstring(Tr(L"Gerenciador de Biblioteca de Fotos e Vídeos", L"Photo and Video Library Manager")).substr(0, 31) + L"…");
    Fotografar(L"ilha_barra_nome_longo", {barra});
    Barra(Tr(L"Navegador", L"Browser"));

    ToggleControl(PAGE_MAIN, B_CONTROL);
    ambiente::Esperar(30);
    Fotografar(L"ilha_com_central", {area, Area(Q.p)});
    FecharTudo();
    SemIlha();
}

// Notificações e perguntas da ilha, com apps, nomes e textos inventados. Passam pelo mesmo
// caminho de uma leitura da central de notificações.
inline void Notificacoes() {
    Y = ficticio::Sistema();
    RECT area{g_mon.right / 2 - Px(230), 0, g_mon.right / 2 + Px(230), Px(250)};
    SemIlha();
    S.notes = L"on";
    auto nota = [](uint32_t id, const wchar_t* aumid, const wchar_t* app, const wchar_t* titulo, const wchar_t* texto) {
        NoteItem n;
        n.id = id;
        n.aumid = aumid;
        n.app = app;
        n.title = titulo;
        n.text = texto;
        return n;
    };
    const PCWSTR correio = Tr(L"Correio", L"Mail"), agenda = Tr(L"Agenda", L"Calendar"), clima = Tr(L"Clima", L"Weather");
    const PCWSTR ana = L"Ana Exemplo", bia = L"Bia Exemplo";
    auto carta = [&](uint32_t id, const wchar_t* de, const wchar_t* texto) { return nota(id, L"Exemplo.Correio", correio, de, texto); };
    auto reuniao = [&](uint32_t id) {
        return nota(id, L"Exemplo.Agenda", agenda, Tr(L"Reunião de exemplo", L"Example meeting"), Tr(L"Hoje às 15:00, sala fictícia", L"Today at 3 PM, made-up room"));
    };
    auto chuva = [&](uint32_t id) {
        return nota(id, L"Exemplo.Clima", clima, Tr(L"Chuva à tarde", L"Rain this afternoon"), Tr(L"Cidade de Exemplo, 18 graus", L"Example City, 64 degrees"));
    };
    auto avisos = [&](PCWSTR arquivo, std::initializer_list<NoteItem> itens, int mouse = -1) {
        g_notes = {};
        g_notes.baseline = false;
        NoteList l;
        l.access = NoteList::Allowed;
        l.items = itens;
        NotesArrived(l, g_noteTurn);
        if (mouse >= 0) {
            I.hot = mouse;
            IslandUpdate(true);
        }
        if (arquivo)
            Fotografar(arquivo, {area});
        I.hot = -1;
        if (arquivo)
            SemIlha();
    };
    const PCWSTR oi = Tr(L"Vamos almoçar amanhã?", L"Lunch tomorrow?");
    const PCWSTR longo = Tr(L"Este é um texto de exemplo, inventado para ocupar mais de duas linhas do aviso e terminar em reticências sem passar da borda de baixo do cartão da ilha.",
                            L"This is an example message, made up to take more than two lines of the notice and end with an ellipsis without going past the bottom edge of the island card.");

    avisos(L"ilha_nota", {carta(1, ana, oi)});
    avisos(L"ilha_nota_mouse", {carta(1, ana, oi)}, 0);  // o mouse sobre o botão de dispensar
    avisos(L"ilha_nota_longa", {carta(1, Tr(L"Um assunto de exemplo comprido demais para caber numa linha só", L"An example subject far too long to fit on a single line"), longo)});
    avisos(L"ilha_nota_so_titulo", {carta(1, Tr(L"Cópia concluída", L"Copy finished"), L"")});
    avisos(L"ilha_nota_sem_identidade", {nota(1, L"", L"", Tr(L"Tarefa terminada", L"Task finished"), Tr(L"Um programa antigo de exemplo", L"An old example program"))});
    avisos(L"ilha_nota_direita_esquerda", {nota(1, L"Exemplo.Correio", L"بريد", L"صديق خيالي", L"هذه رسالة مثال طويلة بما يكفي لتأخذ سطرين في البطاقة، وهي مكتوبة من اليمين إلى اليسار.")});
    avisos(L"ilha_notas_um_app",
           {carta(1, ana, oi), carta(2, bia, Tr(L"Segue o arquivo de exemplo", L"Here is the example file")), carta(3, ana, Tr(L"Pode ser ao meio-dia", L"Noon works")),
            carta(4, bia, Tr(L"Obrigado!", L"Thank you!")), carta(5, ana, longo)});
    avisos(L"ilha_notas_varios_apps", {reuniao(1), carta(2, bia, oi), chuva(3), carta(4, ana, longo), nota(5, L"", L"", Tr(L"Tarefa terminada", L"Task finished"), L"")}, 3);
    S.hideContent = true;
    avisos(L"ilha_nota_escondida", {carta(1, ana, oi)});
    avisos(L"ilha_notas_escondidas", {carta(1, ana, oi), carta(2, bia, oi), carta(3, ana, oi)});
    avisos(L"ilha_notas_escondidas_apps", {reuniao(1), carta(2, bia, oi), carta(3, ana, oi), chuva(4)});
    S.hideContent = false;

    // As duas perguntas.
    S.notes = L"invite";
    S.invite = INVITE_NONE;
    ambiente::C().presente = true;
    g_inviteFrom = 0;
    NoteInvite();
    Fotografar(L"ilha_convite", {area});
    I.hot = 0;
    IslandUpdate(true);
    Fotografar(L"ilha_convite_mouse", {area});
    I.hot = -1;
    ambiente::C().presente = false;
    SemIlha();
    NoteDenied();
    Fotografar(L"ilha_sem_acesso", {area});
    SemIlha();

    // Um painel aberto fica por cima do cartão, sem se misturar.
    S.notes = L"on";
    avisos(nullptr, {reuniao(1), carta(2, bia, oi), chuva(3)});
    ToggleControl(PAGE_MAIN, B_CONTROL);
    ambiente::Esperar(30);
    Fotografar(L"ilha_notas_com_central", {area, Area(Q.p)});
    FecharTudo();
    g_notes = {};
    S.notes = L"invite";
    SemIlha();
}

////////////////////////////////////////////////////////////////////////////////
// Dock: prévias das janelas, arraste, arquivos soltos e número de notificações

inline HWND JanelaDe(PCWSTR app, const std::wstring& titulo) {
    HWND h = ambiente::JanelaDeExemplo(titulo.c_str());
    falso::S().deOutros.insert(h);
    g_resolved[h] = {4, ficticio::App_(app), GetTickCount64(), true};
    return h;
}

// O mouse sobre um ícone, já ampliado.
inline DockItem& Apontar(PCWSTR chave) {
    D.inside = false;
    D.mag = 0;
    DockLayout();
    ItemPtr it;
    for (auto& i : D.items)
        if (i->key == chave)
            it = i;
    D.inside = true;
    D.mag = 1;
    D.mouseX = it->x + it->w / 2;
    DockLayout();
    return *it;
}
inline void SairDoDock() {
    D.inside = false;
    D.mag = 0;
    D.mouseX = -10000;
    DockLayout();
}

inline void FotoPrevia(PCWSTR nome) {
    RECT r = g_peek.rc;
    InflateRect(&r, Px(24), Px(24));
    Fotografar(nome, {r, AreaDock()});
}

inline void NovidadesDoDock() {
    g_noteApps.clear();  // o que sobrou das notificações de exemplo
    BadgeApply();
    RefreshDock();
    std::vector<HWND> janelas = {
        JanelaDe(L"Exemplo.Navegador", Tr(L"Receitas de exemplo — Navegador", L"Sample recipes — Browser")),
        JanelaDe(L"Exemplo.Navegador", Tr(L"Uma página de exemplo com um título bem comprido, que não cabe no cartão",
                                          L"A sample page with a very long title that does not fit in the card")),
        JanelaDe(L"Exemplo.Navegador", Tr(L"Mapa de exemplo", L"Sample map")),
    };
    ShowWindow(janelas[0], SW_SHOWMINNOACTIVE);
    falso::S().tamanhoFonte[janelas[0]] = {160, 28};  // sem conteúdo guardado: fica o ícone
    RefreshDock();
    DockItem& nav = Apontar(L"exemplo.navegador");
    PeekShow(nav.key, nav.x + nav.w / 2);
    g_peek.hot = 1;
    PeekPaint();
    ambiente::Esperar(30);
    FotoPrevia(L"dock_previas");
    g_peek.onClose = true;
    PeekPaint();
    FotoPrevia(L"dock_previas_fechar");
    PeekClose();
    SairDoDock();

    for (int i = 0; i < 12; i++)
        janelas.push_back(JanelaDe(L"Exemplo.Notas", Tr(L"Anotação ", L"Note ") + std::to_wstring(i + 1)));
    RefreshDock();
    DockItem& notas = Apontar(L"exemplo.notas");
    PeekShow(notas.key, notas.x + notas.w / 2);
    ambiente::Esperar(30);
    FotoPrevia(L"dock_previas_muitas");
    PeekClose();
    SairDoDock();

    // Arrastando: o vão onde o ícone vai cair, e depois a saída do Dock.
    ItemPtr correio, musica;
    for (auto& i : D.items) {
        if (i->key == L"exemplo.correio")
            correio = i;
        if (i->key == L"exemplo.planilhas")
            musica = i;
    }
    const int meio = g_mon.bottom - (int)(DockMargin() + DockHeight() / 2);
    g_drag.item = correio;
    g_drag.from = {g_mon.left + (int)(correio->x + correio->w / 2), meio};
    D.inside = true;
    DockDragMove({g_mon.left + (int)(musica->x + musica->w * .7f), meio - Px(12)});
    ambiente::Esperar(30);
    Fotografar(L"dock_arrastando", {AreaDock()});
    DockDragMove({g_mon.left + (int)(musica->x + musica->w * .7f), g_mon.bottom - Px(240)});
    ambiente::Esperar(30);
    {
        RECT r = AreaDock();
        r.top = g_mon.bottom - Px(300);
        Fotografar(L"dock_remover", {r});
    }
    DockDragCancel();
    SairDoDock();

    // Arquivos por cima de um app e da Lixeira.
    WCHAR eu[MAX_PATH];
    GetModuleFileNameW(nullptr, eu, MAX_PATH);
    ficticio::App_(L"Exemplo.Texto")->target = eu;  // um programa que existe; nada é aberto
    for (auto [nome, chave] : {std::pair{L"dock_soltar_no_app", L"exemplo.texto"}, std::pair{L"dock_soltar_na_lixeira", L":trash"}}) {
        g_drop = {};
        g_drop.files = {L"C:\\Exemplo\\relatorio.txt"};
        DockItem& alvo = Apontar(chave);
        DropOver({g_mon.left + (int)(alvo.x + alvo.w / 2), meio}, DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK);
        RECT r = AreaDock();
        r.right += Px(60);  // o balão da Lixeira passa da borda do Dock
        Fotografar(nome, {r});
        g_drop = {};
        D.tipFor = -1;
        SairDoDock();
    }

    // O número de notificações: um, dois algarismos e mais de 99.
    uint32_t id = 0;
    for (auto [app, n] : {std::pair{L"exemplo.correio", 1}, std::pair{L"exemplo.musica", 12}, std::pair{L"exemplo.notas", 120}})
        for (int i = 0; i < n; i++)
            g_noteApps[++id] = app;
    BadgeApply();
    Fotografar(L"dock_numeros", {AreaDock()});
    Apontar(L"exemplo.musica");
    PaintTip();
    Fotografar(L"dock_numeros_ampliado", {AreaDock()});
    SairDoDock();
    g_noteApps.clear();
    BadgeApply();

    for (HWND h : janelas)
        DestroyWindow(h);
    g_resolved.clear();
    falso::S().deOutros.clear();
    falso::S().tamanhoFonte.clear();
    RefreshDock();
}

// Dois monitores com escalas diferentes, lado a lado: uma barra em cada um, um menu aberto na
// segunda e o Dock nela, como quando o mouse o leva para lá.
inline void DuasTelas() {
    FecharTudo();
    const LONG w = g_mon.right, h = g_mon.bottom;
    const float escala = g_scale > 1.2f ? 1.f : 1.5f;
    const RECT outra{w, 0, w + 1920, 1080};
    falso::S().outras = {{outra, escala, L"TELA2"}};
    falso::S().mouse = {w + 960, 540};
    g_dockScreen = L"TELA2";
    SendMessageW(g_ctl, WM_DISPLAYCHANGE, 32, MAKELPARAM(w, h));
    casos::Aguardar(5000, [] { return Bars().size() == 2 && D.at.name == L"TELA2"; });
    Barra(Tr(L"Navegador", L"Browser"));
    ambiente::Esperar(100);
    casos::NaBarra(*g_otherBars[0], B_LOGO, WM_LBUTTONDOWN);
    casos::Aguardar(2000, [] { return P.win.hwnd != nullptr; });
    ambiente::Esperar(30);

    compositor::Quadro q;
    q.tela = imagem::Imagem(outra.right, std::max(h, outra.bottom));
    const imagem::Imagem segundo = compositor::Fundo(1920, 1080, g_escuro);
    auto colar = [&](const imagem::Imagem& im, int x) {
        for (int y = 0; y < im.h; y++)
            memcpy(q.tela.em(x, y), im.em(0, y), (size_t)im.w * 4);
    };
    for (int y = 0; y < q.tela.h; y++)  // fora das telas
        for (int x = 0; x < q.tela.w; x++)
            *(UINT32*)q.tela.em(x, y) = 0xFF202020;
    colar(g_fundo, 0);
    colar(segundo, w);
    q.desfoque = 27 * g_scale;
    q.Janela(W1);
    q.Janela(W2);
    q.Janela(B.win);
    q.desfoque = 27 * escala;
    q.Janela(g_otherBars[0]->win);
    q.Janela(D.win);
    q.Janela(P.win, 8 * escala);
    for (int y = 0; y < q.tela.h; y++)  // a divisa
        for (int x = w - 2; x < w + 2; x++)
            *(UINT32*)q.tela.em(x, y) = 0xFF000000;
    imagem::Gravar(q.tela, g_saida + L"\\duas_telas.png");
    ClosePopup();
}

using casos::Conteudo;
using casos::LerFora;
using casos::Pasta;

// A prévia da barra de espaço: a janela é opaca, com cantos redondos, no meio da tela.
inline void FotoPrevia(PCWSTR nome, const std::wstring& arquivo, bool carregando = false) {
    if (getenv("MACUI_LOG"))
        fwprintf(stderr, L"  cena %s\n", nome);
    Win::LookWindow v;
    v.scale = g_scale;
    v.work = g_mon;
    v.waiting = carregando;
    if (carregando)
        v.c.name = PathFindFileNameW(arquivo.c_str());
    else
        v.c = LerFora(arquivo, 0, Win::LookRoom(g_mon, g_scale, Win::LookKindOf(arquivo)));
    const SIZE s = carregando ? SIZE{Px(440), Px(210)} : Win::LookSize(v.c, g_mon, g_scale);
    Win::Layer t(s.cx, s.cy);
    G->DrawOn(t.dc, s.cx, s.cy, g_scale, [&](Canvas& c) { Win::LookPaint(c, v, s.cx / g_scale, s.cy / g_scale); });
    GdiFlush();
    const int folga = Px(16), raio = Px(8);
    imagem::Imagem corte(s.cx + 2 * folga, s.cy + 2 * folga);
    const int x0 = (g_mon.right - s.cx) / 2 - folga, y0 = (g_mon.bottom - s.cy) / 2 - folga;
    for (int y = 0; y < corte.h; y++)
        memcpy(corte.em(0, y), g_fundo.em(x0, y0 + y), (size_t)corte.w * 4);
    for (int y = 0; y < s.cy; y++)
        for (int x = 0; x < s.cx; x++) {
            // Cantos como os que o Windows arredonda.
            const float dx = std::max({0.f, raio - x - .5f, x + .5f - (s.cx - raio)}), dy = std::max({0.f, raio - y - .5f, y + .5f - (s.cy - raio)});
            const float a = std::clamp(raio - std::hypot(dx, dy) + .5f, 0.f, 1.f);
            const UINT32 px = t.px[(size_t)y * s.cx + x];
            BYTE* p = corte.em(x + folga, y + folga);
            for (int i = 0; i < 3; i++)
                p[i] = (BYTE)(((px >> (8 * i)) & 255) * a + p[i] * (1 - a) + .5f);
        }
    imagem::Gravar(corte, g_saida + L"\\" + nome + L".png");
}

inline void Previas() {
    Pasta p;
    auto figura = p.Arquivo(Tr(L"Férias na serra.png", L"Holiday in the hills.png"), 0);
    imagem::Gravar(ficticio::Paisagem(2400, 1600), figura);
    FotoPrevia(L"previa_imagem", figura);
    FotoPrevia(L"previa_carregando", figura, true);
    const std::string texto = g_portuguese ? "Lista para a viagem\r\n\r\n[x] Reservar a pousada\r\n[x] Revisar o carro\r\n[ ] Separar as roupas de frio\r\n"
                                 "[ ] Baixar os mapas\r\n\r\nSaída: sexta-feira, às 7h.\r\nCafé no caminho, na primeira cidade.\r\n"
                                             : "Packing list\r\n\r\n[x] Book the inn\r\n[x] Check the car\r\n[ ] Pack warm clothes\r\n"
                                 "[ ] Download the maps\r\n\r\nLeaving: Friday, 7 am.\r\nBreakfast on the way, in the first town.\r\n";
    FotoPrevia(L"previa_texto", Conteudo(p, Tr(L"Viagem.txt", L"Trip.txt"), texto));
    FotoPrevia(L"previa_pdf", Conteudo(p, Tr(L"Roteiro.pdf", L"Itinerary.pdf"), ficticio::Pdf({"Roteiro da viagem", "Segundo dia"})));
    FotoPrevia(L"previa_sem_previa", Conteudo(p, Tr(L"Relatório.pdf", L"Report.pdf"), "%PDF-1.4\nlixo"));
}

// A barra única do Explorador, com os botões da janela em cada um dos lados.
inline void Explorador() {
    if (!falso::Portugues())
        return;
    HWND janela = ambiente::JanelaDeExemplo(L"Documentos");
    Win::LoadSettings();
    for (bool esquerda : {false, true}) {
        Win::g_set.left = esquerda;
        Win::Finder f;
        f.top = janela;
        f.title = L"Documentos";
        f.info = L"12 itens";
        f.view = Win::FA_ICONS;
        f.back = true;
        f.side = (int)(180 * Win::FinderScale(f));
        const SIZE s{Px(860), Px(Win::kBarH)};
        Win::Layer t(s.cx, s.cy);
        G->DrawOn(t.dc, s.cx, s.cy, g_scale, [&](Canvas& c) { Win::DrawFinder(f, c, s.cx / g_scale, s.cy / g_scale); });
        GdiFlush();
        imagem::Imagem barra(s.cx, s.cy);
        memcpy(barra.em(0, 0), t.px, (size_t)s.cx * s.cy * 4);
        imagem::Gravar(barra, g_saida + (esquerda ? L"\\explorador_botoes_esquerda.png" : L"\\explorador.png"));
    }
    Win::g_set.left = false;
    DestroyWindow(janela);
}

// Alto contraste: as telas principais com um tema do Windows ("Deserto" no claro, "Aquático"
// no escuro), que entra e sai com o MacUI aberto.
inline void AltoContraste(HWND app) {
    Y = ficticio::Sistema();
    const auto avisos = S.notes;  // as cenas da ilha mexem nela
    auto tema = [](bool ligado) {
        falso::DefinirContraste(ligado, g_escuro);
        SendMessageW(g_ctl, WM_SETTINGCHANGE, SPI_SETHIGHCONTRAST, 0);
        ambiente::Esperar(30);
    };
    tema(true);
    g_fg = app;
    Barra(Tr(L"Navegador", L"Browser"));
    PaintWidgets();
    DockLayout();
    Fotografar(L"contraste_area_de_trabalho");

    uint32_t id = 0;
    for (int i = 0; i < 3; i++)
        g_noteApps[++id] = L"exemplo.correio";
    BadgeApply();
    Apontar(L"exemplo.correio");
    PaintTip();
    Fotografar(L"contraste_dock", {AreaDock()});
    SairDoDock();
    g_noteApps.clear();
    BadgeApply();

    {
        HWND outra = JanelaDe(L"Exemplo.Navegador", Tr(L"Receitas de exemplo — Navegador", L"Sample recipes — Browser"));
        HWND mais = JanelaDe(L"Exemplo.Navegador", Tr(L"Mapa de exemplo", L"Sample map"));
        RefreshDock();
        DockItem& nav = Apontar(L"exemplo.navegador");
        PeekShow(nav.key, nav.x + nav.w / 2);
        g_peek.hot = 0;
        g_peek.onClose = true;
        PeekPaint();
        ambiente::Esperar(30);
        FotoPrevia(L"contraste_dock_previas");
        PeekClose();
        SairDoDock();
        DestroyWindow(outra);
        DestroyWindow(mais);
        g_resolved.clear();
        falso::S().deOutros.clear();
        RefreshDock();
    }

    OpenBarMenu(B_LOGO);
    P.hot = 0;
    PaintPopup();
    Fotografar(L"contraste_menu", {Canto(), AreaMenu()});
    FecharTudo();

    ToggleStart(false);
    N.pins = ficticio::Fixados();
    N.recent = ficticio::Recentes();
    SizeStart();
    N.sel = 1;
    PintarIniciar();
    Fotografar(L"contraste_iniciar", {Area(N.p)});
    FecharTudo();
    ToggleStart(true);
    N.q.Set(L"ca");
    Search();
    ambiente::Esperar(250);
    N.files = ficticio::Arquivos();
    N.q.anchor = 0;  // o texto selecionado
    SizeSpot();
    PintarIniciar();
    Fotografar(L"contraste_busca", {Area(N.p)});
    FecharTudo();

    {
        ToggleControl(PAGE_MAIN, B_CONTROL);
        Q.p.mx = 60;  // o mouse sobre a primeira linha
        Q.p.my = 40;
        Q.p.Paint();
        ambiente::Esperar(30);
        Fotografar(L"contraste_central", {Area(Q.p), {Q.p.x, 0, Q.p.x + 1, 1}});
        Q.p.mx = Q.p.my = -1;
        FecharTudo();
    }
    {
        ToggleControl(PAGE_WIFI, B_NET);
        AskKey(Y.nets[3]);
        for (PCWSTR c = L"exemplo1234"; *c; c++)
            SendMessageW(Q.p.win.hwnd, WM_CHAR, *c, 0);
        g_key.blink = true;
        Q.p.Paint();
        ambiente::Esperar(30);
        Fotografar(L"contraste_wifi_senha", {Area(Q.p), {Q.p.x, 0, Q.p.x + 1, 1}});
        g_key.key.Clear();
        FecharTudo();
    }
    Central(L"contraste_wifi", PAGE_WIFI, B_NET);
    Central(L"contraste_som", PAGE_SOUND, B_VOLUME);
    Central(L"contraste_bateria", PAGE_BATTERY, B_BATTERY);
    Central(L"contraste_calendario", PAGE_CALENDAR, B_CLOCK);
    Previsao(L"contraste_previsao");

    ShowOsd();
    Fotografar(L"contraste_volume", {Area(g_osd), {Area(g_osd).left, 0, Area(g_osd).left + 1, 1}});
    FecharTudo();
    ConfirmPower(false);
    ambiente::Esperar(30);
    Fotografar(L"contraste_alerta", {Area(g_alert)});
    FecharTudo();
    OpenAbout();
    A.rows = {{Tr(L"Processador:", L"Processor:"), L"Exemplo 8 núcleos"},
              {Tr(L"Memória:", L"Memory:"), L"16 GB RAM"},
              {Tr(L"Gráficos:", L"Graphics:"), L"Vídeo de exemplo"},
              {Tr(L"Armazenamento:", L"Storage:"), Tr(L"SSD de 512 GB", L"512 GB SSD")}};
    A.active = true;
    PaintAbout();
    ambiente::Esperar(30);
    {
        int w = Px(kAboutW), h = Px(kAboutH), x = (g_mon.right - w) / 2, y = (int)((g_mon.bottom - h) * .4f);
        Fotografar(L"contraste_sobre", {{x - Px(20), y - Px(20), x + w + Px(20), y + h + Px(20)}});
    }
    FecharTudo();

    {
        RECT area{g_mon.right / 2 - Px(230), 0, g_mon.right / 2 + Px(230), Px(250)};
        SemIlha();
        Faixa(Tr(L"Canção de Exemplo", L"Example Song"), Tr(L"Banda Fictícia", L"Fictional Band"));
        Fotografar(L"contraste_ilha_compacta", {area});
        g_island.Expand(true, GetTickCount64());
        IslandUpdate(true);
        I.hot = 1;
        IslandUpdate(true);
        Fotografar(L"contraste_ilha_expandida", {area});
        I.hot = -1;
        SemIlha();
        S.notes = L"on";
        g_notes = {};
        g_notes.baseline = false;
        NoteList l;
        l.access = NoteList::Allowed;
        auto nota = [](uint32_t id_, const wchar_t* de, const wchar_t* texto) {
            NoteItem n;
            n.id = id_;
            n.aumid = L"Exemplo.Correio";
            n.app = Tr(L"Correio", L"Mail");
            n.title = de;
            n.text = texto;
            return n;
        };
        l.items = {nota(1, L"Ana Exemplo", Tr(L"Vamos almoçar amanhã?", L"Lunch tomorrow?")),
                   nota(2, L"Bia Exemplo", Tr(L"Segue o arquivo de exemplo", L"Here is the example file")),
                   nota(3, L"Ana Exemplo", Tr(L"Pode ser ao meio-dia", L"Noon works"))};
        NotesArrived(l, g_noteTurn);
        I.hot = 1;  // o mouse sobre a primeira linha
        IslandUpdate(true);
        Fotografar(L"contraste_ilha_notas", {area});
        I.hot = -1;
        g_notes = {};
        SemIlha();
        S.notes = L"invite";
        S.invite = INVITE_NONE;
        ambiente::C().presente = true;
        g_inviteFrom = 0;
        NoteInvite();
        Fotografar(L"contraste_ilha_pergunta", {area});
        ambiente::C().presente = false;
        SemIlha();
        NoticeRules r;
        r.Power(30, false, 0);
        r.Power(20, false, 10000);
        if (!r.out.empty()) {
            g_island.Publish(std::move(r.out.back()), GetTickCount64());
            IslandUpdate(true);
            Fotografar(L"contraste_ilha_aviso", {area});
        }
        SemIlha();
    }
    {
        Pasta p;
        FotoPrevia(L"contraste_previa_arquivo", Conteudo(p, Tr(L"Viagem.txt", L"Trip.txt"), "Lista para a viagem\r\n\r\n[x] Reservar a pousada\r\n[ ] Baixar os mapas\r\n"));
    }

    // Nada fica para as cenas seguintes.
    S.notes = avisos;
    g_noteApps.clear();
    BadgeApply();
    g_fg = nullptr;
    tema(false);
    Barra(Tr(L"Navegador", L"Browser"));
    PaintWidgets();
    DockLayout();
    Fotografar(L"contraste_desligado");  // de volta ao normal, sem reiniciar
}

inline void Todas() {
    Y = ficticio::Sistema();
    HWND app = ambiente::JanelaDeExemplo(Tr(L"Planilha de exemplo", L"Example sheet"));
    Barra(Tr(L"Navegador", L"Browser"));
    for (auto& i : D.items)
        if (i->key == L"exemplo.navegador" || i->key == L"exemplo.planilhas" || i->key == L"microsoft.windows.explorer")
            i->windows = {app};
    DockLayout();
    Fotografar(L"area_de_trabalho");

    Barra(std::wstring(Tr(L"Gerenciador de Biblioteca de Fotos e Vídeos", L"Photo and Video Library Manager")).substr(0, 31) + L"…");
    Fotografar(L"barra_nome_longo", {{g_mon.left, g_mon.top, g_mon.left + Px(720), g_mon.top + Px((float)S.barHeight)}});
    Barra(Tr(L"Navegador", L"Browser"));

    D.inside = true;
    D.mag = 1;
    D.mouseX = D.items[3]->x + D.items[3]->w * .6f;
    DockLayout();
    PaintTip();
    Fotografar(L"dock_ampliado", {AreaDock()});
    D.inside = false;
    D.mag = 0;
    DockLayout();

    D.hot = 2;
    DockMenu(D.items[2]);
    ambiente::Esperar(30);
    Fotografar(L"dock_menu", {AreaMenu(), AreaDock()});
    FecharTudo();

    ToggleStart(false);
    N.pins = ficticio::Fixados();
    N.recent = ficticio::Recentes();
    SizeStart();
    PintarIniciar();
    Fotografar(L"iniciar");

    PowerMenu(N.p.w - 40, N.p.h - 52);
    Fotografar(L"iniciar_energia", {AreaMenu(70)});
    ClosePopup();

    falso::S().mouse = {N.p.x + Px(190), N.p.y + Px(N.p.h - 110)};  // sobre o primeiro arquivo recente
    FileMenu(Tr(L"C:\\Exemplo\\Relatório final.docx", L"C:\\Exemplo\\Final report.docx"), L"");
    Fotografar(L"iniciar_menu_recente", {AreaMenu(70)});
    ClosePopup();

    N.all = true;
    PintarIniciar();
    Fotografar(L"iniciar_todos", {Area(N.p)});
    N.all = false;

    N.q.Set(L"ca");
    Search();
    ambiente::Esperar(250);  // a busca de arquivos termina vazia antes dos de exemplo
    N.files = ficticio::Arquivos();
    PintarIniciar();
    Fotografar(L"iniciar_busca", {Area(N.p)});
    FecharTudo();

    ToggleStart(true);
    PintarIniciar();
    Fotografar(L"busca", {Area(N.p)});
    N.q.Set(L"ca");
    Search();
    ambiente::Esperar(250);
    N.files = ficticio::Arquivos();
    SizeSpot();
    PintarIniciar();
    Fotografar(L"busca_resultados", {Area(N.p)});
    FecharTudo();

    Busca(L"busca_conta", falso::Espanhol() ? L"1.250,5 x 4" : Tr(L"1.250,5 x 4", L"1,250.5 x 4"));
    Busca(L"busca_conversao", falso::Espanhol() ? L"10 km en millas" : Tr(L"10 km em milhas", L"10 km in miles"));
    Busca(L"busca_erro_digitacao", Tr(L"navegadr", L"browsr"));
    Busca(L"busca_sigla", Tr(L"gbfv", L"pvlm"));

    ToggleStart(false);
    N.pins = ficticio::Fixados();
    N.recent = ficticio::Recentes();
    SizeStart();
    N.q.Set(L"(2+3)*4");
    Search();
    ambiente::Esperar(250);
    PintarIniciar();
    Fotografar(L"iniciar_busca_conta", {Area(N.p)});
    FecharTudo();

    Central(L"central", PAGE_MAIN, B_CONTROL);
    Central(L"central_wifi", PAGE_WIFI, B_NET);
    {  // a senha de uma rede nova: sendo digitada e recusada
        ToggleControl(PAGE_WIFI, B_NET);
        AskKey(Y.nets[3]);
        auto foto = [](PCWSTR nome) {
            g_key.blink = true;
            Q.p.Paint();
            ambiente::Esperar(30);
            Fotografar(nome, {Area(Q.p), {Q.p.x, 0, Q.p.x + 1, 1}});
        };
        for (PCWSTR c = L"exemplo1234"; *c; c++)
            SendMessageW(Q.p.win.hwnd, WM_CHAR, *c, 0);
        foto(L"central_wifi_senha");
        g_key.key.Clear();
        g_key.state = KeyAsk::REFUSED;
        foto(L"central_wifi_senha_errada");
        FecharTudo();
    }
    Central(L"central_bluetooth", PAGE_BLUETOOTH, B_BT);
    Central(L"central_som", PAGE_SOUND, B_VOLUME);
    {  // mais apps do que cabem: a lista rola
        const auto poucos = Y.apps;
        for (auto* nome : {L"Exemplo.Videos", L"Exemplo.Mensagens", L"Exemplo.Gravador"})
            Y.apps.push_back({nome, L"", .65f, false});
        Central(L"central_som_muitos_apps", PAGE_SOUND, B_VOLUME);
        Y.apps = poucos;
    }
    Central(L"central_bateria", PAGE_BATTERY, B_BATTERY);
    Central(L"calendario", PAGE_CALENDAR, B_CLOCK);
    Central(L"calendario_fevereiro", PAGE_CALENDAR, B_CLOCK, 2);

    // Onde a semana começa na segunda: no painel e no widget.
    falso::S().regiao = L"de-DE";
    Central(L"calendario_segunda", PAGE_CALENDAR, B_CLOCK);
    PaintWidgets();
    Fotografar(L"widgets_segunda", {AreaDe(W1), AreaDe(W2)});
    falso::S().regiao.clear();

    Previsao(L"previsao");
    falso::S().pais = L"US";
    Previsao(L"previsao_fahrenheit");
    falso::S().pais.clear();
    {
        std::lock_guard l(g_weatherLock);
        g_weather = {};
    }
    Previsao(L"previsao_sem_dados");
    ficticio::Clima();
    PaintWidgets();

    // Ligado, mas os aparelhos ainda não chegaram.
    std::vector<BtDevice> aparelhos;
    aparelhos.swap(Y.devices);
    Central(L"central_bluetooth_buscando", PAGE_BLUETOOTH, B_BT);
    aparelhos.swap(Y.devices);

    Y.wifiOn = Y.btOn = Y.media = Y.quiet = false;
    Y.ssid.clear();
    Y.bright = -1;
    B.muted = true;
    B.bt = false;
    B.net = 0;
    PaintBar();
    Central(L"central_desligada", PAGE_MAIN, B_CONTROL);
    Y = ficticio::Sistema();
    {  // a cor de destaque do Windows no lugar do azul: uma escura, uma clara e o alerta
        falso::Definir("accentColor", "windows");
        auto cor = [](DWORD abgr) {
            falso::RegistrarDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", abgr);
            LoadSettings();
        };
        cor(0xFF8C00E3);  // rosa
        Central(L"destaque_central", PAGE_MAIN, B_CONTROL);
        cor(0xFF00B9FF);  // amarelo, que escurece para o branco aparecer
        Central(L"destaque_som", PAGE_SOUND, B_VOLUME);
        cor(0xFF3E8910);  // verde
        Central(L"destaque_calendario", PAGE_CALENDAR, B_CLOCK);
        ConfirmPower(false);
        ambiente::Esperar(30);
        Fotografar(L"destaque_alerta", {Area(g_alert)});
        FecharTudo();
        falso::Definir("accentColor", "blue");
        LoadSettings();
    }
    B.muted = false;
    B.bt = true;
    B.net = 1;
    PaintBar();

    ShowOsd();
    Fotografar(L"volume", {Area(g_osd), {Area(g_osd).left, 0, Area(g_osd).left + 1, 1}});
    B.muted = true;
    ShowOsd();
    Fotografar(L"volume_mudo", {Area(g_osd)});
    B.muted = false;
    g_brightShown = 70;
    ShowOsd(true);
    Fotografar(L"brilho", {Area(g_osd)});
    FecharTudo();

    ConfirmPower(false);
    ambiente::Esperar(30);
    Fotografar(L"alerta_desligar", {Area(g_alert)});
    FecharTudo();

    falso::Definir("aboutModel", "Computador de Exemplo");
    falso::Definir("aboutVersion", "Windows 11");
    LoadSettings();
    OpenAbout();
    // Processador, gráficos e disco viriam do computador.
    A.rows = {{Tr(L"Processador:", L"Processor:"), L"Exemplo 8 núcleos"},
              {Tr(L"Memória:", L"Memory:"), L"16 GB RAM"},
              {Tr(L"Gráficos:", L"Graphics:"), L"Vídeo de exemplo"},
              {Tr(L"Armazenamento:", L"Storage:"), Tr(L"SSD de 512 GB", L"512 GB SSD")}};
    A.active = true;
    PaintAbout();
    ambiente::Esperar(30);
    int w = Px(kAboutW), h = Px(kAboutH), x = (g_mon.right - w) / 2, y = (int)((g_mon.bottom - h) * .4f);
    Fotografar(L"sobre", {{x - Px(20), y - Px(20), x + w + Px(20), y + h + Px(20)}});
    FecharTudo();

    OpenBarMenu(B_LOGO);
    Fotografar(L"menu_logo", {Canto(), AreaMenu()});
    ClosePopup();
    falso::Guardados()[L"updateLatest"] = L"99.0";
    OpenBarMenu(B_LOGO);
    Fotografar(L"menu_logo_versao_nova", {Canto(), AreaMenu()});
    falso::Guardados().erase(L"updateLatest");
    FecharTudo();

    g_fg = app;
    OpenBarMenu(B_FILE);
    Fotografar(L"menu_arquivo", {Canto(), AreaMenu()});
    FecharTudo();
    g_fg = nullptr;
    DestroyWindow(app);
    Barra(Tr(L"Navegador", L"Browser"));
    Ilha();
    Notificacoes();
    NovidadesDoDock();
    Previas();
    Explorador();
    if (falso::Portugues()) {  // as cenas de contraste, só em português
        HWND janela = ambiente::JanelaDeExemplo(Tr(L"Planilha de exemplo", L"Example sheet"));
        AltoContraste(janela);
        DestroyWindow(janela);
    }
    DuasTelas();  // por último: muda os monitores
}

// `tela`: "1366x768@96"
inline int Rodar(const wchar_t* mod, const wchar_t* saida, const wchar_t* tela, bool escuro) {
    int w = 0, h = 0, dpi = 0;
    if (swscanf(tela, L"%dx%d@%d", &w, &h, &dpi) != 3)
        return 2;
    g_saida = saida;
    g_escuro = escuro;
    falso::S().tela = {0, 0, w, h};
    falso::S().escala = dpi / 96.f;
    falso::DefinirModoEscuro(escuro);
    g_fundo = compositor::Fundo(w, h, escuro);
    try {
        ambiente::CriarInterface(mod);
        Todas();
        DestroyUi();
    } catch (const winrt::hresult_error& e) {
        fprintf(stderr, "  exceção %08lx ao gerar as cenas\n", (unsigned long)e.code().value);
        return 1;
    }
    return 0;
}

}  // namespace cenas
