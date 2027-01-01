// Sistema falso: o mod roda sem mexer no computador e sempre com os mesmos dados.
//
// Cada função do Windows que muda alguma coisa, ou que devolve algo que varia de um
// computador para outro (relógio, bateria, registro, nome do usuário, apps instalados),
// é trocada por uma daqui. Vem depois de incluir.h e antes do macui.wh.cpp.
//
// Ao usar no mod uma função nova que grave, envie ou leia dados da máquina, acrescente a
// troca dela aqui.
#pragma once

namespace falso {

// Um monitor além do principal.
struct Tela {
    RECT r;
    float escala;
    std::wstring nome;
};

// Tudo o que os testes podem ajustar.
struct Sistema {
    SYSTEMTIME agora{2026, 12, 4, 24, 14, 7, 0, 0};  // quinta-feira, 24/12/2026, 14:07
    RECT tela{0, 0, 1366, 768};
    float escala = 1;
    std::vector<Tela> outras;  // os outros monitores
    bool contraste = false;    // um tema de contraste ligado, com as cores dele
    COLORREF janela = 0, texto = 0, cinza = 0, destaque = 0, sobreDestaque = 0, link = 0;
    int bateria = 84;  // -1: computador sem bateria
    bool naTomada = false;
    int volume = 58;  // -1: sem saída de som
    bool mudo = false;
    bool bluetooth = true;  // há um rádio ligado
    int consultasLixeira = 0;
    bool animacoes = false;
    std::wstring regiao;  // vazio: pt-BR ou en-US, conforme o idioma
    std::wstring pais;    // o das opções de região; vazio: BR ou US, conforme o idioma
    int fuso = 180;       // minutos até o horário de Greenwich, como o Windows os informa
    std::wstring usuario = L"Usuário";
    std::wstring recentes;  // pasta usada no lugar de Itens Recentes
    HWND emFoco = nullptr;
    HWND deOutro = nullptr;  // esta janela passa por ser de outro processo
    std::set<HWND> deOutros;  // e estas também
    POINT mouse{};
    std::set<int> teclas;  // as que estão pressionadas
    int barrasRegistradas = 0, barrasRemovidas = 0, entradas = 0;
    std::map<HWND, RECT> barras;  // o espaço reservado agora, por janela
    std::vector<std::wstring> efeitos;  // o que o mod tentou fazer no computador
    std::wstring parametros;  // os do último programa que o mod mandou abrir
    // O mixer: as sessões de som que a saída falsa diz ter.
    struct Sessao {
        DWORD pid = 0;
        bool sistema = false;
        AudioSessionState estado = AudioSessionStateActive;
        float volume = 1;
        bool mudo = false;
    };
    std::vector<Sessao> sessoes;
    // O Wi-Fi: as redes que o adaptador falso diz ver, e o que o mod pediu a ele. Nenhuma
    // chamada chega ao Wi-Fi do computador.
    struct Rede {
        std::string nome;
        int sinal = 80;
        bool segura = true;
        DOT11_AUTH_ALGORITHM auth = DOT11_AUTH_ALGO_RSNA_PSK;
        DOT11_CIPHER_ALGORITHM cifra = DOT11_CIPHER_ALGO_CCMP;
        DOT11_BSS_TYPE tipo = dot11_BSS_type_infrastructure;
        DWORD marcas = 0;
    };
    struct Wifi {
        bool adaptador = false;
        std::vector<Rede> redes;
        DWORD recusaConectar = 0;  // o erro de WlanConnect
        DWORD motivo = 0;          // o que o aviso do fim da tentativa diz: 0, conectou
        DWORD recusaSalvar = 0;    // o erro ao guardar para todas as contas
        std::wstring perfil;       // o último perfil recebido
        int modo = -1;
        std::vector<DWORD> salvos;  // as marcas de cada rede guardada
        WLAN_NOTIFICATION_CALLBACK aviso = nullptr;
        void* contexto = nullptr;
    } wifi;
    std::wstring colar;                  // o que está na área de transferência falsa
    std::vector<std::wstring> registros;  // o que o mod escreveu no log
    std::set<HWND> semMiniatura;        // o Windows não dá miniatura destas janelas
    std::map<HWND, SIZE> tamanhoFonte;  // o tamanho que a miniatura diz ter; sem isto, o da janela
};

inline Sistema& S() {
    static Sistema s;
    return s;
}

inline void Efeito(const std::wstring& o) { S().efeitos.push_back(o); }

// Avisos que o mod pediu ao Windows: guardados para o teste disparar, e contados para
// conferir que todos são desfeitos. Não zeram de um caso para o outro.
struct Avisos {
    int energia = 0, rede = 0, aparelhos = 0, sessao = 0;
    std::vector<IAudioEndpointVolumeCallback*> volume;
    std::vector<IMMNotificationClient*> saida;
    PCM_NOTIFY_CALLBACK radio = nullptr;
};
inline Avisos& A() {
    static Avisos a;
    return a;
}

// O idioma do Windows do teste: MACUI_IDIOMA é "pt" (o padrão), "en" ou "es".
inline const std::string& Idioma() {
    static const std::string idioma = [] {
        const char* e = getenv("MACUI_IDIOMA");
        return std::string(e && *e ? e : "pt");
    }();
    return idioma;
}
inline bool Portugues() { return Idioma() == "pt"; }
inline bool Espanhol() { return Idioma() == "es"; }

inline PCWSTR Regiao() { return !S().regiao.empty() ? S().regiao.c_str() : Portugues() ? L"pt-BR" : Espanhol() ? L"es-ES" : L"en-US"; }

// Miniaturas pedidas ao Windows: anotadas para o teste conferir e desenhar. Cada uma tem de
// ser desfeita.
struct Miniatura {
    HWND destino, origem;
    RECT onde{};
    bool visivel = false;
};
inline std::map<HTHUMBNAIL, Miniatura>& Miniaturas() {
    static std::map<HTHUMBNAIL, Miniatura> m;
    return m;
}
inline HRESULT WINAPI DwmRegisterThumbnail_(HWND destino, HWND origem, PHTHUMBNAIL t) {
    static uintptr_t n = 0;
    *t = nullptr;
    if (!IsWindow(destino) || !IsWindow(origem) || S().semMiniatura.contains(origem))
        return E_INVALIDARG;
    *t = (HTHUMBNAIL)(++n);
    Miniaturas()[*t] = {destino, origem};
    return S_OK;
}
inline HRESULT WINAPI DwmQueryThumbnailSourceSize_(HTHUMBNAIL t, PSIZE s) {
    auto i = Miniaturas().find(t);
    if (i == Miniaturas().end())
        return E_INVALIDARG;
    if (auto fixo = S().tamanhoFonte.find(i->second.origem); fixo != S().tamanhoFonte.end()) {
        *s = fixo->second;
        return S_OK;
    }
    // Como o Windows: uma janela minimizada mantém o tamanho que tinha.
    WINDOWPLACEMENT w{sizeof w};
    GetWindowPlacement(i->second.origem, &w);
    *s = {w.rcNormalPosition.right - w.rcNormalPosition.left, w.rcNormalPosition.bottom - w.rcNormalPosition.top};
    return S_OK;
}
inline HRESULT WINAPI DwmUpdateThumbnailProperties_(HTHUMBNAIL t, const DWM_THUMBNAIL_PROPERTIES* p) {
    auto i = Miniaturas().find(t);
    if (i == Miniaturas().end())
        return E_INVALIDARG;
    if (p->dwFlags & DWM_TNP_RECTDESTINATION)
        i->second.onde = p->rcDestination;
    if (p->dwFlags & DWM_TNP_VISIBLE)
        i->second.visivel = p->fVisible;
    return S_OK;
}
inline HRESULT WINAPI DwmUnregisterThumbnail_(HTHUMBNAIL t) { return Miniaturas().erase(t) ? S_OK : E_INVALIDARG; }

// A distância de arraste é a padrão do Windows, qualquer que seja a da máquina.
inline int WINAPI GetSystemMetricsForDpi_(int indice, UINT dpi) {
    if (indice == SM_CXDRAG || indice == SM_CYDRAG)
        return MulDiv(4, (int)dpi, 96);
    return GetSystemMetricsForDpi(indice, dpi);
}

////////////////////////////////////////////////////////////////////////////////
// Configurações e armazenamento do mod

inline std::map<std::wstring, std::wstring>& Opcoes() {
    static std::map<std::wstring, std::wstring> m;
    return m;
}
inline std::map<std::wstring, std::wstring>& Guardados() {
    static std::map<std::wstring, std::wstring> m;
    return m;
}

inline std::wstring Largo(const std::string& s) {
    std::wstring w((size_t)MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), (int)w.size());
    return w;
}

