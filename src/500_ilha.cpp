////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: janelas, forma e conteúdo
//
// São duas janelas, como no Dock: uma que só desenha, sem receber o mouse, e outra do
// tamanho da cápsula, para os cliques; assim a área em volta não rouba cliques dos apps. A
// forma muda por molas do compositor, que acompanham a taxa da tela. O conteúdo de cada
// estado é desenhado já no tamanho final, em uma camada própria, que aparece e some por
// transparência: o texto nunca é esticado.

constexpr float kIslandIdle = 96, kIslandEvent = 292, kIslandCard = 348, kIslandCardH = 136;
constexpr float kNoteTall = 200;  // o maior cartão de notificações, em DIP
constexpr float kIslandTop = 3;  // o mesmo respiro dos itens da barra
constexpr int kBars = 5;         // barras da onda

// Mola do compositor com amortecimento menor que 1. Segue w0 = 1/período e aparece na tela
// cerca de 13,5 ms depois do comando (medido). Saber onde ela está e a que velocidade é o
// que permite trocar o destino no meio do movimento sem tranco.
constexpr double kSpringPeriod = .06, kSpringLag = 13.5;

struct Spring {
    float from = 0, to = 0, v0 = 0, damping = .8f;
    double start = 0;  // ms; 0: parada em `to`

    void At(double ms, float& x, float& v) const {
        x = to;
        v = 0;
        double t = (ms - start - kSpringLag) / 1000;
        if (start <= 0 || t > 2)
            return;
        t = std::max(t, 0.);
        double w0 = 1 / kSpringPeriod, z = damping, wd = w0 * sqrt(1 - z * z);
        double a = from - to, b = (v0 + z * w0 * a) / wd, e = exp(-z * w0 * t), co = cos(wd * t), se = sin(wd * t);
        x = (float)(to + e * (a * co + b * se));
        v = (float)(e * (-z * w0 * (a * co + b * se) - a * wd * se + b * wd * co));
    }
};

struct IslandLayer {
    wuc::SpriteVisual vis{nullptr};
    Surface surf;
    wuc::SpriteVisual bars[kBars]{nullptr, nullptr, nullptr, nullptr, nullptr};
    bool hasBars = false;
    bool secret = false;  // desenhou o conteúdo de uma notificação
    Rect rect{};  // onde está, em pixels da janela
};

struct Isle {
    HWND win{}, input{};
    wucd::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr}, body{nullptr};
    wuc::ShapeVisual back{nullptr};
    wuc::CompositionRoundedRectangleGeometry geo{nullptr};
    wuc::CompositionSpriteShape shape{nullptr};
    wuc::CompositionPropertySet anim{nullptr};  // o tamanho animado; o resto sai dele
    IslandLayer layers[2];
    int front = 0, waving = -1;
    std::wstring key;  // o que está na camada da frente
    IslandView view = IslandView::Hidden;
    D2D1_SIZE_F size{};  // o tamanho pedido à mola
    Spring w, h;
    int W = 0, H = 0, top = 0;  // janela e topo da cápsula, em pixels
    POINT pos{};                // canto da janela na tela
    RECT hit{};                 // área da janela do mouse, em pixels da tela
    std::vector<Region> regs;   // áreas clicáveis, em DIP dentro do conteúdo
    int hot = -1;
    bool dragging = false;
} I;

// A música mostrada. Sobrevive à recriação da interface.
struct IslandTrack {
    std::wstring title, artist, source;
    std::shared_ptr<IconImage> art;
    D2D1_COLOR_F tint{1, 1, 1, .9f};
} g_track;

std::mutex g_islandLock;
std::optional<SysState> g_islandRead;
std::atomic<bool> g_islandAsked;

// Lê a mídia na fila dela e, antes, revê os avisos: a sessão atual pode ser outra.
static void IslandMediaRefresh() {
    if (!IslandOn() || g_islandAsked.exchange(true))
        return;
    Job(LANE_MEDIA, [] {
        g_islandAsked = false;
        SysState s;
        try {
            g_calls.watchMedia(true);
            g_calls.read[PART_MEDIA](s);
        } catch (const winrt::hresult_canceled&) {
            return;
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Mídia da ilha: %08X", (int)e.code());  // nunca o título
        }
        {
            std::lock_guard l(g_islandLock);
            g_islandRead = std::move(s);
        }
        PostMessageW(g_ctl, WM_APP_ISLAND, 0, 0);
    });
}

