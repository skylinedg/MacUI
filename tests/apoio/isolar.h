// Roda o teste de novo em uma área de trabalho própria, que não aparece na tela: as
// janelas do mod não piscam na frente de quem está usando o computador, e o teste não
// enxerga as janelas abertas. Vem antes de falso.h, porque usa o sistema de verdade.
#pragma once

namespace isolar {

inline bool Filho() { return !!getenv("MACUI_FILHO"); }

// Devolve o código de saída do filho.
inline int Rodar(DWORD limiteMs) {
    std::wstring nome = L"macui-teste-" + std::to_wstring(GetCurrentProcessId());
    HDESK d = CreateDesktopW(nome.c_str(), nullptr, nullptr, 0, GENERIC_ALL, nullptr);
    if (!d) {
        fprintf(stderr, "Não criei a área de trabalho isolada (erro %lu)\n", GetLastError());
        return 2;
    }
    SetEnvironmentVariableA("MACUI_FILHO", "1");
    std::wstring linha = GetCommandLineW();
    STARTUPINFOW si{sizeof si};
    si.lpDesktop = nome.data();
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(nullptr, linha.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi)) {
        fprintf(stderr, "Não iniciei o teste isolado (erro %lu)\n", GetLastError());
        return 2;
    }
    DWORD codigo = 9;
    if (WaitForSingleObject(pi.hProcess, limiteMs) != WAIT_OBJECT_0) {
        fprintf(stderr, "O teste passou de %lu s e foi encerrado\n", limiteMs / 1000);
        TerminateProcess(pi.hProcess, 8);
        WaitForSingleObject(pi.hProcess, 5000);
    }
    GetExitCodeProcess(pi.hProcess, &codigo);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    CloseDesktop(d);
    if (codigo >= 0x80000000)
        fprintf(stderr, "O teste terminou com a exceção %08lx\n", codigo);
    return (int)codigo;
}

}  // namespace isolar
