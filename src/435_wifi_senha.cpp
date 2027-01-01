////////////////////////////////////////////////////////////////////////////////
// Rede Wi-Fi nova: a senha é digitada no próprio painel de Wi-Fi.
//
// O MacUI não guarda a senha. Ela fica em um campo de tamanho fixo enquanto é digitada, vai
// para o Windows em um perfil temporário e é apagada da memória. O Windows só grava o perfil
// depois de a conexão dar certo: com a senha errada, ou se o MacUI for fechado no meio, não
// sobra nada.

// Um texto que não pode ficar para trás na memória: de tamanho fixo, para nunca ser copiado
// ao crescer, e apagado quando deixa de ser usado.
struct Secret {
    wchar_t s[65]{};  // a maior senha WPA tem 64 caracteres
    size_t n = 0;

    Secret() = default;
    Secret(const Secret&) = delete;
    void operator=(const Secret&) = delete;
    ~Secret() { Clear(); }
    void Clear() {
        SecureZeroMemory(s, sizeof s);
        n = 0;
    }
    // Só o que uma senha WPA pode ter: as letras, os números e os sinais do ASCII.
    void Add(wchar_t c) {
        if (c >= 32 && c < 127 && n < 64)
            s[n++] = c;
    }
    void Back() {
        if (n)
            s[--n] = 0;
    }
    // A chave pronta, no lugar da senha: 64 dígitos hexadecimais.
    bool Raw() const { return n == 64 && std::all_of(s, s + n, [](wchar_t c) { return iswxdigit(c); }); }
    bool Valid() const { return (n >= 8 && n <= 63) || Raw(); }
    // O que a pessoa colou, lido direto da área de transferência, sem cópia no meio.
    void Paste() {
        if (!OpenClipboard(nullptr))
            return;
        if (HANDLE g = GetClipboardData(CF_UNICODETEXT))
            if (auto* p = (PCWSTR)GlobalLock(g)) {
                for (; *p && *p != L'\r' && *p != L'\n'; p++)
                    Add(*p);
                GlobalUnlock(g);
            }
        CloseClipboard();
    }
};

// O perfil da rede, com a senha dentro. A memória dele é apagada junto.
struct ProfileText {
    std::wstring xml;
    ProfileText() { xml.reserve(2048); }  // cabe tudo: crescer deixaria pedaços da senha para trás
    ~ProfileText() { Clear(); }
    void Clear() {
        xml.resize(xml.capacity());
        SecureZeroMemory(xml.data(), xml.size() * sizeof(wchar_t));
        xml.clear();
    }
    void Escaped(const wchar_t* s, size_t n) {
        for (size_t i = 0; i < n; i++)
            switch (s[i]) {
                case L'&': xml += L"&amp;"; break;
                case L'<': xml += L"&lt;"; break;
                case L'>': xml += L"&gt;"; break;
                case L'"': xml += L"&quot;"; break;
                default: xml += s[i];
            }
    }
};

static void WifiProfile(ProfileText& p, const Network& n, const Secret& key) {
    auto& x = p.xml;
    x += L"<?xml version=\"1.0\"?><WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\"><name>";
    p.Escaped(n.ssid.c_str(), n.ssid.size());
    x += L"</name><SSIDConfig><SSID><hex>";  // os bytes exatos do nome, mesmo fora do UTF-8
    for (ULONG i = 0; i < n.id.uSSIDLength; i++) {
        x += L"0123456789ABCDEF"[n.id.ucSSID[i] >> 4];
        x += L"0123456789ABCDEF"[n.id.ucSSID[i] & 15];
    }
    x += L"</hex><name>";
    p.Escaped(n.ssid.c_str(), n.ssid.size());
    x += L"</name></SSID></SSIDConfig><connectionType>ESS</connectionType><connectionMode>auto</connectionMode><MSM><security><authEncryption><authentication>";
    x += n.auth == AUTH_WPA3 ? L"WPA3SAE" : n.auth == AUTH_WPA2 ? L"WPA2PSK" : L"WPAPSK";
    x += L"</authentication><encryption>";
    x += n.tkip ? L"TKIP" : L"AES";
    x += L"</encryption><useOneX>false</useOneX></authEncryption><sharedKey><keyType>";
    x += key.Raw() ? L"networkKey" : L"passPhrase";
    x += L"</keyType><protected>false</protected><keyMaterial>";  // o Windows cifra ao gravar
    p.Escaped(key.s, key.n);
    x += L"</keyMaterial></sharedKey></security></MSM></WLANProfile>";
}