// Cor da onda: a mais viva da capa, clareada para se ver sobre o preto.
static D2D1_COLOR_F ArtTint(const IconImage* im) {
    double r = 0, g = 0, b = 0, n = 0;
    if (im)
        for (size_t i = 0; i < im->px.size(); i += 7) {
            UINT32 p = im->px[i];
            int R = p >> 16 & 255, G_ = p >> 8 & 255, B_ = p & 255;
            int most = std::max({R, G_, B_}), chroma = most - std::min({R, G_, B_});
            double k = chroma > 40 ? (double)chroma * chroma : 0;
            r += R * k;
            g += G_ * k;
            b += B_ * k;
            n += k;
        }
    if (n <= 0)
        return C(0xFFFFFF, .9f);
    double most = std::max({r, g, b}) / n;
    float k = (float)(1 / std::max(most, 1.)), white = .28f;
    return {(float)(r / n) * k * (1 - white) + white, (float)(g / n) * k * (1 - white) + white, (float)(b / n) * k * (1 - white) + white, 1};
}

static std::wstring SingleLine(std::wstring s) {
    if (s.size() > 200)
        s.resize(200);
    for (auto& ch : s)
        if (ch < 32)
            ch = L' ';
    return s;
}

// Uma leitura chegou: guarda a faixa e diz à fila o que está acontecendo.
static void IslandMedia(SysState& s) {
    bool has = s.media || (s.session && s.playing);
    if (has) {
        g_track.title = SingleLine(s.title);
        g_track.artist = SingleLine(s.artist);
        if (g_track.title.empty()) {  // sem título, vale o nome do app
            AppPtr a = s.source.empty() ? nullptr : FindAumid(s.source);
            g_track.title = a ? a->name : Tr(L"Mídia em reprodução", L"Now Playing");
        }
        g_track.source = s.source;
        if (g_track.art != s.art)
            g_track.tint = ArtTint(s.art.get());
        g_track.art = s.art;
    }
    g_island.Media(has, has && s.playing, GetTickCount64());
}