// Grava uma opção como o Windhawk a entrega: listas viram nome[0], nome[1] e um vazio.
inline void Definir(const std::string& nome, std::string v) {
    if (!v.empty() && v.front() == '[') {
        std::wstring base = Largo(nome);
        std::erase_if(Opcoes(), [&](auto& i) { return i.first.starts_with(base + L"["); });
        int n = 0;
        size_t p = 1, fim = v.rfind(']');
        while (p < fim) {
            size_t e = std::min(v.find(',', p), fim);
            std::string t = v.substr(p, e - p);
            while (!t.empty() && t.front() == ' ')
                t.erase(0, 1);
            if (t == "\"\"")
                t.clear();
            if (!t.empty())
                Opcoes()[base + L"[" + std::to_wstring(n++) + L"]"] = Largo(t);
            p = e + 1;
        }
        Opcoes()[base + L"[" + std::to_wstring(n) + L"]"] = L"";
        return;
    }
    if (v == "true")
        v = "1";
    if (v == "false")
        v = "0";
    if (v.size() > 1 && v.front() == '"' && v.back() == '"')
        v = v.substr(1, v.size() - 2);
    Opcoes()[Largo(nome)] = Largo(v);
}

// Os padrões vêm do próprio mod, do bloco ==WindhawkModSettings==.
inline bool CarregarPadroes(const wchar_t* mod) {
    Opcoes().clear();
    FILE* f = _wfopen(mod, L"rb");
    if (!f)
        return false;
    std::string linha;
    bool dentro = false, fim = false;
    for (int c; !fim && (c = fgetc(f)) != EOF;) {
        if (c != '\n') {
            if (c != '\r')
                linha += (char)c;
            continue;
        }
        if (linha.find("==WindhawkModSettings==") != linha.npos) {
            dentro = true;
        } else if (linha.find("==/WindhawkModSettings==") != linha.npos) {
            fim = true;
        } else if (dentro && linha.rfind("- ", 0) == 0) {
            if (size_t p = linha.find(": "); p != linha.npos)
                Definir(linha.substr(2, p - 2), linha.substr(p + 2));
        }
        linha.clear();
    }
    fclose(f);
    return Opcoes().size() > 10;
}

inline std::wstring Nome(PCWSTR formato, va_list a) {
    wchar_t b[256];
    vswprintf_s(b, 256, formato, a);
    return b;
}
inline int Wh_GetIntSetting_(PCWSTR n, ...) {
    va_list a;
    va_start(a, n);
    std::wstring k = Nome(n, a);
    va_end(a);
    return _wtoi(Opcoes()[k].c_str());
}
inline PCWSTR Wh_GetStringSetting_(PCWSTR n, ...) {
    va_list a;
    va_start(a, n);
    std::wstring k = Nome(n, a);
    va_end(a);
    return _wcsdup(Opcoes()[k].c_str());
}
inline void Wh_FreeStringSetting_(PCWSTR s) { free((void*)s); }
inline int Wh_GetIntValue_(PCWSTR n, int padrao) {
    auto i = Guardados().find(n);
    return i == Guardados().end() ? padrao : _wtoi(i->second.c_str());
}
inline BOOL Wh_SetIntValue_(PCWSTR n, int v) {
    Guardados()[n] = std::to_wstring(v);
    return TRUE;
}
inline size_t Wh_GetStringValue_(PCWSTR n, PWSTR b, size_t tam) {
    std::wstring s = Guardados()[n];
    if (s.size() >= tam) {
        b[0] = 0;
        return 0;
    }
    wcscpy(b, s.c_str());
    return s.size();
}
inline BOOL Wh_SetStringValue_(PCWSTR n, PCWSTR v) {
    Guardados()[n] = v;
    return TRUE;
}
inline BOOL Wh_SetFunctionHook_(void*, void*, void**) { return TRUE; }
// Internet: nada sai do computador. Sem resposta, a não ser a que o caso puser; o clima
// fica com os dados que o teste puser.
struct Rede {
    int status = 0;  // 0: sem internet
    std::string corpo;
    std::vector<std::wstring> pedidos;
};
inline Rede& R() {
    static Rede r;
    return r;
}
inline const WH_URL_CONTENT* Wh_GetUrlContent_(PCWSTR url, const WH_GET_URL_CONTENT_OPTIONS*) {
    R().pedidos.push_back(url);
    if (!R().status)
        return nullptr;
    return new WH_URL_CONTENT{_strdup(R().corpo.c_str()), R().corpo.size(), R().status};
}
inline void Wh_FreeUrlContent_(const WH_URL_CONTENT* c) {
    free((void*)c->data);
    delete c;
}
inline void Wh_Log_(PCWSTR formato, ...) {
    {
        wchar_t linha[2048]{};
        va_list a;
        va_start(a, formato);
        _vsnwprintf(linha, ARRAYSIZE(linha) - 1, formato, a);
        va_end(a);
        static std::mutex trava;
        std::lock_guard l(trava);
        S().registros.push_back(linha);
    }
    if (!getenv("MACUI_LOG"))
        return;
    va_list a;
    va_start(a, formato);
    vfwprintf(stderr, formato, a);
    fputwc(L'\n', stderr);
    va_end(a);
}

