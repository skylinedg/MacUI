////////////////////////////////////////////////////////////////////////////////
// Parte 1: código comum aos dois lados do mod
//
// O mod tem dois lados. A interface (barra, Dock, Iniciar, Central de Controle)
// roda em um processo windhawk.exe dedicado: veja `namespace Ui`. A moldura das
// janelas, os menus e o Explorador são alterados dentro de cada app: veja
// `namespace Win`.

HINSTANCE g_inst;
// Idioma da interface: português quando o Windows está em português, inglês nos demais.
static const bool g_portuguese = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
static PCWSTR Tr(PCWSTR pt, PCWSTR en) { return g_portuguese ? pt : en; }

std::wstring g_fontText, g_fontIcon = L"Segoe Fluent Icons";

static std::wstring Lower(std::wstring s) {
    CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}

static std::wstring StrSetting(PCWSTR name) {
    PCWSTR p = Wh_GetStringSetting(name);
    std::wstring s = p ? p : L"";
    Wh_FreeStringSetting(p);
    return s;
}
