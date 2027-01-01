////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;
HANDLE g_toolModStartThread;
HANDLE g_toolModStopEvent;
bool g_toolModStarted;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

// Em uma atualização ou reinício, a interface anterior ainda pode estar saindo:
// esta espera a vez, por até 20 s. A espera não pode ficar no Wh_ModInit,
// porque enquanto ele não volta o Windhawk mostra a janela "Tarefas de
// modificação em andamento".
DWORD WINAPI ToolModStartThread(void*) {
    for (int i = 0; i < 100; i++) {
        // Nulo quando a outra é de administrador e esta não: também é esperar.
        HANDLE mutex =
            CreateMutex(nullptr, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (mutex && GetLastError() != ERROR_ALREADY_EXISTS) {
            g_toolModProcessMutex = mutex;
            if (!WhTool_ModInit()) {
                ExitProcess(1);
            }
            g_toolModStarted = true;
            return 0;
        }

        // O mutex só some quando o outro processo termina.
        if (mutex) {
            CloseHandle(mutex);
        }
        if (WaitForSingleObject(g_toolModStopEvent, 200) == WAIT_OBJECT_0) {
            return 0;
        }
    }

    Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
    ExitProcess(1);
}

// Administrador em uma conta que normalmente roda sem essa permissão. Com o UAC
// desligado todos os processos são assim de origem, e não contam.
bool IsElevatedProcess() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }

    TOKEN_ELEVATION_TYPE type;
    DWORD size;
    bool elevated = GetTokenInformation(token, TokenElevationType, &type,
                                        sizeof(type), &size) &&
                    type == TokenElevationTypeFull;
    CloseHandle(token);
    return elevated;
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModStopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_toolModStartThread =
            CreateThread(nullptr, 0, ToolModStartThread, nullptr, 0, nullptr);
        if (!g_toolModStopEvent || !g_toolModStartThread) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    // Um processo elevado (como o "windhawk.exe -restart" do instalador) não
    // abre a interface: ela e tudo o que o Dock abrisse virariam administrador.
    // A bandeja do Windhawk, sem essa permissão, abre a dela.
    if (!g_isToolModProcessLauncher || IsElevatedProcess()) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    // Antes, encerra a espera: a interface não pode entrar durante a saída.
    SetEvent(g_toolModStopEvent);
    WaitForSingleObject(g_toolModStartThread, INFINITE);
    if (g_toolModStarted) {
        WhTool_ModUninit();
    }
    ExitProcess(0);
}

#undef Wh_ModInit
#undef Wh_ModAfterInit
#undef Wh_ModSettingsChanged
#undef Wh_ModUninit

////////////////////////////////////////////////////////////////////////////////
// Entradas do mod: a interface no windhawk.exe, as janelas nos demais processos

bool g_shellSide;

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR exe = wcsrchr(path, L'\\');
    g_shellSide = exe && !_wcsicmp(exe + 1, L"windhawk.exe");
    return g_shellSide ? ToolMod_ModInit() : Win::Init();
}

void Wh_ModAfterInit() {
    if (g_shellSide) {
        ToolMod_ModAfterInit();
        return;
    }
    Win::AfterInit();
#ifdef _WIN64
    Flyouts::Start();
#endif
}

void Wh_ModSettingsChanged() {
    if (g_shellSide) {
        ToolMod_ModSettingsChanged();
        return;
    }
    Win::SettingsChanged();
#ifdef _WIN64
    Flyouts::SettingsChanged();
#endif
}

void Wh_ModUninit() {
    if (g_shellSide) {
        ToolMod_ModUninit();
        return;
    }
#ifdef _WIN64
    Flyouts::Stop();
#endif
    Win::Uninit();
}
