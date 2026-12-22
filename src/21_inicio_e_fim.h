// 21_inicio_e_fim.h: thread da interface, início e encerramento do app
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// UI thread

HANDLE g_uiThread;

DWORD WINAPI UiThreadProc(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    // (The settings window lists the microphones.)
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    Overlay overlay;
    if (!overlay.Create()) {
        overlay.Destroy();
        if (SUCCEEDED(com)) {
            CoUninitialize();
        }
        return 0;
    }
    if (g_stopping) {
        // AppShutdown may have looked for g_overlayWnd before it was set.
        PostMessage(overlay.Hwnd(), WM_APP_QUIT, 0, 0);
    }
    SettingsWindow settings;
    g_settingsUi = &settings;
    TrayIcon tray;
    bool trayShown = false;
    auto syncTray = [&] {
        const bool want = CurrentSettings().showTrayIcon;
        if (want && !trayShown) {
            trayShown = tray.Create();
        } else if (!want && trayShown) {
            tray.Destroy();
            trayShown = false;
        }
    };
    syncTray();
    // The first run: the wizard (once; closing it counts).
    if (!CurrentConfig().onboarded) {
        settings.Open(Page::Wizard);
    }
    // The app the user works in, for the tray's actions (an event: called
    // only when the foreground window changes).
    if (const HWND foreground = GetForegroundWindow(); IsAppWindow(foreground)) {
        g_lastAppWindow = foreground;
    }
    const HWINEVENTHOOK foregroundHook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                        ForegroundChanged, 0, 0,
                        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == overlay.Hwnd() && msg.message == WM_APP_RELOAD) {
            syncTray();
        }
        if (msg.hwnd == overlay.Hwnd() && msg.message == WM_APP_KEY_WINDOW) {
            settings.Open(Page::Providers);
            continue;
        }
        if (msg.hwnd == overlay.Hwnd() && msg.message == WM_APP_OPEN_SETTINGS) {
            settings.Open(Page::Home);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    // After the loop, always: a menu or a window drag open when the mod
    // stops delivers WM_APP_QUIT straight to the overlay, past this loop.
    settings.Close();
    if (trayShown) {
        tray.Destroy();
        trayShown = false;
    }
    if (foregroundHook) {
        UnhookWinEvent(foregroundHook);
    }
    overlay.Destroy();
    settings.Release();
    g_settingsUi = nullptr;
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Lifecycle

bool RegisterClasses() {
    WNDCLASSEX overlayClass{sizeof(overlayClass)};
    overlayClass.lpfnWndProc = Overlay::WndProc;
    overlayClass.hInstance = g_module;
    overlayClass.lpszClassName = kOverlayClass;
    WNDCLASSEX settingsClass{sizeof(settingsClass)};
    settingsClass.lpfnWndProc = SettingsWindow::WndProc;
    settingsClass.hInstance = g_module;
    settingsClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    settingsClass.lpszClassName = kSettingsClass;
    WNDCLASSEX trayClass{sizeof(trayClass)};
    trayClass.lpfnWndProc = TrayIcon::WndProc;
    trayClass.hInstance = g_module;
    trayClass.lpszClassName = kTrayClass;
    WNDCLASSEX glassClass{sizeof(glassClass)};
    glassClass.lpfnWndProc = GlassWndProc;
    glassClass.hInstance = g_module;
    glassClass.lpszClassName = kGlassClass;
    if (!RegisterClassEx(&overlayClass)) {
        Log(L"RegisterClassEx failed: %u", GetLastError());
        return false;
    }
    if (!RegisterClassEx(&settingsClass)) {
        Log(L"RegisterClassEx failed: %u", GetLastError());
        UnregisterClass(kOverlayClass, g_module);
        return false;
    }
    if (!RegisterClassEx(&trayClass)) {
        Log(L"RegisterClassEx failed: %u", GetLastError());
        UnregisterClass(kOverlayClass, g_module);
        UnregisterClass(kSettingsClass, g_module);
        return false;
    }
    if (!RegisterClassEx(&glassClass)) {
        Log(L"RegisterClassEx failed: %u", GetLastError());
        UnregisterClass(kOverlayClass, g_module);
        UnregisterClass(kSettingsClass, g_module);
        UnregisterClass(kTrayClass, g_module);
        return false;
    }
    return true;
}

BOOL AppInit() {
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      (LPCWSTR)&AppInit, &g_module);
    // (The texts' language is set once the configuration is read.)
    g_userSid = CurrentUserSid();
    if (g_userSid.empty()) {
        Log(L"No user SID");
        return FALSE;
    }
    LoadConfig();
    InitWordLists();
    ApplyUiLanguage(CurrentConfig().uiLanguage);
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !RegisterClasses()) {
        return FALSE;
    }
    g_ctlThread = CreateThread(nullptr, 0, ControlThreadProc, nullptr, 0, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    if (!g_ctlThread || !g_uiThread) {
        // (The process exits: nothing to stop.)
        Log(L"CreateThread failed");
        return FALSE;
    }
    return TRUE;
}

void AppShutdown() {
    g_stopping = true;
    SetEvent(g_stopEvent);
    // A reunião em andamento: o que já foi transcrito fica no arquivo.
    StopMeetingForShutdown();
    if (g_ctlThread) {
        {
            std::lock_guard guard(g_ctlLock);
            g_ctlQuit = true;
        }
        g_ctlCondition.notify_one();
        WaitForSingleObject(g_ctlThread, INFINITE);
        CloseHandle(g_ctlThread);
        g_ctlThread = nullptr;
    }
    {
        // (No job starts after this: StartJob checks g_stopping under it.)
        std::lock_guard guard(g_jobsLock);
    }
    StopJobs();
    if (g_uiThread) {
        if (HWND hwnd = g_overlayWnd) {
            PostMessage(hwnd, WM_APP_QUIT, 0, 0);
        }
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    UnregisterClass(kOverlayClass, g_module);
    UnregisterClass(kSettingsClass, g_module);
    UnregisterClass(kTrayClass, g_module);
    UnregisterClass(kGlassClass, g_module);
    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
}