////////////////////////////////////////////////////////////////////////////////
// Registro: só existe o que o teste puser. Nada é lido nem gravado no computador.

inline std::map<std::wstring, std::vector<BYTE>>& Registro() {
    static std::map<std::wstring, std::vector<BYTE>> m;
    return m;
}
inline std::wstring ChaveReg(HKEY raiz, PCWSTR chave, PCWSTR nome) {
    std::wstring s = raiz == HKEY_LOCAL_MACHINE ? L"HKLM\\" : L"HKCU\\";
    s += chave ? chave : L"";
    s += L"\\";
    s += nome ? nome : L"";
    CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}
inline void RegistrarDword(HKEY raiz, PCWSTR chave, PCWSTR nome, DWORD v) {
    Registro()[ChaveReg(raiz, chave, nome)] = std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4);
}
inline void RegistrarTexto(HKEY raiz, PCWSTR chave, PCWSTR nome, PCWSTR v) {
    Registro()[ChaveReg(raiz, chave, nome)] = std::vector<BYTE>((BYTE*)v, (BYTE*)(v + wcslen(v) + 1));
}
inline void DefinirModoEscuro(bool escuro) {
    PCWSTR k = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    RegistrarDword(HKEY_CURRENT_USER, k, L"AppsUseLightTheme", !escuro);
    RegistrarDword(HKEY_CURRENT_USER, k, L"SystemUsesLightTheme", !escuro);
}

