////////////////////////////////////////////////////////////////////////////////
// Parte 1: código comum aos dois lados do mod
//
// O mod tem dois lados. A interface (barra, Dock, Iniciar, Central de Controle)
// roda em um processo windhawk.exe dedicado: veja `namespace Ui`. A moldura das
// janelas, os menus e o Explorador são alterados dentro de cada app: veja
// `namespace Win`.

HINSTANCE g_inst;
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
