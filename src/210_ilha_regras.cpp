////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o que vale a pena avisar
//
// Aparelhos, energia, rede, brilho e unidades mandam observações, muitas vezes repetidas
// ou fora de ordem. Aqui se decide o que é uma mudança que a pessoa precisa ver. Como a
// fila, não tem janelas nem relógio: quem chama informa a hora, em milissegundos.

constexpr DWORD kStartQuiet = 5000;    // na partida, o que se descobre não é mudança
constexpr DWORD kWakeQuiet = 10000;    // nem logo depois de acordar
constexpr DWORD kWakeLink = 20000;     // o Wi-Fi demora mais a voltar
constexpr DWORD kReturn = 30000;       // quem estava antes do repouso pode voltar sem aviso
constexpr DWORD kBtHold = 4000;        // uma desconexão espera: reconectar na hora não é notícia
constexpr DWORD kPlugHold = 8000;      // um carregador com mau contato avisa uma vez
constexpr DWORD kOutputSettle = 1500;  // a saída de som pode trocar duas vezes seguidas
constexpr DWORD kOutputBt = 3000;      // com um fone no meio, o aviso dele vem primeiro
constexpr DWORD kOutputMerge = 12000;  // saída e aparelho mudando juntos são um aviso só
constexpr DWORD kLinkUp = 2000, kLinkDown = 6000;  // trocar de ponto de acesso não é notícia
constexpr DWORD kPowerSettle = 3000;   // ao trocar de fonte, o brilho muda sozinho
constexpr DWORD kBatteryAsk[] = {800, 1500, 2500, 2500};  // a carga pode demorar a chegar

// Uma notícia da vigia dos aparelhos Bluetooth, que tem uma lista clássica e outra de
// baixa energia.
struct BtSignal {
    enum Kind { Added, Updated, Removed, Listed, Reset };  // Listed: a lista inicial acabou
    Kind kind = Added;
    bool le = false;
    std::wstring id;
    std::optional<bool> on, paired;
    std::optional<GUID> container;  // o mesmo nas duas listas, para o mesmo aparelho
    std::wstring name;
    PCWSTR glyph = nullptr;
};

struct WifiLink {
    bool connected = false;
    std::wstring name;
};
struct AudioEnd {
    std::wstring id, name;
    GUID container{};  // o mesmo do aparelho Bluetooth, quando a saída é um fone
    PCWSTR glyph = L"\uE7F5";
};

static std::wstring GuidText(const GUID& g) {
    WCHAR b[40]{};
    if (!IsEqualGUID(g, GUID{}))
        StringFromGUID2(g, b, 40);
    return b;
}

// Só abre a pasta no Explorador: nada do que a unidade trouxer é executado.
static void OpenDrive(wchar_t letter) {
    WCHAR windows[MAX_PATH]{};
    GetWindowsDirectoryW(windows, MAX_PATH);
    const wchar_t root[] = {letter, L':', L'\\', 0};
    Open(std::wstring(windows) + L"\\explorer.exe", root);
}

struct NoticeRules {
    // O que sai: avisos novos, avisos que deixaram de valer e perguntas pela bateria.
    std::vector<IslandEvent> out;
    std::vector<std::pair<std::wstring, std::wstring>> retract;  // grupo (começo) e, se houver, de quem
    struct Ask {
        std::wstring group;
        ULONGLONG at;
        size_t step;
    };
    std::vector<Ask> asks;
    bool readLink = false;  // hora de reler o Wi-Fi
    // As opções.
    bool showBt = true, showPower = true, showOther = true;

    bool asleep = false;  // suspenso ou com a tela apagada
    ULONGLONG quietUntil = 0, woke = 0;
    bool Quiet(ULONGLONG t) const { return asleep || t < quietUntil; }
    bool Back(ULONGLONG t) const { return woke && t < woke + kReturn; }

    void Start(ULONGLONG t) { quietUntil = t + kStartQuiet; }

