////////////////////////////////////////////////////////////////////////////////
// Notificações: a leitura da central do Windows
//
// Do conteúdo, nada é registrado: nas falhas, só o código do erro.

namespace notif = winrt::Windows::UI::Notifications;

// O Windows guarda, por app, se o aviso dele aparece na tela. Só é lido.
static bool AppBanner(const std::wstring& aumid) {
    std::wstring key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings\\" + aumid;
    for (PCWSTR name : {L"ShowBanner", L"Enabled"}) {
        DWORD v = 1, cb = sizeof v;
        if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD, nullptr, &v, &cb) == ERROR_SUCCESS && !v)
            return false;
    }
    return true;
}

// Não Perturbe, apresentação ou jogo em tela cheia: o Windows não mostraria o aviso.
static bool DoNotDisturb() {
    SysState s;
    ReadQuiet(s);
    QUERY_USER_NOTIFICATION_STATE q;
    bool busy = SUCCEEDED(SHQueryUserNotificationState(&q)) && q != QUNS_ACCEPTS_NOTIFICATIONS && q != QUNS_APP;
    return (s.quietOk && s.quiet) || busy;
}

static std::wstring SingleLine(std::wstring s);

// `known`: as já tratadas, das quais só o número interessa. `ask`: pedir a permissão, se o
// Windows ainda não respondeu. `content`: trazer o título e o texto. `marks`: os resumos
// deles, para reconhecer o mesmo aviso do Windows.
static NoteList ReadNotes(const std::set<uint32_t>& known, bool ask, bool content, bool marks) {
    namespace mgmt = notif::Management;
    NoteList list;
    try {
        auto listener = mgmt::UserNotificationListener::Current();
        auto access = listener.GetAccessStatus();
        if (access == mgmt::UserNotificationListenerAccessStatus::Unspecified && ask) {
            try {  // se o pedido não puder ser feito daqui, vale como sem permissão
                access = Await(listener.RequestAccessAsync());
            } catch (const winrt::hresult_error& e) {
                Wh_Log(L"Pedido de acesso: %08X", (int)e.code());
            }
        }
        if (access != mgmt::UserNotificationListenerAccessStatus::Allowed) {
            list.access = NoteList::Denied;
            return list;
        }
        auto all = Await(listener.GetNotificationsAsync(notif::NotificationKinds::Toast), 5000);
        list.quiet = DoNotDisturb();
        const auto now = winrt::clock::now();
        list.items.reserve(all.Size());
        for (auto const& n : all) {
            NoteItem& i = list.items.emplace_back();
            try {
                i.id = n.Id();
                if (known.contains(i.id))
                    continue;
                i.age = (ULONGLONG)std::max<long long>(0, std::chrono::duration_cast<std::chrono::milliseconds>(now - n.CreationTime()).count());
                try {
                    if (auto app = n.AppInfo()) {
                        i.aumid = app.AppUserModelId();
                        if (auto d = app.DisplayInfo())
                            i.app = SingleLine(std::wstring(d.DisplayName()));
                    }
                } catch (const winrt::hresult_error&) {  // programa sem identidade (80004001)
                }
                i.banner = i.aumid.empty() || AppBanner(i.aumid);
                if (!content && !marks)
                    continue;
                auto visual = n.Notification().Visual();
                auto binding = visual.GetBinding(notif::KnownNotificationBindings::ToastGeneric());
                if (!binding && visual.Bindings().Size())
                    binding = visual.Bindings().GetAt(0);
                if (!binding)
                    continue;
                for (auto const& element : binding.GetTextElements()) {
                    std::wstring raw(element.Text()), text = content ? SingleLine(raw) : std::wstring();
                    if (marks)
                        if (uint64_t h = Veil::Hash(raw))
                            i.marks.push_back(h);
                    if (i.title.empty())
                        i.title = std::move(text);
                    else if (!text.empty())
                        i.text += (i.text.empty() ? L"" : L" ") + text;
                    Wipe(raw);
                    Wipe(text);
                }
            } catch (const winrt::hresult_error& e) {  // uma que não se deixa ler não esconde as outras
                Wh_Log(L"Notificação: %08X", (int)e.code());
            }
        }
        list.access = NoteList::Allowed;
    } catch (const winrt::hresult_canceled&) {
        list.items.clear();
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Notificações: %08X", (int)e.code());
        list.items.clear();
    }
    return list;
}

// Só a pedido da pessoa.
static bool RemoveNote(uint32_t id) {
    try {
        notif::Management::UserNotificationListener::Current().RemoveNotification(id);
        return true;
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Dispensar: %08X", (int)e.code());
        return false;
    }
}

// Há alguém diante do computador, sem pedir para não ser interrompido.
static bool PersonPresent() {
    LASTINPUTINFO last{sizeof last};
    return GetLastInputInfo(&last) && GetTickCount() - last.dwTime < 60000 && !DoNotDisturb();
}

// A janela de aviso do Windows aparecendo é o sinal de que há o que ler. Os ganchos só
// existem com as notificações ligadas, e o de movimento, só com o aviso à vista.
static void ToastWindow(HWND h, bool visible);
static void NoteSignal();
HWINEVENTHOOK g_toastHook, g_toastMove;
std::set<HWND> g_toasts;  // as janelas de aviso à vista

static void ToastMoveOff() {
    if (g_toastMove)
        UnhookWinEvent(g_toastMove);
    g_toastMove = nullptr;
}

static void CALLBACK ToastEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    if (obj != OBJID_WINDOW || child != CHILDID_SELF || !h)
        return;
    if (ev == EVENT_OBJECT_LOCATIONCHANGE) {  // com um aviso na tela, o seguinte só muda a altura
        if (g_toasts.contains(h))
            NoteSignal();
    } else if (ev == EVENT_OBJECT_CLOAKED) {
        ToastWindow(h, false);
    } else if (ev == EVENT_OBJECT_UNCLOAKED && ClassOf(h) == L"Windows.UI.Core.CoreWindow") {
        // Pelo processo e pela classe: o título muda com o idioma.
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (Lower(PathFindFileNameW(ProcessPath(pid).c_str())) != L"shellexperiencehost.exe")
            return;
        ToastMoveOff();
        g_toastMove = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, ToastEvent, pid, 0, WINEVENT_OUTOFCONTEXT);
        ToastWindow(h, true);
    }
}

static void WatchToasts(bool on) {
    ToastMoveOff();
    if (g_toastHook)
        UnhookWinEvent(g_toastHook);
    g_toastHook = on ? SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, ToastEvent, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS)
                     : nullptr;
}
