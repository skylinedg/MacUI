////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o que mostrar e quando
//
// Só a decisão, sem janelas nem relógio: quem chama informa a hora, em milissegundos. Um
// aviso curto (o volume e, mais adiante, aparelhos, energia e notificações) cobre a
// atividade contínua, a música, e depois devolve o lugar a ela.

// Do menos para o mais importante: o mais importante passa à frente do que está à mostra.
enum class Notice { Device, Notification, Alert, User };

////////////////////////////////////////////////////////////////////////////////
// Notificações: o que vem do Windows e o que é novidade
//
// O texto das notificações é da pessoa. Ele só existe na memória, enquanto o aviso dura:
// nada aqui vai para disco nem para o registro do mod, e a memória é apagada ao soltar.

static void Wipe(std::wstring& s) {
    if (!s.empty())
        SecureZeroMemory(s.data(), s.size() * sizeof(wchar_t));
    s.clear();
}

// Uma notificação como a leitura a entrega. O conteúdo só vem para as que ainda não eram
// conhecidas, e nunca com a opção de escondê-lo ligada.
struct NoteItem {
    uint32_t id = 0;
    ULONGLONG age = 0;  // há quantos ms chegou
    std::wstring aumid, app, title, text;
    bool banner = true;  // a pessoa deixa este app mostrar aviso na tela
    std::vector<uint64_t> marks;  // resumos dos textos, o do título primeiro
    ~NoteItem() {
        Wipe(title);
        Wipe(text);
    }
};

struct NoteList {
    enum Access { Allowed, Denied, Failed } access = Failed;
    bool quiet = false;  // Não Perturbe, apresentação ou jogo: o Windows não mostraria o aviso
    std::vector<NoteItem> items;
};

// Uma notificação na ilha.
struct NoteCard {
    uint32_t id = 0;
    std::wstring aumid, app, title, text;
    std::vector<uint64_t> marks;
    AppPtr entry;  // o app instalado, pelo ícone e para abrir
    ~NoteCard() {
        Wipe(title);
        Wipe(text);
    }
};
using NoteCards = std::vector<std::shared_ptr<NoteCard>>;  // a mais nova primeiro

constexpr DWORD kNoteFresh = 30000;  // o que é mais antigo que isto já não é novidade
constexpr DWORD kNoteMax = 60000;    // sem nada novo, o aviso sai mesmo com o mouse em cima
constexpr DWORD kNoteTurn = 20000;   // depois disto, um aparelho à espera tem a vez
constexpr size_t kNoteRows = 3;

// Decide o que é novidade. Não lê o relógio nem o sistema: recebe tudo.
struct NoteRules {
    std::set<uint32_t> seen;  // as que já foram tratadas (só os números)
    bool baseline = true;     // a próxima leitura só anota o que já existe
    ULONGLONG quietUntil = 0;

    // Devolve as que vale a pena mostrar, da mais antiga à mais nova, e em `gone` as que
    // saíram da central do Windows.
    std::vector<NoteItem> Take(const NoteList& list, bool hidden, ULONGLONG t, std::vector<uint32_t>& gone) {
        std::vector<NoteItem> fresh;
        if (list.access != NoteList::Allowed) {
            if (list.access == NoteList::Denied)
                baseline = true;  // ao ser permitido, o que já existir não é notícia
            return fresh;
        }
        std::set<uint32_t> now;
        for (auto& i : list.items)
            now.insert(i.id);
        for (uint32_t id : seen)
            if (!now.contains(id))
                gone.push_back(id);
        const bool silent = baseline || hidden || list.quiet || t < quietUntil;
        for (auto& i : list.items)
            if (!silent && !seen.contains(i.id) && i.banner && i.age <= kNoteFresh)
                fresh.push_back(i);
        std::sort(fresh.begin(), fresh.end(), [](const NoteItem& a, const NoteItem& b) { return a.id < b.id; });
        seen = std::move(now);
        baseline = false;
        return fresh;
    }
};

// Uma linha do cartão com várias notificações. Com um app só, são as mais novas; com
// vários, a mais nova de cada um, e `same` diz quantas ele tem.
struct NoteRow {
    std::shared_ptr<NoteCard> card;
    int same = 1;
};

static std::wstring NoteApp(const NoteCard& c) { return c.aumid.empty() ? c.app : c.aumid; }

static bool OneApp(const NoteCards& cards) {
    return std::all_of(cards.begin(), cards.end(), [&](auto& c) { return NoteApp(*c) == NoteApp(*cards.front()); });
}

static std::vector<NoteRow> NoteRows(const NoteCards& cards) {
    std::vector<NoteRow> rows;
    const bool one = !cards.empty() && OneApp(cards);
    for (auto& c : cards) {
        auto i = std::find_if(rows.begin(), rows.end(), [&](const NoteRow& r) { return NoteApp(*r.card) == NoteApp(*c); });
        if (!one && i != rows.end())
            i->same++;
        else if (rows.size() < kNoteRows)
            rows.push_back({c, 1});
    }
    return rows;
}