    void Sleep() {
        if (!asleep)
            sleptWith = output.id;
        asleep = true;
        for (auto& [key, d] : devs) {
            d.sleeping |= d.shown;
            if (d.offAt)
                d.shown = false, d.offAt = 0;
        }
        outNext.reset();
        linkNext.reset();
        plugHold = 0;
        asks.clear();
    }

    void Wake(ULONGLONG t) {
        asleep = false;
        woke = t;
        quietUntil = t + kWakeQuiet;
        linkQuiet = linkRead = t + kWakeLink;
        adopt = true;
    }

    // --- Bluetooth -----------------------------------------------------------------
    // O mesmo fone aparece nas duas listas. Vale o aparelho: conectado em qualquer uma.
    struct End {
        std::wstring key, name;
        bool on = false, paired = false, le = false;
        PCWSTR glyph = nullptr;
        GUID container{};
    };
    struct Dev {
        bool shown = false;     // o que a pessoa já sabe
        bool sleeping = false;  // estava conectado antes do repouso
        ULONGLONG offAt = 0;    // uma desconexão esperando confirmação
        ULONGLONG changed = 0;
        std::wstring name;
        PCWSTR glyph = nullptr;
        GUID container{};
    };
    std::map<std::wstring, End> ends;
    std::map<std::wstring, Dev> devs;
    bool listed[2]{};
    bool radio = true;

    void Bluetooth(const BtSignal& s, ULONGLONG t) {
        if (s.kind == BtSignal::Listed) {
            listed[s.le] = true;
            return;
        }
        if (s.kind == BtSignal::Reset) {  // a vigia recomeçou: a lista nova não é notícia
            listed[s.le] = false;
            std::erase_if(ends, [&](auto& e) { return e.second.le == s.le; });
            return;
        }
        std::wstring id = (s.le ? L"L" : L"C") + s.id;
        if (s.kind != BtSignal::Added && !ends.contains(id))
            return;
        End& e = ends[id];
        e.le = s.le;
        if (s.on)
            e.on = *s.on;
        if (s.paired)
            e.paired = *s.paired;
        if (s.container)
            e.container = *s.container;
        if (!s.name.empty())
            e.name = s.name;
        if (s.glyph)
            e.glyph = s.glyph;
        if (s.kind == BtSignal::Removed)
            e.on = e.paired = false;
        std::wstring before = e.key;
        e.key = GuidText(e.container);
        if (e.key.empty())
            e.key = id;
        std::wstring key = e.key;
        Dev& d = devs[key];
        d.container = e.container;
        // Vale o nome e o ícone da lista clássica; a outra completa o que faltar.
        if (d.name.empty() || !e.le)
            d.name = e.name;
        if (e.glyph && (!d.glyph || !wcscmp(d.glyph, L"\uE702") || (!e.le && wcscmp(e.glyph, L"\uE702"))))
            d.glyph = e.glyph;
        if (s.kind == BtSignal::Removed)
            ends.erase(id);
        if (!before.empty() && before != key)
            Union(before, t, true);
        Union(key, t, !listed[s.le]);
    }

    void Radio(bool on) {
        radio = on;
        if (on)
            return;
        for (auto& [key, d] : devs)
            if (d.offAt)
                d.shown = false, d.offAt = 0;
        Retract(L"bt:");  // desligar o rádio não é uma fila de despedidas
    }

    // --- Energia e brilho ----------------------------------------------------------
    bool powerSeen = false, plugged = false, told = false, low20 = false, low10 = false;
    int battery = -1, bright = -1;
    ULONGLONG plugHold = 0, powerAt = 0, brightAt = 0;

