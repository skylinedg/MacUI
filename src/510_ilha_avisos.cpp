////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: os avisos do sistema, das regras para a tela

// Com a tela cheia ou a sessão bloqueada, o que é passageiro se perde; o alerta de bateria
// fraca espera a ilha voltar.
std::optional<IslandEvent> g_heldLow;
bool g_btWatching;
std::atomic<bool> g_linkAsked;

static void LinkRefresh() {
    if (!IslandOn() || !S.islandConnections || g_linkAsked.exchange(true))
        return;
    Job(LANE_WIFI, [] {
        g_linkAsked = false;
        WifiLink l;
        if (g_calls.link(l))
            NewsLater([l] { g_rules.Link(l, GetTickCount64()); });
    });
}

// Leva o que as regras decidiram para a fila e marca a próxima hora de olhar.
static void NoticeFlush() {
    ULONGLONG t = GetTickCount64();
    g_rules.showBt = S.islandBluetooth;
    g_rules.showPower = S.islandPower;
    g_rules.showOther = S.islandConnections;
    g_rules.Advance(t);
    bool changed = false;
    for (auto& [group, about] : g_rules.retract) {
        changed |= g_island.Remove([&](const IslandEvent& e) { return NoticeRules::Matches(e, group, about); }, t);
        if (g_heldLow && NoticeRules::Matches(*g_heldLow, group, about))
            g_heldLow.reset();
    }
    g_rules.retract.clear();
    for (auto& e : g_rules.out) {
        if (!IslandOn())
            break;
        if (Q.p.Open() && (e.group == L"wifi" || e.group == L"output"))
            continue;  // a Central já mostra a rede e a saída, e quase sempre foi ela quem trocou
        if (!g_fullscreen && !g_locked) {
            g_island.Publish(std::move(e), t);
            changed = true;
        } else if (e.kind == Notice::Alert) {
            g_heldLow = std::move(e);
        }
    }
    g_rules.out.clear();
    if (g_rules.readLink) {
        g_rules.readLink = false;
        LinkRefresh();
    }
    bool ask = false;
    for (auto& group : g_rules.DueAsks(t)) {
        if (g_island.Find(group))
            ask = true;
        else
            g_rules.StopAsking(group);  // o aviso já saiu: a carga não o traz de volta
    }
    if (ask)
        Job(LANE_DEVICES, [] {
            auto found = g_calls.batteries();
            NewsLater([found] { NoticeBattery(found); });
        });
    if (changed)
        IslandUpdate(true);
    if (ULONGLONG due = g_rules.Due(t))
        SetTimer(g_ctl, TIMER_NOTICE, (UINT)std::max<ULONGLONG>(due - t, 10), nullptr);
    else
        KillTimer(g_ctl, TIMER_NOTICE);
}

// A carga chegou: completa o aviso do aparelho, se ele ainda estiver aberto ou na fila.
static void NoticeBattery(const std::vector<std::pair<GUID, int>>& found) {
    std::map<std::wstring, int> levels;  // cada aparelho pode informar em vários nós
    for (auto& [id, level] : found) {
        std::wstring about = GuidText(id);
        if (about.empty())
            continue;
        auto [i, fresh] = levels.try_emplace(about, level);
        if (!fresh)
            i->second = std::min(i->second, level);
    }
    bool changed = false;
    auto apply = [&](IslandEvent& e) {
        auto i = levels.find(e.about);
        if (!e.group.starts_with(L"bt:") || e.dim || i == levels.end() || e.level == i->second)
            return;
        e.level = i->second;
        g_island.Keep(&e, GetTickCount64() + 2500);  // tempo para ler o anel
        changed = true;
    };
    if (g_island.now)
        apply(*g_island.now);
    for (auto& w : g_island.waiting)
        apply(w);
    if (changed)
        IslandUpdate(true);
}