// Quantas não têm linha nem contam em uma.
static int NoteMore(const NoteCards& cards, const std::vector<NoteRow>& rows) {
    int n = (int)cards.size();
    for (auto& r : rows)
        n -= r.same;
    return n;
}

struct IslandEvent {
    Notice kind = Notice::User;
    std::wstring group;  // os do mesmo grupo (um app, o controle de volume) viram um só
    std::wstring title, text;
    DWORD ms = 4000;  // quanto fica à mostra
    int count = 1;    // quantos avisos se juntaram neste
    ULONGLONG at = 0;  // quando chegou
    // Os avisos do sistema. Sem ícone, é o indicador com a barra: volume ou brilho.
    PCWSTR glyph = nullptr;
    int level = -1;             // bateria, de 0 a 100: desenha o anel
    bool dim = false;           // o que se desligou
    bool warn = false;          // bateria fraca
    std::wstring about;         // de que aparelho ou unidade fala
    std::function<void()> act;  // o que o botão do aviso faz
    // Notificações: vários avisos viram um cartão só, e nenhum se perde no caminho.
    NoteCards cards;
    // Uma pergunta, com dois botões: o que o aviso faz e o que a recusa faz.
    PCWSTR ok = nullptr, no = nullptr;
    std::function<void()> refuse;
    ULONGLONG shownAt = 0;  // quando ganhou a última novidade à mostra
    ULONGLONG since = 0;    // desde quando está à mostra sem parar
    bool turn = false;      // um aparelho que já esperou: a notificação não passa à frente
};

enum class IslandView { Hidden, Idle, Compact, Event, Card };

constexpr DWORD kPausedLinger = 30000;  // a música pausada ainda fica um tempo à mão
constexpr DWORD kGoneLinger = 700;      // um app que troca de faixa some por um instante
constexpr DWORD kStaleNotice = 60000;   // o que esperou demais já não diz nada
constexpr DWORD kAfterHover = 1500;     // depois que o mouse sai de um aviso
constexpr DWORD kResume = 1500;         // o mínimo que um aviso interrompido volta a ficar
constexpr size_t kMaxWaiting = 16;

struct IslandQueue {
    std::optional<IslandEvent> now;   // o aviso à mostra
    std::deque<IslandEvent> waiting;  // na ordem em que vão aparecer
    ULONGLONG until = 0;              // quando o aviso à mostra sai
    bool hover = false;               // o mouse está sobre a ilha: o aviso não vence
    bool expanded = false;            // o cartão da mídia está aberto
    // A atividade contínua.
    bool media = false, playing = false, played = false;
    ULONGLONG pausedAt = 0, goneAt = 0;

    void Publish(IslandEvent e, ULONGLONG t) {
        e.at = t;
        auto same = [&](const IslandEvent& o) { return !e.group.empty() && o.kind == e.kind && o.group == e.group; };
        if (now && same(*now)) {
            Join(e, *now);
            e.since = now->since;
            // Notificações uma atrás da outra não podem segurar para sempre um aparelho.
            if (e.kind == Notice::Notification && t >= e.since + kNoteTurn) {
                auto d = std::find_if(waiting.begin(), waiting.end(), [](const IslandEvent& o) { return o.kind == Notice::Device; });
                if (d != waiting.end()) {
                    IslandEvent device = std::move(*d);
                    waiting.erase(d);
                    device.turn = true;
                    now.reset();
                    e.since = 0;
                    Wait(std::move(e), true);
                    return Show(std::move(device), t);
                }
            }
            Show(std::move(e), t);
            return;
        }
        for (auto& w : waiting)
            if (same(w)) {
                Join(e, w);
                w = std::move(e);
                return;
            }
        // Com o cartão aberto a pessoa está usando os controles: só o urgente o cobre.
        if (expanded && e.kind < Notice::Alert)
            return Wait(std::move(e), false);
        if (!now)
            return Show(std::move(e), t);
        // Volume e brilho são um indicador só: a última ação da pessoa é a que vale.
        if (e.kind == Notice::User && now->kind == Notice::User)
            return Show(std::move(e), t);
        if (e.kind <= now->kind || (e.kind == Notice::Notification && now->turn))
            return Wait(std::move(e), false);
        // O interrompido volta depois, pelo tempo que faltava. Uma ação da pessoa já passou.
        if (now->kind != Notice::User && until >= t + 500) {
            IslandEvent back = std::move(*now);
            back.ms = std::max((DWORD)(until - t), kResume);
            back.at = t;
            Wait(std::move(back), true);
        }
        Show(std::move(e), t);
    }

    // Tira o que venceu e traz o próximo.
    void Advance(ULONGLONG t) {
        if (now && ((!hover && t >= until) || (now->kind == Notice::Notification && t >= now->shownAt + kNoteMax)))
            now.reset();
        while (!now && !waiting.empty() && !(expanded && waiting.front().kind < Notice::Alert)) {
            IslandEvent e = std::move(waiting.front());
            waiting.pop_front();
            if (e.kind == Notice::Alert || t - e.at <= kStaleNotice) {
                e.since = 0;
                Show(std::move(e), t);
            }
        }
        if (goneAt && t - goneAt >= kGoneLinger) {
            goneAt = 0;
            played = expanded = false;
        }
    }