    void Power(int level, bool ac, ULONGLONG t) {
        bool changed = powerSeen && ac != plugged;
        plugged = ac;
        battery = level;
        if (changed) {
            powerAt = t;
            if (brightAt && t - brightAt < 1500)  // o brilho mudou por causa da troca
                Retract(L"brightness");
        }
        if (!powerSeen) {
            powerSeen = true;
            told = ac;
            low20 = !ac && level >= 0 && level <= 20;
            low10 = !ac && level >= 0 && level <= 10;
            return;
        }
        if (level < 0)  // sem bateria, não há o que dizer
            return;
        // Cada limite avisa uma vez por descarga. Volta a valer com a carga acima dele.
        if (level > 25 || (ac && level > 20))
            low20 = false;
        if (level > 15 || (ac && level > 10))
            low10 = false;
        if (ac)
            Retract(L"low");
        if (Quiet(t)) {  // um limite cruzado agora avisa depois do silêncio
            told = ac;
            plugHold = 0;
            return;
        }
        bool low = false;
        if (!ac && level <= 10 && !low10)
            low = low10 = low20 = true;
        else if (!ac && level <= 20 && !low20)
            low = low20 = true;
        if (low) {
            Retract(L"power");
            if (showPower) {
                IslandEvent e;
                e.kind = Notice::Alert;
                e.group = L"low";
                e.title = Tr(L"Bateria fraca", L"Low battery");
                e.text = Tr(L"Ligue o carregador", L"Plug in the charger");
                e.glyph = L"\uE7BA";
                e.level = level;
                e.warn = true;
                e.ms = 8000;
                out.push_back(std::move(e));
            }
            told = ac;
        }
        if (changed) {
            if (t >= plugHold && ac != told)
                Plug();
            plugHold = t + kPlugHold;
        }
    }

    // O brilho guardado pelo Windows mudou. Devolve se foi a pessoa que mudou.
    bool Brightness(int level, bool ac, ULONGLONG t) {
        bool first = bright < 0, same = level == bright;
        bright = level;
        if (first || same)
            return false;
        if (ac != plugged)  // a fonte está trocando e o aviso dela ainda não chegou
            powerAt = t;
        if (Quiet(t) || (powerAt && t < powerAt + kPowerSettle))
            return false;
        brightAt = t;
        return true;
    }

    // --- Saída de som --------------------------------------------------------------
    AudioEnd output;
    std::optional<AudioEnd> outNext;
    ULONGLONG outAt = 0, outSeen = 0;  // quando avisar e quando a troca aconteceu
    std::wstring sleptWith;
    bool haveOutput = false;

    void Output(const AudioEnd& o, ULONGLONG t) {
        if (o.id.empty())
            return;
        if (!haveOutput || o.id == output.id) {
            haveOutput = true;
            output = o;
            outNext.reset();
            return;
        }
        if (outNext && outNext->id == o.id)
            return;
        outNext = o;
        outSeen = t;
        outAt = t + (KnownBt(o.container) || KnownBt(output.container) ? kOutputBt : kOutputSettle);
    }

    // --- Wi-Fi ---------------------------------------------------------------------
    WifiLink link;
    std::optional<WifiLink> linkNext;
    ULONGLONG linkAt = 0, linkQuiet = 0, linkRead = 0;
    bool haveLink = false, adopt = false;

    void Link(const WifiLink& l, ULONGLONG t) {
        if (!haveLink) {
            haveLink = true;
            link = l;
            return;
        }
        if (asleep)
            return;
        if (t < linkQuiet) {  // voltando do repouso: a rede ainda está se ajeitando
            if (l.connected)
                link = l, adopt = false;
            linkNext.reset();
            return;
        }
        if (adopt || t < quietUntil) {
            adopt = false;
            link = l;
            linkNext.reset();
            return;
        }
        if (l.connected == link.connected && (!l.connected || l.name.empty() || l.name == link.name)) {
            linkNext.reset();
            return;
        }
        if (linkNext && linkNext->connected == l.connected && linkNext->name == l.name)
            return;
        linkNext = l;
        linkAt = t + (l.connected ? kLinkUp : kLinkDown);
    }

    // --- Unidades removíveis -------------------------------------------------------
    struct Drive {
        bool gone = false, slept = false;
    };
    std::map<wchar_t, Drive> drives;

