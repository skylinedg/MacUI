// Programa de teste do MacUI: o macui.wh.cpp inteiro, sem o Windhawk, com um sistema
// falso em volta. Compilado e chamado pelo testar.ps1; veja o README desta pasta.
//
//   teste.exe casos    <macui.wh.cpp>
//   teste.exe uso      <macui.wh.cpp>
//   teste.exe cenas    <macui.wh.cpp> <pasta> <LxA@dpi> <claro|escuro>
//   teste.exe comparar <referencias> <novas> <diferencas>

#include "apoio/incluir.h"
#include "apoio/isolar.h"
#include "apoio/falso.h"

#include "../macui.wh.cpp"

#include "apoio/imagem.h"
#include "apoio/compositor.h"
#include "apoio/ficticio.h"
#include "apoio/ambiente.h"

#include "casos.h"
#include "cenas.h"
#include "uso.h"
#include "apoio/comparar.h"

static int Rodar(int n, wchar_t** a) {
    std::wstring modo = n > 1 ? a[1] : L"";
    if (modo == L"comparar" && n == 5)
        return comparar::Rodar(a[2], a[3], a[4]);
    if (!((modo == L"casos" || modo == L"uso") && n == 3) && !(modo == L"cenas" && n == 6)) {
        fprintf(stderr, "Uso: veja o começo de tests\\principal.cpp\n");
        return 2;
    }
    if (!isolar::Filho())
        return isolar::Rodar(240000);
    if (modo == L"casos")
        return casos::Rodar(a[2]);
    if (modo == L"uso")
        return uso::Rodar(a[2]);
    return cenas::Rodar(a[2], a[3], a[4], !wcscmp(a[5], L"escuro"));
}

int wmain(int n, wchar_t** a) {

    setvbuf(stderr, nullptr, _IONBF, 0);
    SetConsoleOutputCP(CP_UTF8);
    _wsetlocale(LC_ALL, L".UTF-8");
    int codigo = Rodar(n, a);
    fflush(stdout);
    // Sem destruir os objetos globais do mod, como no processo de verdade.
    ExitProcess((UINT)codigo);
}