inline LSTATUS WINAPI RegGetValueW_(HKEY raiz, PCWSTR chave, PCWSTR nome, DWORD, LPDWORD tipo, PVOID dados, LPDWORD cb) {
    auto i = Registro().find(ChaveReg(raiz, chave, nome));
    if (i == Registro().end())
        return ERROR_FILE_NOT_FOUND;
    DWORD n = (DWORD)i->second.size();
    if (tipo)
        *tipo = 0;
    if (dados) {
        if (!cb || *cb < n)
            return ERROR_MORE_DATA;
        memcpy(dados, i->second.data(), n);
    }
    if (cb)
        *cb = n;
    return ERROR_SUCCESS;
}
inline LSTATUS WINAPI RegSetKeyValueW_(HKEY raiz, PCWSTR chave, PCWSTR nome, DWORD, LPCVOID dados, DWORD cb) {
    Registro()[ChaveReg(raiz, chave, nome)] = std::vector<BYTE>((const BYTE*)dados, (const BYTE*)dados + cb);
    Efeito(std::wstring(L"registro ") + (nome ? nome : L""));
    return ERROR_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
// Som: uma saída falsa, que aceita mudanças de volume sem tocar no computador

// Como o Windows: depois de qualquer mudança, avisa quem pediu.
inline HRESULT AvisarVolume() {
    AUDIO_VOLUME_NOTIFICATION_DATA d{};
    d.bMuted = S().mudo;
    d.fMasterVolume = std::max(0, S().volume) / 100.f;
    for (auto* a : A().volume)
        a->OnNotify(&d);
    return S_OK;
}

struct VolumeFalso : winrt::implements<VolumeFalso, IAudioEndpointVolume> {
    HRESULT __stdcall RegisterControlChangeNotify(IAudioEndpointVolumeCallback* c) noexcept override {
        A().volume.push_back(c);
        return S_OK;
    }
    HRESULT __stdcall UnregisterControlChangeNotify(IAudioEndpointVolumeCallback* c) noexcept override {
        std::erase(A().volume, c);
        return S_OK;
    }
    HRESULT __stdcall GetChannelCount(UINT* n) noexcept override { return *n = 2, S_OK; }
    HRESULT __stdcall SetMasterVolumeLevel(float, LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetMasterVolumeLevelScalar(float v, LPCGUID) noexcept override {
        S().volume = (int)(v * 100 + .5f);
        return AvisarVolume();
    }
    HRESULT __stdcall GetMasterVolumeLevel(float*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetMasterVolumeLevelScalar(float* v) noexcept override { return *v = std::max(0, S().volume) / 100.f, S_OK; }
    HRESULT __stdcall SetChannelVolumeLevel(UINT, float, LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetChannelVolumeLevelScalar(UINT, float, LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetChannelVolumeLevel(UINT, float*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetChannelVolumeLevelScalar(UINT, float*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetMute(BOOL m, LPCGUID) noexcept override {
        S().mudo = !!m;
        return AvisarVolume();
    }
    HRESULT __stdcall GetMute(BOOL* m) noexcept override { return *m = S().mudo, S_OK; }
    HRESULT __stdcall GetVolumeStepInfo(UINT* a, UINT* b) noexcept override { return *a = 0, *b = 51, S_OK; }
    HRESULT __stdcall VolumeStepUp(LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall VolumeStepDown(LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall QueryHardwareSupport(DWORD* m) noexcept override { return *m = 0, S_OK; }
    HRESULT __stdcall GetVolumeRange(float*, float*, float*) noexcept override { return E_NOTIMPL; }
};

// Uma sessão de som de mentira, que lê e muda `S().sessoes`. À mão, porque são duas interfaces
// e uma delas herda da outra.
struct SessaoFalsa final : IAudioSessionControl2, ISimpleAudioVolume {
    size_t i;
    std::atomic<ULONG> usos{1};
    explicit SessaoFalsa(size_t i) : i(i) {}
    Sistema::Sessao& s() { return S().sessoes[i]; }
    HRESULT __stdcall QueryInterface(REFIID iid, void** p) noexcept override {
        *p = nullptr;
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IAudioSessionControl) || iid == __uuidof(IAudioSessionControl2))
            *p = static_cast<IAudioSessionControl2*>(this);
        else if (iid == __uuidof(ISimpleAudioVolume))
            *p = static_cast<ISimpleAudioVolume*>(this);
        else
            return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG __stdcall AddRef() noexcept override { return ++usos; }
    ULONG __stdcall Release() noexcept override {
        ULONG n = --usos;
        if (!n)
            delete this;
        return n;
    }
    HRESULT __stdcall GetState(AudioSessionState* e) noexcept override { return *e = s().estado, S_OK; }
    HRESULT __stdcall GetDisplayName(LPWSTR*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetDisplayName(LPCWSTR, LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetIconPath(LPWSTR*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetIconPath(LPCWSTR, LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetGroupingParam(GUID*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetGroupingParam(LPCGUID, LPCGUID) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall RegisterAudioSessionNotification(IAudioSessionEvents*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall UnregisterAudioSessionNotification(IAudioSessionEvents*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetSessionIdentifier(LPWSTR*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetSessionInstanceIdentifier(LPWSTR*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetProcessId(DWORD* p) noexcept override { return *p = s().pid, S_OK; }
    HRESULT __stdcall IsSystemSoundsSession() noexcept override { return s().sistema ? S_OK : S_FALSE; }
    HRESULT __stdcall SetDuckingPreference(BOOL) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall SetMasterVolume(float v, LPCGUID) noexcept override { return s().volume = v, S_OK; }
    HRESULT __stdcall GetMasterVolume(float* v) noexcept override { return *v = s().volume, S_OK; }
    HRESULT __stdcall SetMute(BOOL m, LPCGUID) noexcept override { return s().mudo = !!m, S_OK; }
    HRESULT __stdcall GetMute(BOOL* m) noexcept override { return *m = s().mudo, S_OK; }
};

struct SessoesFalsas : winrt::implements<SessoesFalsas, IAudioSessionEnumerator> {
    HRESULT __stdcall GetCount(int* n) noexcept override { return *n = (int)S().sessoes.size(), S_OK; }
    HRESULT __stdcall GetSession(int i, IAudioSessionControl** c) noexcept override {
        *c = static_cast<IAudioSessionControl2*>(new SessaoFalsa((size_t)i));
        return S_OK;
    }
};

struct MixerFalso : winrt::implements<MixerFalso, IAudioSessionManager2> {
    HRESULT __stdcall GetAudioSessionControl(LPCGUID, DWORD, IAudioSessionControl**) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetSimpleAudioVolume(LPCGUID, DWORD, ISimpleAudioVolume**) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetSessionEnumerator(IAudioSessionEnumerator** e) noexcept override {
        *e = winrt::make<SessoesFalsas>().detach();
        return S_OK;
    }
    HRESULT __stdcall RegisterSessionNotification(IAudioSessionNotification*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall UnregisterSessionNotification(IAudioSessionNotification*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall RegisterDuckNotification(LPCWSTR, IAudioVolumeDuckNotification*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall UnregisterDuckNotification(IAudioVolumeDuckNotification*) noexcept override { return E_NOTIMPL; }
};

struct SaidaFalsa : winrt::implements<SaidaFalsa, IMMDevice> {
    HRESULT __stdcall Activate(REFIID iid, DWORD, PROPVARIANT*, void** p) noexcept override {
        if (iid == __uuidof(IAudioSessionManager2))
            return winrt::make<MixerFalso>()->QueryInterface(iid, p);
        static auto& v = *new winrt::com_ptr<IAudioEndpointVolume>(winrt::make<VolumeFalso>());
        return v->QueryInterface(iid, p);
    }
    HRESULT __stdcall OpenPropertyStore(DWORD, IPropertyStore**) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetId(LPWSTR*) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetState(DWORD* s) noexcept override { return *s = DEVICE_STATE_ACTIVE, S_OK; }
};

struct SomFalso : winrt::implements<SomFalso, IMMDeviceEnumerator> {
    HRESULT __stdcall EnumAudioEndpoints(EDataFlow, DWORD, IMMDeviceCollection**) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall GetDefaultAudioEndpoint(EDataFlow, ERole, IMMDevice** d) noexcept override {
        if (S().volume < 0)
            return E_NOTFOUND;
        *d = winrt::make<SaidaFalsa>().detach();
        return S_OK;
    }
    HRESULT __stdcall GetDevice(LPCWSTR, IMMDevice**) noexcept override { return E_NOTIMPL; }
    HRESULT __stdcall RegisterEndpointNotificationCallback(IMMNotificationClient* c) noexcept override {
        A().saida.push_back(c);
        return S_OK;
    }
    HRESULT __stdcall UnregisterEndpointNotificationCallback(IMMNotificationClient* c) noexcept override {
        std::erase(A().saida, c);
        return S_OK;
    }
};

// Só o que não muda nada nem depende do computador. O resto (rádios, Wi-Fi, WMI, Não
// Perturbe, busca de arquivos, operações em arquivos) responde que não existe.
inline HRESULT WINAPI CoCreateInstance_(REFCLSID c, LPUNKNOWN fora, DWORD ctx, REFIID iid, LPVOID* p) {
    if (IsEqualCLSID(c, __uuidof(MMDeviceEnumerator))) {
        auto e = winrt::make<SomFalso>();
        return e->QueryInterface(iid, p);
    }
    if (IsEqualCLSID(c, CLSID_ShellLink) || IsEqualCLSID(c, CLSID_WICImagingFactory))
        return CoCreateInstance(c, fora, ctx, iid, p);
    *p = nullptr;
    return REGDB_E_CLASSNOTREG;
}

////////////////////////////////////////////////////////////////////////////////
// Relógio e região

inline void WINAPI GetLocalTime_(SYSTEMTIME* t) { *t = S().agora; }
inline void WINAPI GetSystemTimeAsFileTime_(FILETIME* f) { SystemTimeToFileTime(&S().agora, f); }
inline LANGID WINAPI GetUserDefaultUILanguage_() {
    return Portugues() ? MAKELANGID(LANG_PORTUGUESE, 1) : Espanhol() ? MAKELANGID(LANG_SPANISH, 3) : MAKELANGID(LANG_ENGLISH, 1);
}
inline int WINAPI GetUserDefaultLocaleName_(LPWSTR b, int n) {
    wcsncpy_s(b, (size_t)n, Regiao(), _TRUNCATE);
    return (int)wcslen(b) + 1;
}
inline int WINAPI GetTimeFormatEx_(LPCWSTR l, DWORD f, const SYSTEMTIME* t, LPCWSTR fmt, LPWSTR b, int n) {
    return GetTimeFormatEx(l ? l : Regiao(), f | LOCALE_NOUSEROVERRIDE, t, fmt, b, n);
}
inline int WINAPI GetDateFormatEx_(LPCWSTR l, DWORD f, const SYSTEMTIME* t, LPCWSTR fmt, LPWSTR b, int n, LPCWSTR cal) {
    return GetDateFormatEx(l ? l : Regiao(), f, t, fmt, b, n, cal);
}
inline int WINAPI GetLocaleInfoEx_(LPCWSTR l, LCTYPE t, LPWSTR b, int n) { return GetLocaleInfoEx(l ? l : Regiao(), t | LOCALE_NOUSEROVERRIDE, b, n); }
inline int WINAPI GetUserDefaultGeoName_(LPWSTR b, int n) {
    wcsncpy_s(b, (size_t)n, !S().pais.empty() ? S().pais.c_str() : Portugues() ? L"BR" : Espanhol() ? L"ES" : L"US", _TRUNCATE);
    return (int)wcslen(b) + 1;
}
inline DWORD WINAPI GetTimeZoneInformation_(LPTIME_ZONE_INFORMATION z) {
    *z = {};
    z->Bias = S().fuso;
    return TIME_ZONE_ID_UNKNOWN;
}

////////////////////////////////////////////////////////////////////////////////
// Tela, foco, teclado e mouse

// Os monitores falsos são os HMONITOR 1, 2, …; um de verdade passa pelo principal.
inline const Tela* Outra(HMONITOR m) {
    const uintptr_t i = (uintptr_t)m;
    return i >= 2 && i - 2 < S().outras.size() ? &S().outras[i - 2] : nullptr;
}
inline BOOL WINAPI GetMonitorInfoW_(HMONITOR m, LPMONITORINFO i) {
    const Tela* t = Outra(m);
    i->rcMonitor = i->rcWork = t ? t->r : S().tela;
    i->dwFlags = t ? 0 : MONITORINFOF_PRIMARY;
    if (i->cbSize >= sizeof(MONITORINFOEXW))
        lstrcpynW(((MONITORINFOEXW*)i)->szDevice, t ? t->nome.c_str() : L"TELA1", CCHDEVICENAME);
    return TRUE;
}
inline BOOL WINAPI EnumDisplayMonitors_(HDC, LPCRECT, MONITORENUMPROC f, LPARAM l) {
    for (uintptr_t i = 1; i <= S().outras.size() + 1; i++)
        if (!f((HMONITOR)i, nullptr, nullptr, l))
            break;
    return TRUE;
}
inline HRESULT WINAPI GetDpiForMonitor_(HMONITOR m, MONITOR_DPI_TYPE, UINT* x, UINT* y) {
    const Tela* t = Outra(m);
    *x = *y = (UINT)(96 * (t ? t->escala : S().escala) + .5f);
    return S_OK;
}
inline UINT WINAPI GetDpiForSystem_() { return (UINT)(96 * S().escala + .5f); }
inline UINT WINAPI GetDpiForWindow_(HWND) { return GetDpiForSystem_(); }
inline DWORD WINAPI GetWindowThreadProcessId_(HWND h, DWORD* pid) {
    DWORD thread = GetWindowThreadProcessId(h, pid);
    if (h && (h == S().deOutro || S().deOutros.contains(h)) && pid)
        *pid = 4;
    return thread;
}
inline HWND WINAPI GetForegroundWindow_() { return IsWindow(S().emFoco) ? S().emFoco : nullptr; }
inline BOOL WINAPI SetForegroundWindow_(HWND h) {
    S().emFoco = h;
    return TRUE;
}
inline BOOL WINAPI BringWindowToTop_(HWND) { return TRUE; }
inline BOOL WINAPI AttachThreadInput_(DWORD, DWORD, BOOL) { return TRUE; }
inline SHORT WINAPI GetAsyncKeyState_(int v) { return S().teclas.contains(v) ? (SHORT)0x8000 : 0; }
inline BOOL WINAPI GetCursorPos_(POINT* p) {
    *p = S().mouse;
    return TRUE;
}
// Na área de trabalho isolada o mouse nunca está sobre a janela: o Windows avisaria na hora
// que ele saiu, sem parar. Quem manda o aviso de saída é o teste.
inline BOOL WINAPI TrackMouseEvent_(LPTRACKMOUSEEVENT) { return TRUE; }
inline UINT WINAPI SendInput_(UINT n, LPINPUT, int) {
    S().entradas += (int)n;
    return n;
}
// Os ganchos de teclado e mouse nunca são instalados: os testes chamam as funções.
inline HHOOK WINAPI SetWindowsHookExW_(int, HOOKPROC, HINSTANCE, DWORD) { return (HHOOK)1; }

// Os temas de contraste "Deserto" (claro) e "Aquático" (escuro) do Windows. O estado e as
// cores vêm daqui: o tema de verdade do computador nunca é lido nem trocado.
inline void DefinirContraste(bool ligado, bool escuro = false) {
    auto& s = S();
    s.contraste = ligado;
    s.janela = escuro ? RGB(0x20, 0x20, 0x20) : RGB(0xFF, 0xFA, 0xEF);
    s.texto = escuro ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x3D, 0x3D, 0x3D);
    s.cinza = escuro ? RGB(0xA6, 0xA6, 0xA6) : RGB(0x67, 0x67, 0x67);
    s.destaque = escuro ? RGB(0x8E, 0xE3, 0xF0) : RGB(0x90, 0x39, 0x09);
    s.sobreDestaque = escuro ? RGB(0x26, 0x3B, 0x50) : RGB(0xFF, 0xF5, 0xE3);
    s.link = escuro ? RGB(0x75, 0xE9, 0xFC) : RGB(0x1C, 0x5E, 0x75);
}
inline DWORD WINAPI GetSysColor_(int i) {
    const auto& s = S();
    switch (i) {
        case COLOR_WINDOW: return s.janela;
        case COLOR_WINDOWTEXT: return s.texto;
        case COLOR_GRAYTEXT: return s.cinza;
        case COLOR_HIGHLIGHT: return s.destaque;
        case COLOR_HIGHLIGHTTEXT: return s.sobreDestaque;
        case COLOR_HOTLIGHT: return s.link;
    }
    return GetSysColor(i);
}
inline BOOL WINAPI UnhookWindowsHookEx_(HHOOK) { return TRUE; }
inline BOOL WINAPI SystemParametersInfoW_(UINT a, UINT b, PVOID c, UINT d) {
    if (a == SPI_GETHIGHCONTRAST) {
        ((HIGHCONTRASTW*)c)->dwFlags = S().contraste ? HCF_HIGHCONTRASTON : 0;
        return TRUE;
    }
    if (a == SPI_GETCLIENTAREAANIMATION) {
        *(BOOL*)c = S().animacoes;
        return TRUE;
    }
    if (a == SPI_GETMESSAGEDURATION) {
        *(ULONG*)c = 5;
        return TRUE;
    }
    if (a == SPI_GETDESKWALLPAPER) {
        if (b)
            *(WCHAR*)c = 0;
        return TRUE;
    }
    if (a == SPI_SETDESKWALLPAPER) {
        Efeito(L"papel de parede");
        return TRUE;
    }
    return SystemParametersInfoW(a, b, c, d);
}

////////////////////////////////////////////////////////////////////////////////
// Energia, rede e rádios

inline BOOL WINAPI GetSystemPowerStatus_(LPSYSTEM_POWER_STATUS p) {
    *p = {};
    p->ACLineStatus = S().naTomada;
    p->BatteryFlag = S().bateria < 0 ? 128 : S().naTomada ? 8 : 0;
    p->BatteryLifePercent = (BYTE)(S().bateria < 0 ? 255 : S().bateria);
    p->BatteryLifeTime = S().naTomada ? (DWORD)-1 : 3 * 3600 + 25 * 60;
    return TRUE;
}
inline ULONG WINAPI GetAdaptersAddresses_(ULONG, ULONG, PVOID, PIP_ADAPTER_ADDRESSES a, PULONG) {
    static IP_ADAPTER_GATEWAY_ADDRESS_LH saida;
    *a = {};
    a->OperStatus = IfOperStatusUp;
    a->IfType = IF_TYPE_IEEE80211;
    a->FirstGatewayAddress = &saida;
    return NO_ERROR;
}
inline HBLUETOOTH_RADIO_FIND WINAPI BluetoothFindFirstRadio_(const BLUETOOTH_FIND_RADIO_PARAMS*, HANDLE* radio) {
    if (!S().bluetooth)
        return nullptr;
    *radio = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return (HBLUETOOTH_RADIO_FIND)1;
}
inline BOOL WINAPI BluetoothFindRadioClose_(HBLUETOOTH_RADIO_FIND) { return TRUE; }
inline HPOWERNOTIFY WINAPI RegisterPowerSettingNotification_(HANDLE, LPCGUID, DWORD) { return ++A().energia, (HPOWERNOTIFY)1; }
inline BOOL WINAPI UnregisterPowerSettingNotification_(HPOWERNOTIFY) { return --A().energia, TRUE; }
inline HPOWERNOTIFY WINAPI RegisterSuspendResumeNotification_(HANDLE, DWORD) { return ++A().energia, (HPOWERNOTIFY)1; }
inline BOOL WINAPI UnregisterSuspendResumeNotification_(HPOWERNOTIFY) { return --A().energia, TRUE; }
// Aviso de bloqueio e desbloqueio da sessão: o teste manda as mensagens.
inline BOOL WINAPI WTSRegisterSessionNotification_(HWND, DWORD) { return A().sessao++, TRUE; }
inline BOOL WINAPI WTSUnRegisterSessionNotification_(HWND) { return A().sessao--, TRUE; }
inline DWORD WINAPI NotifyIpInterfaceChange_(ADDRESS_FAMILY, PIPINTERFACE_CHANGE_CALLBACK, PVOID, BOOLEAN, HANDLE* h) { return ++A().rede, *h = (HANDLE)1, NO_ERROR; }
inline DWORD WINAPI CancelMibChangeNotify2_(HANDLE) { return --A().rede, NO_ERROR; }
inline CONFIGRET WINAPI CM_Register_Notification_(PCM_NOTIFY_FILTER, PVOID, PCM_NOTIFY_CALLBACK f, PHCMNOTIFICATION h) {
    A().aparelhos++;
    A().radio = f;
    *h = (HCMNOTIFICATION)1;
    return CR_SUCCESS;
}
inline CONFIGRET WINAPI CM_Unregister_Notification_(HCMNOTIFICATION) { return --A().aparelhos, A().radio = nullptr, CR_SUCCESS; }
inline DWORD WINAPI WlanOpenHandle_(DWORD, PVOID, PDWORD versao, PHANDLE h) {
    if (!S().wifi.adaptador)
        return ERROR_SERVICE_NOT_ACTIVE;
    *versao = 2;
    *h = (HANDLE)1;
    return 0;
}
inline DWORD WINAPI WlanCloseHandle_(HANDLE, PVOID) { return 0; }
inline VOID WINAPI WlanFreeMemory_(PVOID p) { free(p); }
inline DWORD WINAPI WlanEnumInterfaces_(HANDLE, PVOID, PWLAN_INTERFACE_INFO_LIST* lista) {
    if (!S().wifi.adaptador)
        return ERROR_SERVICE_NOT_ACTIVE;
    *lista = (PWLAN_INTERFACE_INFO_LIST)calloc(1, sizeof(WLAN_INTERFACE_INFO_LIST) + sizeof(WLAN_INTERFACE_INFO));  // o vetor não conta no sizeof
    (*lista)->dwNumberOfItems = 1;
    (*lista)->InterfaceInfo[0].InterfaceGuid = {1, 2, 3, {4}};
    return 0;
}
inline DWORD WINAPI WlanQueryInterface_(HANDLE, const GUID*, WLAN_INTF_OPCODE o, PVOID, PDWORD, PVOID* dados, PWLAN_OPCODE_VALUE_TYPE) {
    if (o != wlan_intf_opcode_radio_state)
        return ERROR_NOT_SUPPORTED;
    auto* r = (WLAN_RADIO_STATE*)calloc(1, sizeof(WLAN_RADIO_STATE));
    r->dwNumberOfPhys = 1;
    r->PhyRadioState[0].dot11SoftwareRadioState = r->PhyRadioState[0].dot11HardwareRadioState = dot11_radio_state_on;
    *dados = r;
    return 0;
}
inline DWORD WINAPI WlanSetInterface_(HANDLE, const GUID*, WLAN_INTF_OPCODE, DWORD, const PVOID, PVOID) { return Efeito(L"rádio Wi-Fi"), 0; }
inline DWORD WINAPI WlanScan_(HANDLE, const GUID*, const PDOT11_SSID, const PWLAN_RAW_DATA, PVOID) { return 0; }
inline DWORD WINAPI WlanGetAvailableNetworkList_(HANDLE, const GUID*, DWORD, PVOID, PWLAN_AVAILABLE_NETWORK_LIST* lista) {
    auto& redes = S().wifi.redes;
    *lista = (PWLAN_AVAILABLE_NETWORK_LIST)calloc(1, sizeof(WLAN_AVAILABLE_NETWORK_LIST) + redes.size() * sizeof(WLAN_AVAILABLE_NETWORK));
    (*lista)->dwNumberOfItems = (DWORD)redes.size();
    for (size_t i = 0; i < redes.size(); i++) {
        auto& de = redes[i];
        auto& n = (*lista)->Network[i];
        n.dot11Ssid.uSSIDLength = (ULONG)de.nome.size();
        memcpy(n.dot11Ssid.ucSSID, de.nome.data(), de.nome.size());
        n.wlanSignalQuality = de.sinal;
        n.bSecurityEnabled = de.segura;
        n.bNetworkConnectable = TRUE;
        n.dot11BssType = de.tipo;
        n.dot11DefaultAuthAlgorithm = de.auth;
        n.dot11DefaultCipherAlgorithm = de.cifra;
        n.dwFlags = de.marcas;
    }
    return 0;
}
inline DWORD WINAPI WlanRegisterNotification_(HANDLE, DWORD fonte, BOOL, WLAN_NOTIFICATION_CALLBACK f, PVOID contexto, PVOID, PDWORD) {
    S().wifi.aviso = fonte ? f : nullptr;
    S().wifi.contexto = contexto;
    return 0;
}
// A tentativa termina na hora: o aviso sai de dentro da própria chamada.
inline DWORD WINAPI WlanConnect_(HANDLE, const GUID* adaptador, const PWLAN_CONNECTION_PARAMETERS p, PVOID) {
    auto& w = S().wifi;
    w.modo = p->wlanConnectionMode;
    w.perfil = p->strProfile ? p->strProfile : L"";
    if (w.recusaConectar)
        return w.recusaConectar;
    if (w.aviso && p->pDot11Ssid) {
        WLAN_CONNECTION_NOTIFICATION_DATA dados{};
        dados.dot11Ssid = *p->pDot11Ssid;
        dados.wlanReasonCode = w.motivo;
        WLAN_NOTIFICATION_DATA n{};
        n.NotificationSource = WLAN_NOTIFICATION_SOURCE_ACM;
        n.NotificationCode = wlan_notification_acm_connection_complete;
        n.InterfaceGuid = *adaptador;
        n.dwDataSize = sizeof dados;
        n.pData = &dados;
        w.aviso(&n, w.contexto);
    }
    return 0;
}
inline DWORD WINAPI WlanSaveTemporaryProfile_(HANDLE, const GUID*, LPCWSTR, LPCWSTR, DWORD marcas, BOOL sobrescrever, PVOID) {
    auto& w = S().wifi;
    if (sobrescrever)
        Efeito(L"sobrescrever rede");
    w.salvos.push_back(marcas);
    return marcas ? 0 : w.recusaSalvar;
}
inline CONFIGRET WINAPI CM_Get_Device_ID_List_SizeW_(PULONG n, PCWSTR, ULONG) {
    *n = 0;
    return CR_FAILURE;
}

////////////////////////////////////////////////////////////////////////////////
// Conta, pastas e apps do computador

inline BOOL WINAPI GetUserNameW_(LPWSTR b, LPDWORD n) {
    wcsncpy_s(b, *n, S().usuario.c_str(), _TRUNCATE);
    return TRUE;
}
// Só a pasta de recentes falsa. O perfil e as demais pastas não são lidos.
inline HRESULT WINAPI SHGetFolderPathW_(HWND, int pasta, HANDLE, DWORD, LPWSTR b) {
    b[0] = 0;
    if (pasta != CSIDL_RECENT || S().recentes.empty())
        return E_FAIL;
    wcsncpy_s(b, MAX_PATH, S().recentes.c_str(), _TRUNCATE);
    return S_OK;
}
inline HRESULT WINAPI SHGetKnownFolderItem_(REFKNOWNFOLDERID, KNOWN_FOLDER_FLAG, HANDLE, REFIID, void** p) {
    *p = nullptr;
    return E_FAIL;
}
inline HRESULT WINAPI SHQueryRecycleBinW_(LPCWSTR, LPSHQUERYRBINFO r) {
    S().consultasLixeira++;
    r->i64NumItems = 0;
    r->i64Size = 0;
    return S_OK;
}

////////////////////////////////////////////////////////////////////////////////
// Ações que não podem acontecer durante um teste

// Como o Windows, só remove o espaço de uma janela que o reservou.
inline UINT_PTR WINAPI SHAppBarMessage_(DWORD m, PAPPBARDATA d) {
    if (m == ABM_NEW) {
        S().barras[d->hWnd] = {};
        return ++S().barrasRegistradas, TRUE;
    }
    if (m == ABM_REMOVE && S().barras.erase(d->hWnd))
        S().barrasRemovidas++;
    if (m == ABM_SETPOS && S().barras.contains(d->hWnd))
        S().barras[d->hWnd] = d->rc;
    return m == ABM_GETSTATE ? ABS_ALWAYSONTOP : TRUE;
}
inline BOOL WINAPI ShellExecuteExW_(SHELLEXECUTEINFOW* x) {
    S().parametros = x->lpParameters ? x->lpParameters : L"";
    Efeito(std::wstring(L"abrir ") + (x->lpFile ? x->lpFile : L""));
    return TRUE;
}
inline HRESULT WINAPI SHEmptyRecycleBinW_(HWND, LPCWSTR, DWORD) { return Efeito(L"esvaziar Lixeira"), S_OK; }
inline BOOL WINAPI SHObjectProperties_(HWND, DWORD, PCWSTR, PCWSTR) { return Efeito(L"propriedades"), TRUE; }
inline HRESULT WINAPI SHOpenWithDialog_(HWND, const OPENASINFO*) { return Efeito(L"abrir com"), S_OK; }
inline BOOL WINAPI LockWorkStation_() { return Efeito(L"bloquear"), TRUE; }
inline BOOL WINAPI ExitWindowsEx_(UINT, DWORD) { return Efeito(L"encerrar sessão ou desligar"), TRUE; }
inline BOOLEAN WINAPI SetSuspendState_(BOOLEAN, BOOLEAN, BOOLEAN) { return Efeito(L"suspender"), TRUE; }
inline BOOL WINAPI CreateProcessW_(LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION) {
    return Efeito(L"criar processo"), FALSE;
}
inline LRESULT WINAPI SendMessageTimeoutW_(HWND h, UINT m, WPARAM w, LPARAM l, UINT f, UINT t, PDWORD_PTR r) {
    if (h == HWND_BROADCAST)
        return Efeito(L"aviso a todas as janelas"), TRUE;
    return SendMessageTimeoutW(h, m, w, l, f, t, r);
}
inline BOOL WINAPI OpenClipboard_(HWND) { return Efeito(L"área de transferência"), !S().colar.empty(); }
inline BOOL WINAPI CloseClipboard_() { return TRUE; }
inline BOOL WINAPI EmptyClipboard_() { return Efeito(L"esvaziar a área de transferência"), TRUE; }
inline HANDLE WINAPI SetClipboardData_(UINT, HANDLE) { return Efeito(L"copiar para a área de transferência"), nullptr; }
inline HANDLE WINAPI GetClipboardData_(UINT) {
    const size_t cb = (S().colar.size() + 1) * sizeof(wchar_t);
    static HGLOBAL g;
    if (g)
        GlobalFree(g);
    g = GlobalAlloc(GMEM_MOVEABLE, cb);
    memcpy(GlobalLock(g), S().colar.c_str(), cb);
    GlobalUnlock(g);
    return g;
}
// Placa de vídeo simulada pelo Windows (WARP): o mesmo desenho em qualquer computador.
inline HRESULT WINAPI D3D11CreateDevice_(IDXGIAdapter* a, D3D_DRIVER_TYPE, HMODULE s, UINT f, const D3D_FEATURE_LEVEL* n, UINT c, UINT v, ID3D11Device** d,
                                  D3D_FEATURE_LEVEL* o, ID3D11DeviceContext** x) {
    return D3D11CreateDevice(a, D3D_DRIVER_TYPE_WARP, s, f, n, c, v, d, o, x);
}

// Para o teste rodar coisas na thread da interface: um gancho de verdade, nela só.
inline HHOOK GanchoDeTeste(HOOKPROC p, DWORD thread) { return SetWindowsHookExW(WH_GETMESSAGE, p, nullptr, thread); }

}  // namespace falso

// O próprio mod declara esta função, então ela fica fora do namespace.
extern "C" BOOLEAN WINAPI GetUserNameExW_(int, LPWSTR b, PULONG n) {
    wcsncpy_s(b, *n, falso::S().usuario.c_str(), _TRUNCATE);
    return TRUE;
}

#undef Wh_Log
#define Wh_Log(m, ...) falso::Wh_Log_(m __VA_OPT__(,) __VA_ARGS__)
#define Wh_GetIntSetting falso::Wh_GetIntSetting_
#define Wh_GetStringSetting falso::Wh_GetStringSetting_
#define Wh_FreeStringSetting falso::Wh_FreeStringSetting_
#define Wh_GetIntValue falso::Wh_GetIntValue_
#define Wh_SetIntValue falso::Wh_SetIntValue_
#define Wh_GetStringValue falso::Wh_GetStringValue_
#define Wh_SetStringValue falso::Wh_SetStringValue_
#define Wh_SetFunctionHook falso::Wh_SetFunctionHook_
#define Wh_GetUrlContent falso::Wh_GetUrlContent_
#define Wh_FreeUrlContent falso::Wh_FreeUrlContent_

#define RegGetValueW falso::RegGetValueW_
#define RegSetKeyValueW falso::RegSetKeyValueW_
#define CoCreateInstance falso::CoCreateInstance_
#define GetLocalTime falso::GetLocalTime_
#define GetSystemTimeAsFileTime falso::GetSystemTimeAsFileTime_
#define GetUserDefaultUILanguage falso::GetUserDefaultUILanguage_
#define GetUserDefaultLocaleName falso::GetUserDefaultLocaleName_
#define GetTimeFormatEx falso::GetTimeFormatEx_
#define GetDateFormatEx falso::GetDateFormatEx_
#define GetLocaleInfoEx falso::GetLocaleInfoEx_
#define GetUserDefaultGeoName falso::GetUserDefaultGeoName_
#define GetTimeZoneInformation falso::GetTimeZoneInformation_
#define GetMonitorInfoW falso::GetMonitorInfoW_
#define EnumDisplayMonitors falso::EnumDisplayMonitors_
#define GetDpiForMonitor falso::GetDpiForMonitor_
#define GetDpiForSystem falso::GetDpiForSystem_
#define GetDpiForWindow falso::GetDpiForWindow_
#define GetWindowThreadProcessId falso::GetWindowThreadProcessId_
#define GetForegroundWindow falso::GetForegroundWindow_
#define SetForegroundWindow falso::SetForegroundWindow_
#define BringWindowToTop falso::BringWindowToTop_
#define AttachThreadInput falso::AttachThreadInput_
#define GetAsyncKeyState falso::GetAsyncKeyState_
#define GetCursorPos falso::GetCursorPos_
#define TrackMouseEvent falso::TrackMouseEvent_
#define SendInput falso::SendInput_
#define SetWindowsHookExW falso::SetWindowsHookExW_
#define UnhookWindowsHookEx falso::UnhookWindowsHookEx_
#define SystemParametersInfoW falso::SystemParametersInfoW_
#define GetSysColor falso::GetSysColor_
#define GetSystemPowerStatus falso::GetSystemPowerStatus_
#define GetAdaptersAddresses falso::GetAdaptersAddresses_
#define BluetoothFindFirstRadio falso::BluetoothFindFirstRadio_
#define BluetoothFindRadioClose falso::BluetoothFindRadioClose_
#define WlanOpenHandle falso::WlanOpenHandle_
#define WlanCloseHandle falso::WlanCloseHandle_
#define WlanFreeMemory falso::WlanFreeMemory_
#define WlanEnumInterfaces falso::WlanEnumInterfaces_
#define WlanQueryInterface falso::WlanQueryInterface_
#define WlanSetInterface falso::WlanSetInterface_
#define WlanScan falso::WlanScan_
#define WlanGetAvailableNetworkList falso::WlanGetAvailableNetworkList_
#define WlanRegisterNotification falso::WlanRegisterNotification_
#define WlanConnect falso::WlanConnect_
#define WlanSaveTemporaryProfile falso::WlanSaveTemporaryProfile_
#define RegisterPowerSettingNotification falso::RegisterPowerSettingNotification_
#define UnregisterPowerSettingNotification falso::UnregisterPowerSettingNotification_
#define RegisterSuspendResumeNotification falso::RegisterSuspendResumeNotification_
#define UnregisterSuspendResumeNotification falso::UnregisterSuspendResumeNotification_
#define WTSRegisterSessionNotification falso::WTSRegisterSessionNotification_
#define WTSUnRegisterSessionNotification falso::WTSUnRegisterSessionNotification_
#define NotifyIpInterfaceChange falso::NotifyIpInterfaceChange_
#define CancelMibChangeNotify2 falso::CancelMibChangeNotify2_
#define CM_Register_Notification falso::CM_Register_Notification_
#define CM_Unregister_Notification falso::CM_Unregister_Notification_
#define CM_Get_Device_ID_List_SizeW falso::CM_Get_Device_ID_List_SizeW_
#define GetUserNameExW GetUserNameExW_
#define GetUserNameW falso::GetUserNameW_
#define SHGetFolderPathW falso::SHGetFolderPathW_
#define SHGetKnownFolderItem falso::SHGetKnownFolderItem_
#define SHQueryRecycleBinW falso::SHQueryRecycleBinW_
#define SHAppBarMessage falso::SHAppBarMessage_
#define ShellExecuteExW falso::ShellExecuteExW_
#define SHEmptyRecycleBinW falso::SHEmptyRecycleBinW_
#define SHObjectProperties falso::SHObjectProperties_
#define SHOpenWithDialog falso::SHOpenWithDialog_
#define LockWorkStation falso::LockWorkStation_
#define ExitWindowsEx falso::ExitWindowsEx_
#define SetSuspendState falso::SetSuspendState_
#define CreateProcessW falso::CreateProcessW_
#define SendMessageTimeoutW falso::SendMessageTimeoutW_
#define OpenClipboard falso::OpenClipboard_
#define CloseClipboard falso::CloseClipboard_
#define EmptyClipboard falso::EmptyClipboard_
#define SetClipboardData falso::SetClipboardData_
#define GetClipboardData falso::GetClipboardData_
#define D3D11CreateDevice falso::D3D11CreateDevice_
#define DwmRegisterThumbnail falso::DwmRegisterThumbnail_
#define DwmQueryThumbnailSourceSize falso::DwmQueryThumbnailSourceSize_
#define DwmUpdateThumbnailProperties falso::DwmUpdateThumbnailProperties_
#define DwmUnregisterThumbnail falso::DwmUnregisterThumbnail_
#define GetSystemMetricsForDpi falso::GetSystemMetricsForDpi_