    void DriveIn(wchar_t letter, const std::wstring& label, ULONGLONG t) {
        auto i = drives.find(letter);
        bool back = i != drives.end() && (!i->second.gone || (i->second.slept && Back(t)));
        drives[letter] = {};
        if (back || Quiet(t) || !showOther)
            return;
        IslandEvent e;
        e.kind = Notice::Device;
        e.group = L"usb";
        e.title = label.empty() ? std::wstring(Tr(L"Unidade USB", L"USB drive")) : label;
        e.text = std::wstring(Tr(L"Unidade ", L"Drive ")) + letter + Tr(L": conectada", L": connected");
        e.glyph = L"\uE88E";
        e.about = letter;
        e.ms = 6000;
        e.act = [letter] { OpenDrive(letter); };
        out.push_back(std::move(e));
    }

    void DriveOut(wchar_t letter, ULONGLONG t) {
        if (Quiet(t))
            drives[letter] = {true, true};
        else
            drives.erase(letter);
        Retract(L"usb", std::wstring(1, letter));
    }

    // --- O que vence com o tempo ---------------------------------------------------
    void Advance(ULONGLONG t) {
        for (auto& [key, d] : devs) {
            if (!d.offAt || t < d.offAt + kBtHold)
                continue;
            d.offAt = 0;
            d.shown = false;
            if (!Quiet(t) && radio)
                Device(key, d, false, t);
        }
        if (plugHold && t >= plugHold) {
            plugHold = 0;
            if (plugged != told && !Quiet(t) && battery >= 0)
                Plug();
        }
        if (outNext && t >= outAt) {
            AudioEnd before = std::move(output);
            output = std::move(*outNext);
            outNext.reset();
            bool silent = Quiet(t) || (output.id == sleptWith && Back(t));
            if (!silent && showOther && !(showBt && (RecentBt(output.container, outSeen) || RecentBt(before.container, outSeen)))) {
                IslandEvent e;
                e.kind = Notice::Device;
                e.group = L"output";
                e.title = Tr(L"Saída de som", L"Sound output");
                e.text = output.name;
                e.glyph = output.glyph;
                e.about = GuidText(output.container) + GuidText(before.container);
                out.push_back(std::move(e));
            }
        }
        if (linkNext && t >= linkAt) {
            WifiLink before = std::move(link);
            link = std::move(*linkNext);
            linkNext.reset();
            if (!Quiet(t) && showOther) {
                IslandEvent e;
                e.kind = Notice::Device;
                e.group = L"wifi";
                e.title = link.connected ? Tr(L"Wi-Fi conectado", L"Wi-Fi connected") : Tr(L"Wi-Fi desconectado", L"Wi-Fi disconnected");
                e.text = link.connected ? link.name : before.name;
                e.glyph = link.connected ? L"\uE701" : L"\uEB5E";
                e.dim = !link.connected;
                out.push_back(std::move(e));
            }
        }
        if (linkRead && t >= linkRead) {
            linkRead = 0;
            readLink = true;
        }
    }

    // As perguntas pela bateria que venceram, já remarcadas.
    std::vector<std::wstring> DueAsks(ULONGLONG t) {
        std::vector<std::wstring> due;
        for (auto& a : asks)
            if (t >= a.at) {
                due.push_back(a.group);
                a.at = a.step < std::size(kBatteryAsk) ? t + kBatteryAsk[a.step] : 0;
                a.step++;
            }
        std::erase_if(asks, [](const Ask& a) { return !a.at; });
        return due;
    }

    void StopAsking(const std::wstring& group) {
        std::erase_if(asks, [&](const Ask& a) { return a.group == group; });
    }