static void RunNews() {
    std::vector<std::function<void()>> news;
    {
        std::lock_guard l(g_newsLock);
        news.swap(g_news);
    }
    for (auto& f : news)
        f();
    NoticeFlush();
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: notificações
//
// `NotificationChanged` não funciona sem pacote. O sinal é a janela de aviso do Windows
// aparecendo (ou mudando de altura, com outra já na tela): só então a lista é lida, e de
// novo a cada segundo enquanto ela estiver à vista. Com a janela escondida, nada acorda.
// Com o Não Perturbe o Windows não a mostra, e a ilha também não.

enum { INVITE_NONE, INVITE_SEEN, INVITE_YES, INVITE_NO };

NoteRules g_notes;
bool g_noteWatching, g_noteDue;
unsigned g_noteTurn;  // muda ao ligar e desligar: uma leitura antiga não vale
std::atomic<bool> g_noteAsked;
bool g_noteHidden;  // a ilha estava escondida (tela cheia ou bloqueada)
bool g_noteOk, g_noteQuiet;  // o que a última leitura disse
struct Handled {             // avisos em que a pessoa já agiu pela ilha
    std::vector<uint64_t> marks;
    ULONGLONG until;
};
std::vector<Handled> g_handled;

static void Launch(const std::wstring& what, PCWSTR verb);
static void FlightEnd();

// A opção manda; em "perguntar uma vez", vale a resposta dada no convite. Assim o convite
// nunca apaga o que foi escolhido nas opções.
static bool NotesOn() { return IslandOn() && (S.notes == L"on" || (S.notes == L"invite" && S.invite == INVITE_YES)); }

static DWORD NoteMs() {
    ULONG seconds = 5;  // a acessibilidade do Windows deixa a pessoa pedir mais tempo
    SystemParametersInfoW(SPI_GETMESSAGEDURATION, 0, &seconds, 0);
    return (DWORD)std::clamp<ULONGLONG>(seconds * 1000ull + 2000, 7000, 30000);
}

static void NotesArrived(const NoteList& list, unsigned turn);

// O número no Dock só precisa de quem mandou cada notificação: nada do que ela diz é lido.
static void BadgeNotes(const NoteList& list) {
    if (list.access == NoteList::Failed)
        return;
    std::map<uint32_t, std::wstring> now;
    if (list.access == NoteList::Allowed)
        for (auto& i : list.items) {
            auto old = g_noteApps.find(i.id);
            now[i.id] = old != g_noteApps.end() ? old->second : i.aumid;
        }
    if (now == g_noteApps)
        return;
    g_noteApps = std::move(now);
    BadgeApply();
}

// Uma leitura só para a contagem: não anuncia nada na ilha nem marca nada como visto.
static void BadgeRefresh() {
    static std::atomic<bool> asked;
    if (!S.badges || !D.win.hwnd || !g_noteWatching || g_fullscreen || g_locked || g_screenOff || asked.exchange(true))
        return;
    std::set<uint32_t> known;
    for (auto& [id, app] : g_noteApps)
        known.insert(id);
    Job(LANE_NOTE, [known, turn = g_noteTurn] {
        asked = false;
        auto list = std::make_shared<NoteList>(g_calls.notes(known, false, false, false));
        NewsLater([list, turn] {
            if (turn == g_noteTurn && NotesOn())
                BadgeNotes(*list);
        });
    });
}

static void BadgeForget() {
    if (g_noteApps.empty())
        return;
    g_noteApps.clear();
    BadgeApply();
}

static void NoteRefresh() {
    if (!NotesOn() || g_noteAsked.exchange(true))
        return;
    // A permissão só é pedida na primeira leitura depois de ligar.
    Job(LANE_NOTE, [known = g_notes.seen, ask = g_notes.baseline, content = !S.hideContent, marks = S.hideToast, turn = g_noteTurn] {
        g_noteAsked = false;
        auto list = std::make_shared<NoteList>(g_calls.notes(known, ask, content, marks));
        NewsLater([list, turn] { NotesArrived(*list, turn); });
    });
}

// Várias mensagens seguidas do sistema viram uma leitura só.
static void NoteSignal() {
    if (g_noteWatching && !g_noteDue) {
        g_noteDue = true;
        SetTimer(g_ctl, TIMER_NOTE, 40, nullptr);
    }
}

static void ToastWindow(HWND h, bool visible) {
    if (!g_noteWatching)
        return;
    if (visible) {
        g_toasts.insert(h);
        SetTimer(g_ctl, TIMER_NOTE_AGAIN, 1000, nullptr);
        NoteSignal();
    } else if (g_toasts.erase(h) && g_toasts.empty()) {
        KillTimer(g_ctl, TIMER_NOTE_AGAIN);
        ToastMoveOff();
    }
}

static void NoteAgain() {
    std::erase_if(g_toasts, [](HWND h) { return !IsWindowVisible(h) || IsCloaked(h); });
    if (!g_toasts.empty())
        return NoteRefresh();
    KillTimer(g_ctl, TIMER_NOTE_AGAIN);
    ToastMoveOff();
}

static void NoteRemove(PCWSTR group) {
    if (g_island.Remove([group](const IslandEvent& e) { return e.group == group; }, GetTickCount64()))
        IslandUpdate(true);
}

// A pessoa agiu neste aviso: o do Windows, se estiver escondido, não precisa voltar.
static void NoteHandled(uint32_t id) {
    ULONGLONG t = GetTickCount64();
    std::erase_if(g_handled, [t](const Handled& h) { return t >= h.until; });
    if (g_island.now)
        for (auto& n : g_island.now->cards)
            if (n->id == id && !n->marks.empty())
                g_handled.push_back({n->marks, t + 60000});
}

// A ilha está mostrando agora o aviso com estes textos? É o que a DLL pergunta antes de
// esconder o do Windows, e de novo enquanto o mantém escondido.
static bool VeilConfirm(const Veil::Ask& a, ULONGLONG t) {
    if (a.magic != Veil::kMagic || a.protocol != Veil::kProtocol || a.build != Veil::Build() || a.count > Veil::kMax)
        return false;
    if (!S.hideToast || !g_noteWatching || !g_noteOk || g_noteQuiet || g_fullscreen || g_locked || g_screenOff)
        return false;
    auto same = [&](const std::vector<uint64_t>& marks) {
        return !marks.empty() && std::all_of(marks.begin(), marks.end(), [&](uint64_t m) { return std::find(a.hash, a.hash + a.count, m) != a.hash + a.count; });
    };
    if (std::any_of(g_handled.begin(), g_handled.end(), [&](const Handled& h) { return t < h.until && same(h.marks); }))
        return true;
    // Só o que está à vista: a ilha na tela, sem painel aberto por cima dela.
    if (I.view != IslandView::Event || !g_island.now || !IsWindowVisible(I.win) || StartOpen() || Q.p.Open() || g_alert.Open())
        return false;
    const NoteCards& cards = g_island.now->cards;
    if (cards.empty())
        return false;
    if (NoteAlone(cards))
        return std::any_of(cards.begin(), cards.end(), [&](auto& c) { return same(c->marks); });
    auto rows = NoteRows(cards);
    return std::any_of(rows.begin(), rows.end(), [&](auto& r) { return same(r.card->marks); });
}

static void NoteDismiss(uint32_t id) {
    NoteHandled(id);
    Job(LANE_NOTE, [id] { g_calls.removeNote(id); });
    g_island.DropCards([id](const NoteCard& c) { return c.id == id; }, GetTickCount64());
    IslandUpdate(true);
    if (g_noteApps.erase(id))
        BadgeApply();
}

// Abre o app. A notificação sai da ilha, mas continua na central do Windows.
static void NoteOpen(uint32_t id) {
    if (!g_island.now)
        return;
    for (auto& n : g_island.now->cards)
        if (n->id == id) {
            NoteHandled(id);
            if (n->entry)
                Launch(n->entry->parse, nullptr);
            else  // sem identidade, não há o que abrir: a central mostra o aviso
                SendChord({VK_LWIN, 'N'});
            g_island.DropCards([id](const NoteCard& c) { return c.id == id; }, GetTickCount64());
            IslandUpdate(true);
            return;
        }
}

static void NoteCenter() {
    SendChord({VK_LWIN, 'N'});
    NoteRemove(L"note");
}

// Sem permissão: explica uma vez e deixa os avisos do Windows como estão.
static void NoteDenied() {
    if (Wh_GetIntValue(L"noteDeniedTold", 0) || g_fullscreen || g_locked || g_screenOff || !I.win)
        return;
    IslandEvent e;
    e.kind = Notice::Notification;
    e.group = L"denied";
    e.glyph = L"\uEA8F";
    e.title = Tr(L"Sem acesso às notificações", L"No access to notifications");
    e.text = Tr(L"O Windows não deixa o MacUI lê-las. Os avisos do Windows continuam como antes. A permissão fica em Configurações > Privacidade e segurança > Notificações.",
                L"Windows does not let MacUI read them. Windows notifications work as before. The permission is in Settings > Privacy & security > Notifications.");
    e.ok = Tr(L"Abrir Ajustes", L"Open Settings");
    e.no = Tr(L"Fechar", L"Close");
    e.act = [] {
        Launch(L"ms-settings:privacy-notifications", nullptr);
        NoteRemove(L"denied");
    };
    e.refuse = [] { NoteRemove(L"denied"); };
    e.ms = 30000;
    g_island.Publish(std::move(e), GetTickCount64());
    Wh_SetIntValue(L"noteDeniedTold", 1);
    IslandUpdate(true);
}

// Os ícones que ainda não foram carregados chegam depois do texto.
static void NoteIcons(const NoteCards& cards) {
    for (auto& n : cards)
        if (n->entry && !n->entry->icon && !n->entry->small)
            Job(LANE_NOTE, [app = n->entry, copy = *n->entry] {
                auto icon = LoadAppIcon(copy, 128);
                NewsLater([app, icon] {
                    app->small = icon;
                    IslandUpdate(true);
                });
            });
}

static void NotesArrived(const NoteList& list, unsigned turn) {
    if (turn != g_noteTurn || !NotesOn())
        return;
    if (list.access == NoteList::Allowed && Wh_GetIntValue(L"noteDeniedTold", 0)) {
        Wh_SetIntValue(L"noteDeniedTold", 0);  // permitido: se um dia for negado, explica de novo
        NoteRemove(L"denied");
    }
    g_noteOk = list.access == NoteList::Allowed;
    g_noteQuiet = list.quiet;
    BadgeNotes(list);
    ULONGLONG t = GetTickCount64();
    std::vector<uint32_t> gone;
    auto fresh = g_notes.Take(list, g_fullscreen || g_locked || g_screenOff, t, gone);
    if (list.access == NoteList::Denied)
        return NoteDenied();
    bool changed = !gone.empty() && g_island.DropCards([&](const NoteCard& c) { return std::find(gone.begin(), gone.end(), c.id) != gone.end(); }, t);
    if (!fresh.empty()) {
        IslandEvent e;
        e.kind = Notice::Notification;
        e.group = L"note";
        for (auto i = fresh.rbegin(); i != fresh.rend(); ++i) {
            auto n = std::make_shared<NoteCard>();
            n->id = i->id;
            n->aumid = i->aumid;
            n->marks = i->marks;
            n->entry = i->aumid.empty() ? nullptr : FindAumid(i->aumid);
            n->app = !i->app.empty() ? i->app : n->entry ? n->entry->name : std::wstring();
            if (!S.hideContent) {
                n->title = i->title;
                n->text = i->text;
            }
            e.cards.push_back(std::move(n));
        }
        NoteCards added = e.cards;
        e.ms = NoteMs() + (added.size() > 1 || g_island.Find(L"note") ? 2000 : 0);
        g_island.Publish(std::move(e), t);
        NoteIcons(added);
        changed = true;
    }
    if (changed)
        IslandUpdate(true);
}

// Liga ou desliga conforme a opção e o convite, e desfaz o que não vale mais.
static void NotesApply() {
    const bool on = NotesOn();
    // A DLL, dentro do ShellExperienceHost, só consegue perguntar com a opção ligada.
    if (g_ctl)
        ChangeWindowMessageFilterEx(g_ctl, WM_COPYDATA, on && S.hideToast ? MSGFLT_ALLOW : MSGFLT_RESET, nullptr);
    if (S.notes != L"invite" || !IslandOn())
        NoteRemove(L"invite");
    if (S.hideContent && g_island.DropCards([](const NoteCard& c) { return !NoteBare(c); }, GetTickCount64()))
        IslandUpdate(true);
    if (on == g_noteWatching)
        return;
    g_noteWatching = on;
    g_noteTurn++;
    g_noteAsked = g_noteDue = g_noteOk = false;
    g_handled.clear();
    g_notes = {};  // o que já existe ao ligar não é notícia
    g_toasts.clear();
    BadgeForget();
    KillTimer(g_ctl, TIMER_NOTE);
    KillTimer(g_ctl, TIMER_NOTE_AGAIN);
    g_calls.watchToasts(on);
    if (on) {
        NoteRefresh();
    } else {
        NoteRemove(L"note");
        NoteRemove(L"denied");
    }
}

static void NotesStop() {
    if (g_noteWatching)
        g_calls.watchToasts(false);
    g_noteWatching = g_noteDue = g_noteOk = false;
    g_handled.clear();
    g_noteAsked = false;
    g_noteTurn++;
    g_notes = {};
    g_toasts.clear();
    BadgeForget();
    if (g_ctl)
        for (UINT id : {TIMER_NOTE, TIMER_NOTE_AGAIN, TIMER_INVITE})
            KillTimer(g_ctl, id);
    g_island.Remove([](const IslandEvent& e) { return e.kind == Notice::Notification; }, GetTickCount64());
}

// Algo pode ter chegado sem ser visto: a próxima leitura só anota.
static void NotesAbsorb() {
    if (!g_noteWatching)
        return;
    g_notes.baseline = true;
    g_noteAsked = false;
    NoteRefresh();
}

static void InviteSave(int answer) {
    S.invite = answer;
    Wh_SetIntValue(L"noteInvite", answer);
}

static void InviteAnswer(int answer) {
    InviteSave(answer);
    NoteRemove(L"invite");
    NotesApply();
}

// O convite, uma única vez: só quando há alguém olhando.
static void NoteInvite() {
    if (S.notes != L"invite" || S.invite != INVITE_NONE || !IslandOn() || !I.win || g_fullscreen || g_locked || g_screenOff || GetTickCount64() < g_inviteFrom ||
        StartOpen() || Q.p.Open() || g_alert.Open() || g_island.now || g_island.expanded || !g_calls.present())
        return;
    IslandEvent e;
    e.kind = Notice::Notification;
    e.group = L"invite";
    e.glyph = L"\uEA8F";
    e.title = Tr(L"Notificações na ilha", L"Notifications in the island");
    e.text = Tr(L"Para mostrá-las aqui, o MacUI passa a ler o app, o título e o texto das notificações do Windows. Nada é guardado nem sai do computador. Dá para mudar nas opções do mod.",
                L"To show them here, MacUI will read the app, title and text of your Windows notifications. Nothing is stored or leaves the computer. You can change this in the mod settings.");
    e.ok = Tr(L"Ativar", L"Turn On");
    e.no = Tr(L"Agora não", L"Not Now");
    e.act = [] { InviteAnswer(INVITE_YES); };
    e.refuse = [] { InviteAnswer(INVITE_NO); };
    e.ms = 30000;
    g_island.Publish(std::move(e), GetTickCount64());
    IslandUpdate(true);
    SetTimer(g_ctl, TIMER_INVITE, 5000, nullptr);
}

// Ficou alguns segundos à vista: conta como visto, mesmo sem resposta. Coberto pelo volume
// ou outro aviso, olha de novo depois.
static void InviteShown() {
    const bool shown = I.view == IslandView::Event && g_island.now && g_island.now->group == L"invite";
    if (!shown && g_island.Find(L"invite"))
        return;
    KillTimer(g_ctl, TIMER_INVITE);
    if (shown && S.invite == INVITE_NONE)
        InviteSave(INVITE_SEEN);
}

static void NoticeSleep() {
    g_rules.Sleep();
    NoticeFlush();
}

static void NoticeWake() {
    ULONGLONG t = GetTickCount64();
    g_rules.Wake(t);
    g_notes.quietUntil = t + kWakeQuiet;
    NotesAbsorb();
    NoticeFlush();
}

// A tela cheia ou o bloqueio começaram ou acabaram. Antes de IslandUpdate.
static void NoticeVisibility() {
    ULONGLONG t = GetTickCount64();
    // Também é chamada a cada troca de janela: o que interessa é a volta da tela cheia ou bloqueada.
    const bool back = g_noteHidden && !g_fullscreen && !g_locked;
    g_noteHidden = g_fullscreen || g_locked;
    if (g_fullscreen || g_locked) {
        g_island.Remove([](const IslandEvent& e) {
            if (e.kind == Notice::Alert)
                g_heldLow = e;
            return e.kind != Notice::User;
        }, t);
    } else {
        if (g_heldLow) {
            if (IslandOn() && !g_rules.plugged)
                g_island.Publish(std::move(*g_heldLow), t);
            g_heldLow.reset();
        }
        if (back)
            NotesAbsorb();  // o que chegou na tela cheia ou bloqueada fica só na central
    }
}

static void OutputSeen() {
    AudioEnd o;
    if (IslandOn() && S.islandConnections && g_calls.output(o))
        g_rules.Output(o, GetTickCount64());
}

// Liga e desliga as vigias conforme as opções, e anota o estado atual como ponto de partida.
static void SensesApply() {
    ULONGLONG t = GetTickCount64();
    g_rules.Power(B.battery, B.charging, t);
    g_rules.Radio(B.bt);
    bool bt = IslandOn() && S.islandBluetooth;
    if (bt != g_btWatching) {
        g_btWatching = bt;
        Job(LANE_BT, [bt] { g_calls.watchDevices(bt); });
        if (!bt)
            g_rules.ends.clear(), g_rules.devs.clear();
    }
    if (IslandOn() && S.islandConnections) {
        OutputSeen();
        LinkRefresh();
    } else {
        g_rules.haveOutput = g_rules.haveLink = false;
        g_rules.drives.clear();
    }
    NotesApply();
    NoticeFlush();
}

// Depois de StopWorkers, como o resto de StopNotices.
static void SensesStop() {
    if (g_ctl)
        KillTimer(g_ctl, TIMER_NOTICE);
    NotesStop();
    g_btWatching = false;
    try {
        g_calls.watchDevices(false);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Vigia do Bluetooth: %08X", (int)e.code());
    }
    std::lock_guard l(g_newsLock);
    g_news.clear();
    g_linkAsked = false;
    g_rules = {};
    g_heldLow.reset();
}

// Uma unidade apareceu ou saiu. `mask`: um bit por letra.
static void VolumesChanged(DWORD mask, bool arrived) {
    if (!IslandOn() || !S.islandConnections)
        return;
    for (int i = 0; i < 26; i++) {
        if (!(mask >> i & 1))
            continue;
        wchar_t letter = (wchar_t)(L'A' + i);
        if (!arrived) {
            g_rules.DriveOut(letter, GetTickCount64());
        } else {
            Job(LANE_DRIVE, [letter] {
                std::wstring label;
                if (g_calls.drive(letter, label))
                    NewsLater([letter, label] { g_rules.DriveIn(letter, label, GetTickCount64()); });
            });
        }
    }
    NoticeFlush();
}

// Os avisos do sistema passam por aqui, vindos de Publish. Mudança de volume feita por
// outro app não abre nada: só atualiza o indicador que já estiver aberto.
static void IslandNews(unsigned news) {
    if (news & (NEWS_VOLUME | NEWS_OUTPUT) && I.view == IslandView::Event && Indicating(L"volume"))
        IslandUpdate(true);
    if (news & NEWS_POWER)
        g_rules.Power(B.battery, B.charging, GetTickCount64());
    if (news & NEWS_BLUETOOTH)
        g_rules.Radio(B.bt);
    if (news & NEWS_OUTPUT)
        OutputSeen();
    if (news & NEWS_NETWORK)
        LinkRefresh();
    if (news & (NEWS_POWER | NEWS_BLUETOOTH | NEWS_OUTPUT))
        NoticeFlush();
}

// Um painel ou menu vai abrir: o cartão fecha, e o indicador também se for a Central.
static void IslandYield(bool volumeToo) {
    bool indicator = volumeToo && (Indicating(L"volume") || Indicating(L"brightness"));
    if (!g_island.expanded && !indicator)
        return;
    ULONGLONG t = GetTickCount64();
    if (indicator)
        g_island.Dismiss(t);
    g_island.Expand(false, t);
    KillTimer(g_ctl, TIMER_ISLAND_HOVER);
    IslandUpdate(false);
}

// O mouse parado sobre a ilha abre o cartão; saindo, ele fecha.
static void IslandHoverTimer() {
    KillTimer(g_ctl, TIMER_ISLAND_HOVER);
    ULONGLONG t = GetTickCount64();
    if (g_island.hover && I.view == IslandView::Compact)
        g_island.Expand(true, t);
    else if (!g_island.hover && g_island.expanded)
        g_island.Expand(false, t);
    else
        return;
    IslandUpdate(false);
}

// Ponto do mouse em DIP dentro do conteúdo.
static D2D1_POINT_2F IslandPoint(LPARAM l) {
    const Rect& r = I.layers[I.front].rect;
    return {(I.hit.left + GET_X_LPARAM(l) - I.pos.x - r.left) / g_scale, (I.hit.top + GET_Y_LPARAM(l) - I.pos.y - r.top) / g_scale};
}

static int IslandHit(D2D1_POINT_2F p) {
    for (int i = 0; i < (int)I.regs.size(); i++)
        if (Inside(I.regs[i].r, p.x, p.y))
            return i;
    return -1;
}

static LRESULT IslandProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            D2D1_POINT_2F p = IslandPoint(l);
            if (I.dragging) {
                if (!I.regs.empty() && I.regs[0].drag) {
                    const Rect& r = I.regs[0].r;
                    I.regs[0].drag(std::clamp((p.x - r.left) / (r.right - r.left), 0.f, 1.f));
                }
                return 0;
            }
            if (!g_island.hover) {
                g_island.Hover(true, GetTickCount64());
                IslandTimer();
                KillTimer(g_ctl, TIMER_ISLAND_HOVER);
                if (I.view == IslandView::Compact)
                    SetTimer(g_ctl, TIMER_ISLAND_HOVER, 450, nullptr);
            }
            if (int i = IslandHit(p); i != I.hot) {
                I.hot = i;
                if (I.view != IslandView::Compact)
                    IslandUpdate(true);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (I.dragging)
                return 0;
            g_island.Hover(false, GetTickCount64());
            IslandTimer();
            KillTimer(g_ctl, TIMER_ISLAND_HOVER);
            if (g_island.expanded)
                SetTimer(g_ctl, TIMER_ISLAND_HOVER, 350, nullptr);
            if (I.hot >= 0) {
                I.hot = -1;
                if (I.view != IslandView::Compact)
                    IslandUpdate(true);
            }
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            D2D1_POINT_2F p = IslandPoint(l);
            int i = IslandHit(p);
            if (i >= 0 && I.regs[i].drag) {
                I.dragging = true;
                SetCapture(h);
                const Rect& r = I.regs[i].r;
                I.regs[i].drag(std::clamp((p.x - r.left) / (r.right - r.left), 0.f, 1.f));
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (I.dragging) {
                I.dragging = false;
                ReleaseCapture();
                return 0;
            }
            ULONGLONG t = GetTickCount64();
            if (I.view == IslandView::Compact) {  // o cartão abre com o mouse parado; o clique vai ao app
                RunLater(IslandOpenPlayer);
            } else if (I.view == IslandView::Event && g_island.now && (!g_island.now->cards.empty() || g_island.now->ok)) {
                if (int i = IslandHit(IslandPoint(l)); i >= 0 && I.regs[i].click)
                    RunLater(I.regs[i].click);
            } else if (I.view == IslandView::Event) {
                if (int i = IslandHit(IslandPoint(l)); i >= 0 && I.regs[i].click)
                    RunLater(I.regs[i].click);  // o botão do aviso
                g_island.Dismiss(t);            // tira o aviso da frente do app
                IslandUpdate(false);
            } else if (int i = IslandHit(IslandPoint(l)); i >= 0 && I.regs[i].click) {
                RunLater(I.regs[i].click);
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            I.dragging = false;
            return 0;
        case WM_MOUSEWHEEL:
            if (I.view == IslandView::Event && Indicating(L"volume"))
                SetVolume(std::max(0, B.volume) / 100.f + GET_WHEEL_DELTA_WPARAM(w) / 120.f * .02f);
            else if (I.view == IslandView::Event && Indicating(L"brightness"))
                DragIndicator(g_brightShown / 100.f + GET_WHEEL_DELTA_WPARAM(w) / 120.f * .02f);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void IslandTheme() {
    if (!I.shape)
        return;
    // Preta nos dois modos; com um tema de contraste, o fundo dele com o contorno do texto.
    I.shape.FillBrush(G->comp.CreateColorBrush(Opaque(g_hc.on ? g_hc.window.load() : 0)));
    // Sobre um fundo escuro, um fio claro separa o preto do que está atrás.
    I.shape.StrokeBrush(G->comp.CreateColorBrush(g_hc.on ? Opaque(g_hc.text) : winrt::Windows::UI::Color{(BYTE)(T.dark ? 40 : 22), 255, 255, 255}));
}

static void CreateIsland() {
    if (!IslandOn())
        return;
    int monW = g_mon.right - g_mon.left;
    I.top = (int)(kIslandTop * g_scale + .5f);
    I.W = (int)((kIslandCard + 40) * g_scale);
    I.W += (monW - I.W) & 1;
    I.H = I.top + (int)((std::max(kIslandCardH, kNoteTall) + 16) * g_scale);
    I.pos = {g_mon.left + (monW - I.W) / 2, g_mon.top};
    RECT r{I.pos.x, I.pos.y, I.pos.x + I.W, I.pos.y + I.H};
    I.win = MakeWindow(L"MacUI.Island", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, r);
    auto& c = G->comp;
    winrt::check_hresult(c.as<ICompDesktopInterop>()->CreateDesktopWindowTarget(I.win, TRUE, winrt::put_abi(I.target)));
    I.root = c.CreateContainerVisual();
    I.body = c.CreateContainerVisual();
    I.back = c.CreateShapeVisual();
    I.geo = c.CreateRoundedRectangleGeometry();
    I.anim = c.CreatePropertySet();
    I.anim.InsertVector2(L"Size", {0, 0});
    I.shape = c.CreateSpriteShape(I.geo);
    I.shape.StrokeThickness(std::max(1.f, floorf(g_scale)));
    IslandTheme();
    I.back.Size({(float)I.W, (float)I.H});
    I.back.Shapes().Append(I.shape);
    I.body.Size({(float)I.W, (float)I.H});
    I.body.Clip(c.CreateGeometricClip(I.geo));  // o conteúdo nunca sai da forma
    for (auto& l : I.layers) {
        l.vis = c.CreateSpriteVisual();
        l.vis.Opacity(0);
        for (auto& b : l.bars) {
            b = c.CreateSpriteVisual();
            l.vis.Children().InsertAtTop(b);
        }
        I.body.Children().InsertAtTop(l.vis);
    }
    I.root.Children().InsertAtTop(I.back);
    I.root.Children().InsertAtTop(I.body);
    I.root.Opacity(0);
    I.target.Root(I.root);
    for (auto& l : I.layers) {
        l.surf.Draw(1, 1, 1, [](Canvas&) {});
        l.vis.Brush(c.CreateSurfaceBrush(l.surf.s));
    }
    // Alfa 1: invisível, mas ainda recebe o mouse.
    I.input = MakeWindow(L"MacUI.IslandInput", SafeProc<IslandProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, {0, 0, 1, 1});
    SetLayeredWindowAttributes(I.input, 0, 1, LWA_ALPHA);
    IslandShape(IslandSize(IslandView::Hidden), false);
    g_island.hover = false;
    // Recriada no meio de uma atividade, volta direto ao estado dela, sem animação.
    ULONGLONG t = GetTickCount64();
    g_island.Advance(t);
    if (IslandView v = g_fullscreen || g_locked ? IslandView::Hidden : g_island.View(t, S.islandAlways); v != IslandView::Hidden) {
        I.view = v;
        I.key = IslandKey(v);
        IslandPaint(v);
        I.layers[I.front].vis.Opacity(1);
        I.root.Opacity(1);
        IslandShape(IslandSize(v), false);
        ShowWindow(I.win, SW_SHOWNOACTIVATE);
        IslandHitArea();
        IslandWave();
    }
    IslandTimer();
}

static void DestroyIsland() {
    FlightEnd();
    if (g_ctl)
        for (UINT id : {TIMER_ISLAND, TIMER_ISLAND_HOVER, TIMER_ISLAND_SHAPE, TIMER_NOTE_WIPE})
            KillTimer(g_ctl, id);
    HWND win = I.win, input = I.input;
    if (I.target)
        I.target.Close();
    I = Isle();
    if (input)
        DestroyWindow(input);
    if (win)
        DestroyWindow(win);
}

// Desligada nas opções: para de vigiar a mídia e esquece o que havia.
static void IslandForget() {
    g_island = {};
    g_heldLow.reset();
    g_track = {};
    if (g_working)
        Job(LANE_MEDIA, [] { g_calls.watchMedia(false); });
}
