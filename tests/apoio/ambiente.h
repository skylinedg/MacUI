// Preparação comum: a interface do mod criada dentro do teste, com o sistema falso.
#pragma once

namespace ambiente {

using namespace Ui;

inline void Esperar(int ms) {
    ULONGLONG fim = GetTickCount64() + ms;
    MSG m;
    do {
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        Sleep(2);
    } while (GetTickCount64() < fim);
}

// Padrões do mod mais as opções dos testes.
inline void Opcoes(const wchar_t* mod) {
    if (!falso::CarregarPadroes(mod)) {
        fwprintf(stderr, L"Não li as opções de %s\n", mod);
        ExitProcess(2);
    }
    falso::Definir("dockBehavior", "always");
    falso::Definir("dockTaskbarPins", "false");
    falso::Definir("dockRunningApps", "false");
    falso::Definir("dockExtraApps", ficticio::kDock);
    falso::Definir("wallpaper", "\"\"");
    falso::Definir("font", "Segoe UI Variable Text");
    falso::Definir("weatherLocation", "Cidade");
    falso::Guardados()[L"startImported"] = L"1";
    PCWSTR explorer = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
    falso::RegistrarDword(HKEY_CURRENT_USER, explorer, L"Start_TrackDocs", 0);
}

// O mesmo que a thread da interface faz, sem ganchos, sem a thread que lê o sistema e sem
// mexer no computador.
inline void IniciarThread() {
    g_inst = GetModuleHandleW(nullptr);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    static auto& dq = *new com_ptr<ABI::Windows::System::IDispatcherQueueController>;  // nunca destruído, como no mod
    CreateDispatcherQueueController({sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE}, dq.put());
    g_ctl = MakeWindow(L"MacUI.Control", SafeProc<ControlProc>, WS_EX_TOOLWINDOW, WS_POPUP, {});
}

inline void CriarInterface(const wchar_t* mod) {
    Opcoes(mod);
    IniciarThread();
    LoadSettings();
    ficticio::Apps();
    CreateUi();
    Esperar(50);
    ficticio::Clima();
    PaintWidgets();
}

// Uma janela qualquer, para fazer o papel do app em uso.
inline HWND JanelaDeExemplo(PCWSTR titulo) {
    HWND h = MakeWindow(L"MacUI.Teste.App", DefWindowProcW, 0, WS_OVERLAPPEDWINDOW, {200, 150, 700, 500});
    SetWindowTextW(h, titulo);
    ShowWindow(h, SW_SHOWNOACTIVATE);
    return h;
}

}  // namespace ambiente