// Como a tentativa acabou.
enum Joined {
    JOINED,          // conectou, e o Windows guardou a rede
    JOINED_UNSAVED,  // conectou, mas o Windows não deixou guardar
    JOIN_REFUSED,    // a rede não aceitou: quase sempre, a senha
    JOIN_BLOCKED,    // o Windows nem tentou
};

struct JoinWait {
    HANDLE done = nullptr;
    GUID adapter{};
    DOT11_SSID ssid{};
    DWORD reason = ERROR_TIMEOUT;
};

// Chamada pelo serviço de Wi-Fi do Windows, em uma thread dele.
static void WINAPI JoinNote(PWLAN_NOTIFICATION_DATA d, PVOID ctx) {
    auto& w = *(JoinWait*)ctx;
    if (d->NotificationSource != WLAN_NOTIFICATION_SOURCE_ACM || d->NotificationCode != wlan_notification_acm_connection_complete ||
        !IsEqualGUID(d->InterfaceGuid, w.adapter) || d->dwDataSize < offsetof(WLAN_CONNECTION_NOTIFICATION_DATA, strProfileXml) || !d->pData)
        return;
    auto& c = *(const WLAN_CONNECTION_NOTIFICATION_DATA*)d->pData;
    if (c.dot11Ssid.uSSIDLength != w.ssid.uSSIDLength || memcmp(c.dot11Ssid.ucSSID, w.ssid.ucSSID, w.ssid.uSSIDLength))
        return;  // outra rede, que conectou sozinha nesse meio tempo
    w.reason = c.wlanReasonCode;
    SetEvent(w.done);
}

static constexpr DWORD kJoinWait = 30000;

// Roda na fila própria, com um acesso próprio ao Wi-Fi: a espera não segura as leituras.
// O perfil é apagado da memória assim que o Windows o recebe.
static Joined JoinNetwork(const Network& n, ProfileText& profile) {
    DWORD version;
    HANDLE h = nullptr;
    if (WlanOpenHandle(2, nullptr, &version, &h))
        return JOIN_BLOCKED;
    Joined result = JOIN_BLOCKED;
    JoinWait wait;
    wait.ssid = n.id;
    wait.done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (!WlanEnumInterfaces(h, nullptr, &list) && list && list->dwNumberOfItems && wait.done) {
        wait.adapter = list->InterfaceInfo[0].InterfaceGuid;
        DWORD error = WlanRegisterNotification(h, WLAN_NOTIFICATION_SOURCE_ACM, FALSE, JoinNote, &wait, nullptr, nullptr);
        if (!error) {
            DOT11_SSID ssid = n.id;
            WLAN_CONNECTION_PARAMETERS c{wlan_connection_mode_temporary_profile, profile.xml.c_str(), &ssid, nullptr, dot11_BSS_type_infrastructure, 0};
            error = WlanConnect(h, &wait.adapter, &c, nullptr);
        }
        profile.Clear();
        if (!error) {
            HANDLE either[] = {wait.done, g_stopEvent};
            WaitForMultipleObjects(g_stopEvent ? 2 : 1, either, FALSE, kJoinWait);
            result = JOIN_REFUSED;
        } else {
            Wh_Log(L"Wi-Fi: não conectou (%u)", error);
        }
        WlanRegisterNotification(h, WLAN_NOTIFICATION_SOURCE_NONE, FALSE, nullptr, nullptr, nullptr, nullptr);
        if (!error && WaitForSingleObject(wait.done, 0) == WAIT_OBJECT_0 && wait.reason == WLAN_REASON_CODE_SUCCESS) {
            // Para todas as contas, como o painel do Windows faz; se não puder, só para esta.
            DWORD saved = WlanSaveTemporaryProfile(h, &wait.adapter, n.ssid.c_str(), nullptr, 0, FALSE, nullptr);
            if (saved && saved != ERROR_ALREADY_EXISTS)
                saved = WlanSaveTemporaryProfile(h, &wait.adapter, n.ssid.c_str(), nullptr, WLAN_PROFILE_USER, FALSE, nullptr);
            if (saved)
                Wh_Log(L"Wi-Fi: a rede não foi guardada (%u)", saved);
            result = saved ? JOINED_UNSAVED : JOINED;
        }
    }
    profile.Clear();
    if (list)
        WlanFreeMemory(list);
    WlanCloseHandle(h, nullptr);
    if (wait.done)
        CloseHandle(wait.done);
    return result;
}