    // Quando chamar Advance outra vez, ou 0.
    ULONGLONG Due(ULONGLONG t) const {
        ULONGLONG due = 0;
        auto at = [&](ULONGLONG v) {
            v = std::max(v, t + 1);
            if (!due || v < due)
                due = v;
        };
        for (auto& [key, d] : devs)
            if (d.offAt)
                at(d.offAt + kBtHold);
        for (ULONGLONG v : {plugHold, outNext ? outAt : 0, linkNext ? linkAt : 0, linkRead})
            if (v)
                at(v);
        for (auto& a : asks)
            at(a.at);
        return due;
    }

private:
    // Um aviso novo pode tornar outro, ainda na fila ou a caminho, sem sentido.
    void Retract(const std::wstring& group, const std::wstring& about = {}) {
        retract.push_back({group, about});
        std::erase_if(out, [&](const IslandEvent& e) { return Matches(e, group, about); });
    }

public:
    static bool Matches(const IslandEvent& e, const std::wstring& group, const std::wstring& about) {
        return e.group.starts_with(group) && (about.empty() || e.about.find(about) != std::wstring::npos);
    }

private:
    bool KnownBt(const GUID& c) const {
        if (IsEqualGUID(c, GUID{}))
            return false;
        return std::any_of(devs.begin(), devs.end(), [&](auto& d) { return IsEqualGUID(d.second.container, c); });
    }
    bool RecentBt(const GUID& c, ULONGLONG t) const {
        if (IsEqualGUID(c, GUID{}))
            return false;
        return std::any_of(devs.begin(), devs.end(), [&](auto& d) {
            // O aparelho pode avisar antes ou depois da troca de saída.
            return IsEqualGUID(d.second.container, c) && d.second.changed && std::abs((LONGLONG)(t - d.second.changed)) < (LONGLONG)kOutputMerge;
        });
    }

    // Junta as duas listas de um aparelho. `baseline`: é a lista inicial, não é notícia.
    void Union(const std::wstring& key, ULONGLONG t, bool baseline) {
        auto i = devs.find(key);
        if (i == devs.end())
            return;
        Dev& d = i->second;
        bool on = std::any_of(ends.begin(), ends.end(), [&](auto& e) { return e.second.key == key && e.second.on && e.second.paired; });
        if (baseline) {
            d.shown = on;
            d.offAt = 0;
        } else if (on) {
            d.offAt = 0;
            if (d.shown)
                return;
            d.shown = true;
            d.changed = t;
            bool silent = Quiet(t) || (d.sleeping && Back(t));
            d.sleeping = false;
            if (!silent && radio)
                Device(key, d, true, t);
        } else if (d.shown && !d.offAt) {
            d.changed = t;
            if (Quiet(t))
                d.shown = false, d.sleeping = true;
            else
                d.offAt = t;
        }
    }

    void Device(const std::wstring& key, const Dev& d, bool on, ULONGLONG t) {
        if (!showBt)
            return;
        std::wstring about = GuidText(d.container);
        if (!about.empty())  // o aviso do aparelho já diz que a saída de som mudou
            Retract(L"output", about);
        IslandEvent e;
        e.kind = Notice::Device;
        e.group = L"bt:" + key;
        e.title = d.name.empty() ? std::wstring(Tr(L"Dispositivo Bluetooth", L"Bluetooth device")) : d.name;
        e.text = on ? Tr(L"Conectado", L"Connected") : Tr(L"Desconectado", L"Disconnected");
        e.glyph = d.glyph ? d.glyph : L"\uE702";
        e.dim = !on;
        e.about = about;
        e.ms = on ? 5000 : 3000;
        StopAsking(e.group);
        if (on && !about.empty())
            asks.push_back({e.group, t, 0});
        out.push_back(std::move(e));
    }

    void Plug() {
        told = plugged;
        if (!showPower)
            return;
        IslandEvent e;
        e.kind = Notice::Device;
        e.group = L"power";
        e.title = plugged ? Tr(L"Carregador conectado", L"Charger connected") : Tr(L"Usando a bateria", L"On battery power");
        e.glyph = plugged ? L"\uE945" : L"\uE83F";
        e.level = battery;
        out.push_back(std::move(e));
    }
};

static void IslandUpdate(bool repaint = false);
static void IslandYield(bool volumeToo);
static void IslandMediaRefresh();
static void NoticeSleep();
static void NoticeWake();

// Sobrevive à recriação da interface: a atividade em curso não se perde.
IslandQueue g_island;
NoticeRules g_rules;
constexpr float kIslandCompact = 184;  // o lugar que a barra reserva para ela, em DIP
static bool IslandOn() { return S.island && S.menuBar; }
