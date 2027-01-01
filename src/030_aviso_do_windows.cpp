////////////////////////////////////////////////////////////////////////////////
// Ocultar o aviso do Windows (experimental, desligado por padrão)
//
// A DLL dentro do ShellExperienceHost só esconde um aviso enquanto a interface confirma, a
// cada meio segundo, que a ilha o está mostrando. Atravessam só resumos dos textos. Em
// qualquer dúvida (interface fechada ou travada, outra versão, sem permissão, tela cheia,
// aviso com botões ou campos) o aviso do Windows aparece como sempre.

namespace Veil {

constexpr DWORD kMagic = 0x4D55564C, kYes = 0x4D555953, kProtocol = 1;
constexpr DWORD kMax = 24;
constexpr ULONGLONG kTry = 2000, kRenew = 500;  // quanto insiste, e de quanto em quanto renova
constexpr UINT kAnswerMs = 150;                 // interface que não responde nisso está travada

struct Ask {
    DWORD magic, protocol, count, reserved;
    uint64_t build, hash[kMax];
};
static_assert(sizeof(Ask) == 24 + kMax * 8);  // igual em 32 e 64 bits

// Resumo de um texto, sem contar espaços nem marcas de direção. 0: não há texto.
static uint64_t Hash(std::wstring_view s) {
    uint64_t h = 14695981039346656037ull;
    bool any = false;
    for (wchar_t c : s) {
        if (iswspace(c) || c < 32 || (c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) || (c >= 0x2066 && c <= 0x2069))
            continue;
        h = (h ^ (uint16_t)c) * 1099511628211ull;
        any = true;
    }
    return any ? h : 0;
}

// Um botão com letras é uma ação; os de fechar e de opções têm só o desenho (área privada).
static bool Named(std::wstring_view s) {
    return std::any_of(s.begin(), s.end(), [](wchar_t c) { return !iswspace(c) && (c < 0xE000 || c > 0xF8FF); });
}

enum class Role { Other, Text, Button, Input, Collapsed };
struct Part {
    Role role = Role::Other;
    std::wstring text;
};

// Percorre a árvore de um aviso e junta os resumos dos textos. `actions`: há botões com
// nome, campos ou progresso, que só o aviso do Windows atende (ou a árvore é grande demais
// para se ter certeza).
template <class Node, class Look, class Kids>
static void Read(const Node& n, const Look& look, const Kids& kids, std::vector<uint64_t>& out, bool& actions, bool button = false, int depth = 0) {
    if (depth > 64 || out.size() >= kMax) {
        actions = true;
        return;
    }
    Part p = look(n);
    if (p.role == Role::Collapsed)
        return;
    button |= p.role == Role::Button;
    actions |= p.role == Role::Input || (button && Named(p.text));
    if (p.role == Role::Text && !button)
        if (uint64_t h = Hash(p.text))
            out.push_back(h);
    for (auto& k : kids(n))
        Read(k, look, kids, out, actions, button, depth + 1);
}

// O que a DLL faz com um aviso a cada volta do relógio dela.
struct Lease {
    enum Act { Keep, Hide, Show };
    std::vector<uint64_t> texts;
    bool hidden = false, done = false;  // `done`: deste conteúdo não se esconde mais
    ULONGLONG since = 0, asked = 0;

    template <class Confirm>
    Act Step(const std::vector<uint64_t>& now, bool actions, ULONGLONG t, const Confirm& confirm) {
        if (now != texts) {  // o Windows reaproveita a mesma caixa para o aviso seguinte
            texts = now;
            since = t;
            done = false;
            if (hidden) {
                hidden = false;
                return Show;
            }
        }
        if (actions || texts.empty()) {
            done |= actions;
            if (hidden) {
                hidden = false;
                return Show;
            }
            return Keep;
        }
        if (hidden) {
            if (t - asked < kRenew)
                return Keep;
            asked = t;
            if (confirm(texts))
                return Keep;
            hidden = false;  // voltou a aparecer: não some de novo
            done = true;
            return Show;
        }
        if (done || t - since > kTry) {
            done = true;
            return Keep;
        }
        if (!confirm(texts))
            return Keep;
        hidden = true;
        asked = t;
        return Hide;
    }
};

static uint64_t Build() {
    return Hash(WH_MOD_VERSION);
}

// Pergunta à interface se a ilha está mostrando um aviso com estes textos.
static bool Confirm(const std::vector<uint64_t>& texts) {
    HWND w = FindWindowW(L"MacUI.Control", nullptr);
    if (!w || texts.empty() || texts.size() > kMax)
        return false;
    Ask a{kMagic, kProtocol, (DWORD)texts.size(), 0, Build(), {}};
    std::copy(texts.begin(), texts.end(), a.hash);
    COPYDATASTRUCT cd{kMagic, sizeof a, &a};
    DWORD_PTR answer = 0;
    return SendMessageTimeoutW(w, WM_COPYDATA, 0, (LPARAM)&cd, SMTO_ABORTIFHUNG | SMTO_BLOCK, kAnswerMs, &answer) && answer == kYes;
}

}  // namespace Veil