    // Há uma sessão de mídia (`has`) e ela está tocando (`play`).
    void Media(bool has, bool play, ULONGLONG t) {
        if (!has) {
            if (media) {
                if (MediaVisible(t))
                    goneAt = t;
                else  // já não aparecia: não volta por um instante só porque o app fechou
                    played = expanded = false;
                if (playing)
                    pausedAt = t;
                media = playing = false;
            }
            return;
        }
        if (playing && !play)
            pausedAt = t;
        media = true;
        goneAt = 0;
        playing = play;
        played |= play;
    }

    // Só aparece a música que se ouviu: a tocando, ou pausada há pouco.
    bool MediaVisible(ULONGLONG t) const {
        if (media)
            return playing || (played && t - pausedAt < kPausedLinger);
        return goneAt && played && t - goneAt < kGoneLinger;
    }

    void Hover(bool on, ULONGLONG t) {
        if (hover && !on && now)
            until = std::max(until, t + kAfterHover);
        hover = on;
    }

    void Expand(bool on, ULONGLONG t) {
        expanded = on && (media || goneAt);
        Advance(t);
    }

    // O aviso de um grupo, à mostra ou na espera.
    IslandEvent* Find(const std::wstring& group) {
        if (now && now->group == group)
            return &*now;
        for (auto& w : waiting)
            if (w.group == group)
                return &w;
        return nullptr;
    }

    // Retira os avisos que deixaram de valer. Devolve se algum saiu.
    bool Remove(const std::function<bool(const IslandEvent&)>& which, ULONGLONG t) {
        size_t before = waiting.size();
        std::erase_if(waiting, which);
        bool removed = waiting.size() != before;
        if (now && which(*now)) {
            now.reset();
            removed = true;
        }
        if (removed)
            Advance(t);
        return removed;
    }

    // Tira do cartão as notificações que saíram (dispensadas aqui ou na central do Windows).
    bool DropCards(const std::function<bool(const NoteCard&)>& which, ULONGLONG t) {
        bool dropped = false;
        auto clean = [&](IslandEvent& e) {
            dropped |= std::erase_if(e.cards, [&](auto& c) { return which(*c); }) > 0;
        };
        if (now && !now->cards.empty()) {
            clean(*now);
            if (now->cards.empty())
                now.reset(), hover = false;
        }
        for (auto& w : waiting)
            clean(w);
        std::erase_if(waiting, [](const IslandEvent& e) { return e.group == L"note" && e.cards.empty(); });
        if (dropped)
            Advance(t);
        return dropped;
    }

    // O aviso à mostra ganhou algo para ler: fica pelo menos até `t`.
    void Keep(const IslandEvent* e, ULONGLONG t) {
        if (now && e == &*now)
            until = std::max(until, t);
    }

    // Fecha o aviso à mostra sem esperar.
    void Dismiss(ULONGLONG t) {
        now.reset();
        hover = false;
        Advance(t);
    }

    IslandView View(ULONGLONG t, bool always) const {
        if (now)
            return IslandView::Event;
        if (expanded && (media || goneAt))
            return IslandView::Card;
        if (MediaVisible(t))
            return IslandView::Compact;
        return always ? IslandView::Idle : IslandView::Hidden;
    }

    // Quando algo muda sozinho, ou 0 se nada vai mudar.
    ULONGLONG Due(ULONGLONG t) const {
        ULONGLONG due = 0;
        auto at = [&](ULONGLONG v) {
            if (v > t && (!due || v < due))
                due = v;
        };
        if (now && !hover)
            at(std::max(until, t + 1));
        if (now && now->kind == Notice::Notification)
            at(std::max(now->shownAt + kNoteMax, t + 1));
        if (media && !playing && played)
            at(pausedAt + kPausedLinger);
        if (goneAt)
            at(goneAt + kGoneLinger);
        return due;
    }

private:
    // As notificações que chegam se somam às que já estavam, na frente delas.
    static void Join(IslandEvent& fresh, const IslandEvent& old) {
        fresh.count += old.count;
        fresh.cards.insert(fresh.cards.end(), old.cards.begin(), old.cards.end());
    }
    void Show(IslandEvent e, ULONGLONG t) {
        until = t + e.ms;
        e.shownAt = t;
        if (!e.since)
            e.since = t ? t : 1;
        now = std::move(e);
    }
    // Por importância e, entre os iguais, na ordem de chegada. `first`: à frente dos iguais.
    void Wait(IslandEvent e, bool first) {
        auto i = std::find_if(waiting.begin(), waiting.end(), [&](const IslandEvent& o) { return first ? o.kind <= e.kind : o.kind < e.kind; });
        waiting.insert(i, std::move(e));
        if (waiting.size() > kMaxWaiting) {  // sai o mais antigo dos menos importantes
            Notice low = waiting.back().kind;
            waiting.erase(std::find_if(waiting.begin(), waiting.end(), [&](const IslandEvent& o) { return o.kind == low; }));
        }
    }
};