// Texto na direção dele: um título em árabe ou hebraico começa pela direita, mas continua
// alinhado à esquerda como o resto.
static void IslandText(Canvas& c, const std::wstring& s, Rect r, float size, D2D1_COLOR_F col, int weight, bool wrap = false) {
    bool rtl = false;
    for (WCHAR ch : s) {
        WORD type = 0;
        GetStringTypeW(CT_CTYPE2, &ch, 1, &type);
        if (type == C2_LEFTTORIGHT || type == C2_RIGHTTOLEFT) {
            rtl = type == C2_RIGHTTOLEFT;
            break;
        }
    }
    com_ptr<IDWriteTextLayout> l;
    if ((!rtl && !wrap) || FAILED(G->dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), G->Format(size, weight, false), r.right - r.left, r.bottom - r.top, l.put())))
        return c.Text(s, r, size, col, weight);
    if (rtl)
        l->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
    l->SetTextAlignment(rtl ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);  // à esquerda nos dois sentidos
    l->SetParagraphAlignment(wrap ? DWRITE_PARAGRAPH_ALIGNMENT_NEAR : DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    if (wrap)  // o que não couber na última linha termina em reticências
        l->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    c.dc->DrawTextLayout({r.left, r.top}, l.get(), c.Brush(col).get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

// A ilha é preta, e o que vai nela é branco em vários tons. Com um tema de contraste ela é da
// cor de fundo do sistema: os textos passam à cor do texto, e os blocos, a contornos.
static D2D1_COLOR_F Lit(float a) { return Ink(C(0xFFFFFF, a)); }

static void IslandArt(Canvas& c, Rect r, float radius) {
    if (g_track.art) {
        c.Clip(r, radius, [&] { DrawBitmap(c, *g_track.art, r, true); });
        return;
    }
    c.Plate(r, radius, C(0xFFFFFF, .14f));
    c.Icon(L"\uE8D6", r, (r.right - r.left) * .5f, Lit(.8f));
}

// Onde a onda fica em cada estado, em DIP dentro do conteúdo.
static Rect IslandWaveArea(IslandView v, D2D1_SIZE_F size) {
    float w = kBars * 2.4f + (kBars - 1) * 1.8f;
    if (v == IslandView::Card)
        return {size.width - 20 - w, 24, size.width - 20, 40};
    float h = std::min(14.f, size.height - 10);
    return {size.width - 11 - w, (size.height - h) / 2, size.width - 11, (size.height + h) / 2};
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o cartão das notificações e as perguntas

struct NoteText {
    std::wstring head, title, text;
    ~NoteText() {
        Wipe(title);
        Wipe(text);
    }
};

static std::wstring NoteCount(int n) { return std::to_wstring(n) + Tr(L" notificações", L" notifications"); }

static bool NoteBare(const NoteCard& c) { return c.title.empty() && c.text.empty(); }

// O que o cartão escreve. Sem o conteúdo (escondido pela opção), sobra o app.
static std::wstring NoteName(const NoteCard& c) { return c.app.empty() ? std::wstring(Tr(L"Notificação", L"Notification")) : c.app; }

static NoteText NoteWords(const NoteCard& c, int same) {
    if (NoteBare(c))
        return {L"", NoteName(c), same > 1 ? NoteCount(same) : std::wstring(Tr(L"Nova notificação", L"New notification"))};
    return {NoteName(c), c.title.empty() ? c.text : c.title, c.title.empty() ? L"" : c.text};
}

// Uma notificação só, ou várias de um app com o conteúdo escondido: linhas iguais não dizem nada.
static bool NoteAlone(const NoteCards& cards) {
    return cards.size() == 1 || (OneApp(cards) && std::all_of(cards.begin(), cards.end(), [](auto& c) { return NoteBare(*c); }));
}

static D2D1_SIZE_F NoteSize(const IslandEvent& e) {
    if (NoteAlone(e.cards)) {
        NoteText w = NoteWords(*e.cards.front(), (int)e.cards.size());
        if (w.head.empty())
            return {kIslandCard, 64};
        int lines = w.text.empty() ? 0 : TextWidth(w.text, 12.5f) > kIslandCard - 76 ? 2 : 1;
        return {kIslandCard, lines ? 56.f + lines * 17 : 64};
    }
    auto rows = NoteRows(e.cards);
    return {kIslandCard, 34.f + rows.size() * 42 + (NoteMore(e.cards, rows) ? 28 : 8)};
}

static float PromptTextHeight(const std::wstring& s) {
    return Canvas{nullptr}.Wrap(s, {0, 0, kIslandCard - 36, 100}, 12.5f, {}, 400, false);
}

static D2D1_SIZE_F PromptSize(const IslandEvent& e) { return {kIslandCard, std::min(kNoteTall, ceilf(PromptTextHeight(e.text)) + 98)}; }

static void NoteOpen(uint32_t id);
static void IslandOpenPlayer();
static void NoteDismiss(uint32_t id);
static void NoteCenter();

static void NoteIcon(Canvas& c, const NoteCard& n, Rect r) {
    if (n.entry)
        if (auto& icon = n.entry->small ? n.entry->small : n.entry->icon) {
            DrawBitmap(c, *icon, r);
            return;
        }
    float x = (r.left + r.right) / 2, y = (r.top + r.bottom) / 2, radius = (r.right - r.left) / 2;
    c.Disc(x, y, radius, C(0xFFFFFF, .14f));
    c.Icon(L"\uEA8F", r, radius, Lit(.92f));
}

// O botão de dispensar. Vem antes da área que abre o app, para vencer no clique.
static void NoteClose(Canvas& c, float x, float y, uint32_t id) {
    bool hot = I.hot == (int)I.regs.size();
    c.Disc(x, y, 10, C(0xFFFFFF, hot ? .30f : .12f), hot);
    c.Icon(L"\uE711", {x - 10, y - 10, x + 10, y + 10}, 9, hot && g_hc.on ? OnAccent() : Lit(hot ? .96f : .70f));
    I.regs.push_back({{x - 12, y - 12, x + 12, y + 12}, [id] { NoteDismiss(id); }, {}, {}});
}

static void DrawNotes(Canvas& c, const IslandEvent& e, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height;
    const D2D1_COLOR_F white = Lit(.96f), soft = Lit(.62f);
    if (NoteAlone(e.cards)) {
        const NoteCard& n = *e.cards.front();
        NoteText w = NoteWords(n, (int)e.cards.size());
        NoteIcon(c, n, {14, 14, 50, 50});
        if (w.head.empty()) {
            IslandText(c, w.title, {62, 12, W - 40, 33}, 13.5f, white, 600);
            IslandText(c, w.text, {62, 33, W - 16, 52}, 12.5f, soft, 400);
        } else if (w.text.empty()) {
            IslandText(c, w.head, {62, 11, W - 40, 29}, 11.5f, soft, 600);
            IslandText(c, w.title, {62, 31, W - 16, 52}, 13.5f, white, 600);
        } else {
            IslandText(c, w.head, {62, 8, W - 40, 26}, 11.5f, soft, 600);
            IslandText(c, w.title, {62, 26, W - 16, 46}, 13.5f, white, 600);
            IslandText(c, w.text, {62, 47, W - 14, H - 6}, 12.5f, Lit(.74f), 400, true);
        }
        NoteClose(c, W - 22, 20, n.id);
        I.regs.push_back({{0, 0, W, H}, [id = n.id] { NoteOpen(id); }, {}, {}});
        return;
    }
    const bool one = OneApp(e.cards);
    auto rows = NoteRows(e.cards);
    const std::wstring& app = e.cards.front()->app;
    IslandText(c, (one && !app.empty() ? app + L"  ·  " : std::wstring()) + NoteCount((int)e.cards.size()), {17, 9, W - 16, 29}, 12, soft, 600);
    float y = 34;
    for (auto& r : rows) {
        NoteText w = NoteWords(*r.card, r.same);
        // O botão de dispensar e a linha, nesta ordem.
        if (I.hot == (int)I.regs.size() || I.hot == (int)I.regs.size() + 1)
            c.Plate({8, y, W - 8, y + 40}, 12, C(0xFFFFFF, .10f), true);
        NoteClose(c, W - 24, y + 20, r.card->id);
        I.regs.push_back({{8, y, W - 8, y + 40}, [id = r.card->id] { NoteOpen(id); }, {}, {}});
        NoteIcon(c, *r.card, {16, y + 8, 40, y + 32});
        float right = W - 42;
        if (r.same > 1 && !NoteBare(*r.card)) {
            Rect pill{right - 24, y + 4, right - 2, y + 20};
            c.Plate(pill, 8, C(0xFFFFFF, .18f));
            c.Center(std::to_wstring(r.same), {pill.left, pill.top - 1, pill.right, pill.bottom}, 11, white, 600);
            right = pill.left - 4;
        }
        std::wstring title = !one && !w.head.empty() && !r.card->app.empty() ? w.head + L"  ·  " + w.title : w.title;
        float top = w.text.empty() ? y + 10 : y + 2;  // sem texto, o título fica no meio da linha
        IslandText(c, title, {49, top, right, top + 19}, 13, white, 600);
        IslandText(c, w.text, {49, y + 20, W - 42, y + 38}, 12, soft, 400);
        Wipe(title);
        y += 42;
    }
    if (int more = NoteMore(e.cards, rows)) {
        Rect r{16, y, W - 16, y + 22};
        std::wstring s = FillIn(Tr(L"Mais {0} na central de notificações", L"{0} more in the notification center"), std::to_wstring(more));
        c.Center(s, r, 12, C(AccentLink(), I.hot == (int)I.regs.size() ? 1.f : .85f), 600);
        I.regs.push_back({r, [] { NoteCenter(); }, {}, {}});
    }
}

// Uma pergunta: o que vai acontecer, escrito por inteiro, e dois botões.
static void DrawPrompt(Canvas& c, const IslandEvent& e, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height;
    const D2D1_COLOR_F white = Lit(.96f);
    c.Disc(31, 27, 15, C(0xFFFFFF, .14f));
    c.Icon(e.glyph, {16, 12, 46, 42}, 15, white);
    IslandText(c, e.title, {56, 15, W - 16, 40}, 14, white, 600);
    // 18,2 e não 18: assim nenhuma letra cai no meio de um pixel a 150%, onde o arredondamento varia.
    IslandText(c, e.text, {18.2f, 48, W - 17.8f, H - 46}, 12.5f, Lit(.74f), 400, true);
    // `main`: o botão que faz o que a pergunta propõe, na cor de destaque.
    auto button = [&](float right, PCWSTR label, bool main, const std::function<void()>& click) {
        Rect r{right - TextWidth(label, 12.5f, 600) - 30, H - 42, right, H - 14};
        if (main)
            c.Fill(r, 14, C(AccentColor()));
        else
            c.Plate(r, 14, C(0xFFFFFF, .17f));
        if (I.hot == (int)I.regs.size()) {
            if (g_hc.on)
                c.Plate(r, 14, {}, !main);
            else
                c.Fill(r, 14, C(0xFFFFFF, .14f));
        }
        c.Center(label, {r.left, r.top - 1, r.right, r.bottom}, 12.5f, main && g_hc.on ? OnAccent() : white, 600);
        I.regs.push_back({r, click, {}, {}});
        return r.left - 8;
    };
    float left = button(W - 14, e.ok, true, e.act);
    button(left, e.no, false, e.refuse);
}

static D2D1_SIZE_F IslandSize(IslandView v) {
    float h = std::max(18.f, S.barHeight - 6.f);
    switch (v) {
        case IslandView::Idle:
            return {kIslandIdle, h};
        case IslandView::Compact:
            return {kIslandCompact, h};
        case IslandView::Event:
            if (g_island.now && !g_island.now->cards.empty())
                return NoteSize(*g_island.now);
            if (g_island.now && g_island.now->ok)
                return PromptSize(*g_island.now);
            return {kIslandEvent, std::max(56.f, h + 30)};
        case IslandView::Card:
            return {kIslandCard, kIslandCardH};
        default:
            return {h * 2.2f, h};
    }
}

static void DragIndicator(float x);
static void NoticeBattery(const std::vector<std::pair<GUID, int>>& found);

// Um aviso do sistema: ícone, duas linhas e, à direita, a bateria ou um botão.
static void DrawNotice(Canvas& c, const IslandEvent& e, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height, mid = H / 2;
    const D2D1_COLOR_F white = Lit(.96f), soft = Lit(.62f), red = Ink(C(0xFF453A));
    c.Disc(31, mid, 17, e.warn ? C(0xFF453A, .24f) : C(0xFFFFFF, .14f));
    c.Icon(e.glyph, {14, mid - 17, 48, mid + 17}, 17, e.warn ? red : e.dim ? soft : white);
    float right = W - 16;
    if (e.act) {
        Rect r{W - 72, mid - 13, W - 15, mid + 13};
        c.Plate(r, 13, C(0xFFFFFF, I.hot == (int)I.regs.size() ? .30f : .17f), I.hot == (int)I.regs.size());
        c.Center(Tr(L"Abrir", L"Open"), {r.left, r.top - 1, r.right, r.bottom}, 12.5f, white, 600);
        I.regs.push_back({r, e.act, {}, {}});
        right = r.left - 8;
    } else if (e.level >= 0) {
        BatteryRing(c, W - 29, mid, e.level);
        c.Right(std::to_wstring(e.level) + L"%", {W - 100, 0, W - 46, H - 1}, 13, e.level <= 20 ? red : soft, 600);
        right = W - 92;
    }
    if (e.text.empty()) {
        IslandText(c, e.title, {58, 0, right, H - 1}, 13.5f, white, 600);
        return;
    }
    IslandText(c, e.title, {58, mid - 19, right, mid + 1}, 13.5f, white, 600);
    IslandText(c, e.text, {58, mid - 1, right, mid + 18}, 12, soft, 400);
}

static void DrawIsland(Canvas& c, IslandView v, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height;
    const D2D1_COLOR_F white = Lit(.96f), soft = Lit(.62f);
    auto add = [&](Rect r, std::function<void()> click, std::function<void(float)> drag = {}) {
        I.regs.push_back({r, std::move(click), std::move(drag), {}});
    };
    if (v == IslandView::Compact) {
        float a = H - 8;
        IslandArt(c, {6, 4, 6 + a, 4 + a}, a * .28f);
    } else if (v == IslandView::Event && g_island.now && !g_island.now->cards.empty()) {
        DrawNotes(c, *g_island.now, size);
    } else if (v == IslandView::Event && g_island.now && g_island.now->ok) {
        DrawPrompt(c, *g_island.now, size);
    } else if (v == IslandView::Event && g_island.now && g_island.now->glyph) {
        DrawNotice(c, *g_island.now, size);
    } else if (v == IslandView::Event) {  // o indicador de volume ou de brilho
        bool bright = g_island.now && g_island.now->group == L"brightness";
        int level = bright ? g_brightShown : B.muted ? 0 : std::max(0, B.volume);
        c.Icon(bright ? L"\uE706" : VolumeGlyph(), {14, 0, 46, H}, 20, white);
        Rect r{56, H / 2 - 3, W - 70, H / 2 + 3};
        c.Plate(r, 3, C(0xFFFFFF, .24f));
        if (level)
            c.Fill({r.left, r.top, r.left + std::max(6.f, (r.right - r.left) * level / 100), r.bottom}, 3, white);
        bool muted = !bright && (B.muted || B.volume < 0);
        c.Right(muted ? std::wstring(Tr(L"Mudo", L"Muted")) : std::to_wstring(level), {W - 66, 0, W - 18, H - 1}, muted ? 12.5f : 13.5f, muted ? soft : white, 600);
        add({r.left, 0, r.right, H}, {}, bright ? DragIndicator : [](float x) { SetVolume(x); });
    } else if (v == IslandView::Card) {
        IslandArt(c, {18, 18, 74, 74}, 12);
        float right = IslandWaveArea(v, size).left - 10;
        IslandText(c, g_track.title, {86, g_track.artist.empty() ? 32.f : 23.f, right, g_track.artist.empty() ? 60.f : 46.f}, 15, white, 600);
        if (!g_track.artist.empty())
            IslandText(c, g_track.artist, {86, 46, W - 20, 68}, 13, soft, 400);
        const PCWSTR glyphs[] = {L"\uEB9E", g_island.playing ? L"\uE769" : L"\uE768", L"\uEB9D"};  // os da Central
        for (int i = 0; i < 3; i++) {
            float cx = W / 2 + (i - 1) * 64.f, cy = 106;
            Rect r{cx - 24, cy - 20, cx + 24, cy + 20};
            const bool over = I.hot == (int)I.regs.size();
            if (over)
                c.Disc(cx, cy, 20, C(0xFFFFFF, .14f), true);
            c.Icon(glyphs[i], r, i == 1 ? 24.f : 19.f, over && g_hc.on ? OnAccent() : white);
            add(r, [i] {
                if (i == 1) {  // mostra na hora; a confirmação vem com o aviso do Windows
                    g_island.Media(true, !g_island.playing, GetTickCount64());
                    IslandUpdate(true);
                }
                MediaCommand(i);
            });
        }
        add({0, 0, W, H}, [] { IslandOpenPlayer(); });  // depois dos botões: fora deles, leva ao app
    }
}

// A onda é animada pelo compositor: nenhum quadro passa pelo processo do mod. Ela só se
// move com música tocando, à vista e com a tela ligada.
static void IslandWave() {
    bool shown = I.view == IslandView::Compact || I.view == IslandView::Card;
    bool on = shown && g_island.media && g_island.playing && !g_screenOff && !ReduceMotion();
    int want = on ? I.front : -1;
    if (want == I.waving)
        return;
    auto rest = [](IslandLayer& l) {
        const float still[] = {.45f, .8f, 1, .65f, .4f};
        for (int i = 0; i < kBars; i++) {
            l.bars[i].StopAnimation(L"Scale.Y");
            l.bars[i].Scale({1, g_island.playing ? still[i] : .18f, 1});
        }
    };
    if (I.waving >= 0)
        rest(I.layers[I.waving]);
    I.waving = want;
    if (want < 0)
        return;
    const float beat[kBars][3] = {{.35f, 1, .55f}, {.8f, .3f, .95f}, {1, .5f, .3f}, {.5f, .9f, .4f}, {.3f, .65f, 1}};
    const int period[kBars] = {1050, 900, 1200, 980, 1120};
    for (int i = 0; i < kBars; i++) {
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(0, beat[i][0]);
        a.InsertKeyFrame(.33f, beat[i][1]);
        a.InsertKeyFrame(.66f, beat[i][2]);
        a.InsertKeyFrame(1, beat[i][0]);
        a.Duration(std::chrono::milliseconds(period[i]));
        a.IterationBehavior(wuc::AnimationIterationBehavior::Forever);
        I.layers[want].bars[i].StartAnimation(L"Scale.Y", a);
    }
}

static void IslandFade(wuc::Visual const& v, float to, int ms, int delay = 0) {
    if (ReduceMotion()) {
        v.StopAnimation(L"Opacity");
        v.Opacity(to);
        return;
    }
    auto a = G->comp.CreateScalarKeyFrameAnimation();
    a.InsertKeyFrame(1, to);
    a.Duration(std::chrono::milliseconds(ms));
    a.DelayTime(std::chrono::milliseconds(delay));
    v.StartAnimation(L"Opacity", a);
}

// Desenha o estado na camada da frente e acerta as barras da onda.
static void IslandPaint(IslandView v) {
    IslandLayer& l = I.layers[I.front];
    D2D1_SIZE_F size = IslandSize(v);
    // Largura com a mesma paridade da janela, para o conteúdo cair em pixels inteiros.
    int pw = (int)(size.width * g_scale + .5f), ph = (int)(size.height * g_scale + .5f);
    pw += (I.W - pw) & 1;
    D2D1_SIZE_F dip{pw / g_scale, ph / g_scale};
    int x = (I.W - pw) / 2, y = I.top;
    I.regs.clear();
    l.surf.Draw(pw, ph, g_scale, [&](Canvas& c) { DrawIsland(c, v, dip); });
    l.secret = v == IslandView::Event && g_island.now && !g_island.now->cards.empty();
    l.vis.Offset({(float)x, (float)y, 0});
    l.vis.Size({(float)pw, (float)ph});
    l.rect = {(float)x, (float)y, (float)(x + pw), (float)(y + ph)};
    bool bars = v == IslandView::Compact || v == IslandView::Card;
    Rect area = bars ? IslandWaveArea(v, dip) : Rect{};
    l.hasBars = bars;
    float bw = std::max(1.f, floorf(2.4f * g_scale)), step = (area.right - area.left - 2.4f) / (kBars - 1) * g_scale;
    float bh = (area.bottom - area.top) * g_scale;
    const D2D1_COLOR_F tint = Ink(g_track.tint);
    auto brush = G->comp.CreateColorBrush({255, (BYTE)(tint.r * 255 + .001f), (BYTE)(tint.g * 255 + .001f), (BYTE)(tint.b * 255 + .001f)});
    const float still[] = {.45f, .8f, 1, .65f, .4f};
    for (int i = 0; i < kBars; i++) {
        auto& b = l.bars[i];
        b.IsVisible(bars);
        b.Brush(brush);
        b.Size({bw, bh});
        b.Offset({floorf(area.left * g_scale + i * step), floorf(area.top * g_scale), 0});
        b.CenterPoint({bw / 2, bh / 2, 0});
        if (I.waving != I.front)
            b.Scale({1, g_island.playing ? still[i] : .18f, 1});
    }
}

// Identifica o conteúdo: quando muda, o novo aparece enquanto o antigo some.
static std::wstring IslandKey(IslandView v) {
    switch (v) {
        case IslandView::Idle:
            return L"idle";
        case IslandView::Compact:
            return L"compact\n" + g_track.title + L"\n" + g_track.artist;
        case IslandView::Event: {
            std::wstring key = L"event\n" + (g_island.now ? g_island.now->group + L"\n" + g_island.now->title + L"\n" + g_island.now->text : L"");
            if (g_island.now)
                for (auto& n : g_island.now->cards)  // pelos números: o texto não fica guardado aqui
                    key += L" " + std::to_wstring(n->id);
            return key;
        }
        case IslandView::Card:
            return L"card\n" + g_track.title + L"\n" + g_track.artist;
        default:
            return L"";
    }
}

// Coloca a janela do mouse do tamanho que a cápsula tem agora. Devolve se ela já parou.
static bool IslandHitArea() {
    float w, vw, h, vh;
    double now = Millis();
    I.w.At(now, w, vw);
    I.h.At(now, h, vh);
    bool settled = fabsf(w - I.w.to) < .6f && fabsf(h - I.h.to) < .6f && fabsf(vw) < 12 && fabsf(vh) < 12;
    if (settled)
        w = I.w.to, h = I.h.to;
    bool show = I.view != IslandView::Hidden;
    int pw = (int)(w + .5f), ph = (int)(h + .5f);
    RECT r{I.pos.x + (I.W - pw) / 2, I.pos.y + I.top, 0, 0};
    r.right = r.left + pw;
    r.bottom = r.top + ph;
    if (!EqualRect(&r, &I.hit)) {
        I.hit = r;
        SetWindowPos(I.input, nullptr, r.left, r.top, pw, ph, SWP_NOZORDER | SWP_NOACTIVATE);
        int round = std::min(ph, (int)(52 * g_scale));  // os cantos também deixam o clique passar
        SetWindowRgn(I.input, CreateRoundRectRgn(0, 0, pw + 1, ph + 1, round, round), FALSE);
    }
    if (show != !!IsWindowVisible(I.input))
        ShowWindow(I.input, show ? SW_SHOWNOACTIVATE : SW_HIDE);
    return settled;
}

// Muda o tamanho da cápsula. Com movimento, o comando da mola é o último trabalho: o
// compositor só o recebe quando a thread volta ao laço de mensagens.
static void IslandShape(D2D1_SIZE_F size, bool animate) {
    float tw = floorf(size.width * g_scale + .5f), th = floorf(size.height * g_scale + .5f);
    I.size = size;
    float radius = 26 * g_scale;
    double now = Millis();
    float w, vw, h, vh;
    I.w.At(now, w, vw);
    I.h.At(now, h, vh);
    if (!animate) {
        I.w = {tw, tw, 0, .8f, 0};
        I.h = {th, th, 0, .8f, 0};
        I.anim.StopAnimation(L"Size");
        I.anim.InsertVector2(L"Size", {tw, th});
        for (PCWSTR p : {L"Size", L"Offset", L"CornerRadius"})
            I.geo.StopAnimation(p);
        float r = std::min(th / 2, radius);
        I.geo.Size({tw, th});
        I.geo.Offset({(I.W - tw) / 2, (float)I.top});
        I.geo.CornerRadius({r, r});
        return;
    }
    // Crescendo, um leve quique; encolhendo, quase sem.
    float damping = tw * th > w * h ? .78f : .92f;
    I.w = {w, tw, vw, damping, now};
    I.h = {h, th, vh, damping, now};
    auto follow = [&](PCWSTR property, PCWSTR formula) {
        auto e = G->comp.CreateExpressionAnimation(formula);
        e.SetReferenceParameter(L"a", I.anim);
        e.SetScalarParameter(L"w", (float)I.W);
        e.SetScalarParameter(L"t", (float)I.top);
        e.SetScalarParameter(L"r", radius);
        I.geo.StartAnimation(property, e);
    };
    follow(L"Size", L"a.Size");
    follow(L"Offset", L"Vector2((w - a.Size.X) * 0.5, t)");
    follow(L"CornerRadius", L"Vector2(Min(a.Size.Y * 0.5, r), Min(a.Size.Y * 0.5, r))");
    auto spring = G->comp.CreateSpringVector2Animation();
    spring.DampingRatio(damping);
    spring.Period(std::chrono::milliseconds((int)(kSpringPeriod * 1000)));
    spring.FinalValue(winrt::Windows::Foundation::Numerics::float2{tw, th});
    spring.InitialVelocity({vw, vh});
    I.anim.StartAnimation(L"Size", spring);
}

static void IslandTimer() {
    ULONGLONG t = GetTickCount64(), due = g_island.Due(t);
    if (due)
        SetTimer(g_ctl, TIMER_ISLAND, (UINT)std::max<ULONGLONG>(due - t, 10), nullptr);
    else
        KillTimer(g_ctl, TIMER_ISLAND);
}

// O desenho de uma notificação que saiu da tela é apagado, para não ficar na memória.
static void IslandWipe() {
    KillTimer(g_ctl, TIMER_NOTE_WIPE);
    for (auto& l : I.layers)
        if (l.secret && (I.view == IslandView::Hidden || &l != &I.layers[I.front])) {
            l.surf.Draw(1, 1, 1, [](Canvas&) {});
            l.secret = false;
        }
}

static HWND StartWindow();

// Leva a ilha ao estado que a fila pede agora. `repaint`: o conteúdo do estado mudou.
static void IslandUpdate(bool repaint) {
    ULONGLONG t = GetTickCount64();
    g_island.Advance(t);
    IslandTimer();
    if (!I.win)
        return;
    IslandView v = g_fullscreen || g_locked ? IslandView::Hidden : g_island.View(t, S.islandAlways);
    std::wstring key = IslandKey(v);
    bool moved = v != I.view, swapped = key != I.key;
    D2D1_SIZE_F size = IslandSize(v);  // um aviso pode ser maior que o outro
    bool resized = v != IslandView::Hidden && (size.width != I.size.width || size.height != I.size.height);
    if (!moved && (v == IslandView::Hidden || (!swapped && !repaint))) {
        IslandWave();
        return;
    }
    IslandView before = I.view;
    I.view = v;
    // Sem movimento quando a tela cheia ou o bloqueio escondem a ilha.
    bool animate = !ReduceMotion() && !g_fullscreen && !g_locked;
    if (moved)
        I.hot = -1;
    if (v == IslandView::Hidden) {
        g_island.hover = false;  // some de baixo do mouse, sem aviso de que ele saiu
        I.regs.clear();
        I.key.clear();
        IslandWave();
        if (!animate) {
            I.root.StopAnimation(L"Opacity");
            I.root.Opacity(0);
            IslandShape(IslandSize(v), false);
            ShowWindow(I.win, SW_HIDE);
            IslandHitArea();
            IslandWipe();
            return;
        }
        SetTimer(g_ctl, TIMER_NOTE_WIPE, 500, nullptr);
        IslandFade(I.root, 0, 160, 40);
        IslandShape(IslandSize(v), true);
        IslandHitArea();
        SetTimer(g_ctl, TIMER_ISLAND_SHAPE, USER_TIMER_MINIMUM, nullptr);
        return;
    }
    if (before == IslandView::Hidden) {
        // Nasce pequena no lugar e cresce; o conteúdo antigo não aparece junto.
        if (!IsWindowVisible(I.win))
            IslandShape(IslandSize(IslandView::Hidden), false);
        for (auto& l : I.layers) {
            l.vis.StopAnimation(L"Opacity");
            l.vis.Opacity(0);
        }
    }
    if (swapped) {
        IslandLayer& old = I.layers[I.front];
        I.front ^= 1;
        I.waving = I.waving == I.front ? -1 : I.waving;
        for (auto& b : I.layers[I.front].bars)
            b.StopAnimation(L"Scale.Y");
        I.key = key;
        IslandPaint(v);
        IslandLayer& next = I.layers[I.front];
        if (animate) {
            next.vis.StopAnimation(L"Opacity");
            next.vis.Opacity(0);
            IslandFade(next.vis, 1, 170, moved ? 50 : 0);
            IslandFade(old.vis, 0, 90);
        } else {
            for (auto* l : {&next, &old}) {
                l->vis.StopAnimation(L"Opacity");
                l->vis.Opacity(l == &next ? 1.f : 0.f);
            }
        }
    } else {
        IslandPaint(v);
        if (I.waving == I.front && !g_island.playing)
            IslandWave();
    }
    IslandWave();
    if (before == IslandView::Hidden) {
        // Só se ergue ao surgir: um menu ou painel aberto continua por cima.
        ShowWindow(I.win, SW_SHOWNOACTIVATE);
        SetWindowPos(I.win, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetWindowPos(I.input, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        for (HWND above : {StartWindow(), Q.p.win.hwnd, g_alert.win.hwnd, P.win.hwnd})  // o cartão alto não os cobre
            if (above)
                SetWindowPos(above, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    if (std::any_of(std::begin(I.layers), std::end(I.layers), [](auto& l) { return l.secret; }))
        SetTimer(g_ctl, TIMER_NOTE_WIPE, 500, nullptr);  // depois que o antigo sumir
    if (animate)
        IslandFade(I.root, 1, 120);
    else {
        I.root.StopAnimation(L"Opacity");
        I.root.Opacity(1);
    }
    if (moved || resized) {
        IslandShape(IslandSize(v), animate);
        if (!IslandHitArea())
            SetTimer(g_ctl, TIMER_ISLAND_SHAPE, USER_TIMER_MINIMUM, nullptr);
    }
}

// Enquanto a mola se move, a janela do mouse acompanha.
static void IslandFollow() {
    if (!I.win || !IslandHitArea())
        return;
    KillTimer(g_ctl, TIMER_ISLAND_SHAPE);
    if (I.view == IslandView::Hidden)
        ShowWindow(I.win, SW_HIDE);
}

// O indicador com a barra: volume (`volume`) ou brilho (`brightness`).
static bool Indicating(PCWSTR group) {
    return g_island.now && g_island.now->group == group;
}

// Uma ação da pessoa: o indicador aparece, ou só se atualiza se já estiver à mostra.
static void IslandIndicator(PCWSTR group) {
    IslandEvent e;
    e.kind = Notice::User;
    e.group = group;
    e.ms = 1600;
    g_island.Publish(std::move(e), GetTickCount64());
    IslandUpdate(true);
}
static void IslandVolume() { IslandIndicator(L"volume"); }
