// 20_bandeja.h: o ícone perto do relógio e o menu dele
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Notification area icon (UI thread): a menu for the choices of the moment

constexpr UINT kCmdStyle = 100;
constexpr UINT kCmdStrength = 200;
constexpr UINT kCmdTranslate = 300;
constexpr UINT kCmdTheme = 400;
constexpr UINT kCmdPreview = 500;
constexpr UINT kCmdFillers = 501;
constexpr UINT kCmdKey = 502;
constexpr UINT kCmdReport = 503;
constexpr UINT kCmdSettings = 504;
constexpr UINT kCmdDictate = 505;
constexpr UINT kCmdPasteLast = 506;
constexpr UINT kCmdProgramNames = 509;
constexpr UINT kCmdReplacements = 510;
constexpr UINT kCmdWorkDictionary = 511;
constexpr UINT kCmdAskAi = 512;
constexpr UINT kCmdMeeting = 513;
constexpr UINT kCmdAutostart = 507;
constexpr UINT kCmdQuit = 508;

constexpr const char* kStrengths[] = {"light", "medium", "strong"};
constexpr const char* kThemes[] = {"system", "light", "dark"};

// O id do ícone. O Windows 11 guarda cada ícone por programa e id (é assim
// que ele lembra se o usuário deixou o ícone sempre visível): um hash fixo do
// id do app, igual entre uma execução e outra.
UINT TrayIconId() {
    UINT hash = 2166136261u;
    for (PCWSTR p = APP_ID; *p; p++) {
        hash = (hash ^ (UINT)*p) * 16777619u;
    }
    return hash | 0x80000000u;
}

class TrayIcon {
   public:
    bool Create();
    void Destroy();
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

   private:
    void Add();
    void ShowMenu();
    void Run(UINT command);

    HWND m_hwnd = nullptr;
    HICON m_icon = nullptr;
    UINT m_taskbarCreated = 0;
};

bool TrayIcon::Create() {
    m_taskbarCreated = RegisterWindowMessage(L"TaskbarCreated");
    m_hwnd = CreateWindowEx(WS_EX_TOOLWINDOW, kTrayClass, L"AI Voice Typing",
                            WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_module,
                            this);
    if (!m_hwnd) {
        Log(L"Tray window not created: %u", GetLastError());
        return false;
    }
    Add();
    return true;
}

void TrayIcon::Add() {
    if (m_icon) {
        DestroyIcon(m_icon);
    }
    m_icon = MakeMarkIcon(GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForWindow(m_hwnd)));
    NOTIFYICONDATA data{sizeof(data)};
    data.hWnd = m_hwnd;
    data.uID = TrayIconId();
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = WM_APP_TRAY;
    data.hIcon = m_icon;
    wcscpy_s(data.szTip, T(L"AI Voice Typing", L"Digitação por Voz com IA"));
    if (!Shell_NotifyIcon(NIM_ADD, &data)) {
        // Already there (a restarted Explorer may be slow): updated instead.
        Shell_NotifyIcon(NIM_MODIFY, &data);
    }
    data.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIcon(NIM_SETVERSION, &data);
}

void TrayIcon::Destroy() {
    if (m_hwnd) {
        NOTIFYICONDATA data{sizeof(data)};
        data.hWnd = m_hwnd;
        data.uID = TrayIconId();
        Shell_NotifyIcon(NIM_DELETE, &data);
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
    if (m_icon) {
        DestroyIcon(m_icon);
        m_icon = nullptr;
    }
}

void TrayIcon::ShowMenu() {
    const Config c = CurrentConfig();
    auto check = [](bool on) { return on ? MF_CHECKED : MF_UNCHECKED; };
    HMENU styles = CreatePopupMenu();
    const std::vector<StyleView> all = AllStyles(c);
    for (UINT i = 0; i < all.size(); i++) {
        AppendMenu(styles, MF_STRING, kCmdStyle + i, all[i].name.c_str());
        if (c.style == all[i].id) {
            CheckMenuRadioItem(styles, kCmdStyle, kCmdStyle + (UINT)all.size() - 1,
                               kCmdStyle + i, MF_BYCOMMAND);
        }
    }
    HMENU strengths = CreatePopupMenu();
    const PCWSTR strengthNames[] = {T(L"Light", L"Fraca"), T(L"Medium", L"Média"),
                                    T(L"Strong", L"Forte")};
    for (UINT i = 0; i < std::size(kStrengths); i++) {
        AppendMenu(strengths, MF_STRING, kCmdStrength + i, strengthNames[i]);
        if (c.promptStrength == kStrengths[i]) {
            CheckMenuRadioItem(strengths, kCmdStrength, kCmdStrength + 2,
                               kCmdStrength + i, MF_BYCOMMAND);
        }
    }
    HMENU languages = CreatePopupMenu();
    const std::vector<std::string> targets = LanguageList(true);
    for (UINT i = 0; i < targets.size(); i++) {
        // (Two columns: 34 rows would run off a small screen.)
        AppendMenu(languages, MF_STRING | (i == (targets.size() + 1) / 2 ? MF_MENUBARBREAK : 0),
                   kCmdTranslate + i, LanguageName(targets[i]).c_str());
        if (c.translateTo == targets[i]) {
            CheckMenuRadioItem(languages, kCmdTranslate,
                               kCmdTranslate + (UINT)targets.size() - 1,
                               kCmdTranslate + i, MF_BYCOMMAND);
        }
    }
    HMENU themes = CreatePopupMenu();
    const PCWSTR themeNames[] = {T(L"System", L"Sistema"), T(L"Light", L"Claro"),
                                 T(L"Dark", L"Escuro")};
    for (UINT i = 0; i < std::size(kThemes); i++) {
        AppendMenu(themes, MF_STRING, kCmdTheme + i, themeNames[i]);
        if (c.theme == kThemes[i]) {
            CheckMenuRadioItem(themes, kCmdTheme, kCmdTheme + 2, kCmdTheme + i,
                               MF_BYCOMMAND);
        }
    }
    AcquireSRWLockShared(&g_overlayLock);
    const bool recording = g_recording;
    ReleaseSRWLockShared(&g_overlayLock);
    HMENU menu = CreatePopupMenu();
    AppendMenu(menu, MF_STRING, kCmdSettings, T(L"Settings\u2026", L"Configurações\u2026"));
    SetMenuDefaultItem(menu, kCmdSettings, FALSE);
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(menu, MF_STRING, kCmdDictate,
               recording ? T(L"Stop and paste", L"Parar e colar")
                         : T(L"Dictate now", L"Ditar agora"));
    AppendMenu(menu, MF_STRING | (recording ? MF_GRAYED : 0), kCmdPasteLast,
               T(L"Paste last dictation", L"Colar último ditado"));
    // Modo reunião: iniciar, encerrar (com o tempo) ou esperando a ata.
    {
        std::wstring meeting = T(L"Start meeting mode", L"Iniciar modo reunião");
        UINT flags = MF_STRING;
        if (const ULONGLONG elapsed = MeetingElapsedMs()) {
            meeting = T(L"End meeting", L"Encerrar reunião");
            meeting += L" (" + std::to_wstring(elapsed / 60000) + L" min)";
        } else if (MeetingRunning()) {
            meeting = T(L"Finishing the meeting…", L"Finalizando a reunião…");
            flags |= MF_GRAYED;
        }
        AppendMenu(menu, flags, kCmdMeeting, meeting.c_str());
    }
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(menu, MF_POPUP, (UINT_PTR)styles, T(L"Style", L"Estilo"));
    AppendMenu(menu, MF_POPUP, (UINT_PTR)strengths,
               T(L"Prompt intensity", L"Intensidade do Prompt"));
    AppendMenu(menu, MF_POPUP, (UINT_PTR)languages,
               T(L"Translate to", L"Traduzir para"));
    AppendMenu(menu, MF_POPUP, (UINT_PTR)themes, T(L"Theme", L"Tema"));
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(menu, MF_STRING | check(c.livePreview), kCmdPreview,
               T(L"Live preview while speaking", L"Prévia ao vivo enquanto fala"));
    AppendMenu(menu, MF_STRING | check(c.removeFillers), kCmdFillers,
               T(L"Remove fillers (uh, um)", L"Remover muletas (hã, né, tipo)"));
    AppendMenu(menu, MF_STRING | check(c.askAi), kCmdAskAi,
               T(L"Choose with or without AI when dictating",
                 L"Escolher com IA ou sem IA ao ditar"));
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    // Listas importadas: liga e desliga o catálogo e as substituições juntos
    // (para ditar sem elas). Só aparece com alguma importada.
    const std::shared_ptr<const WordLists> lists = CurrentLists();
    if (!lists->programs.empty() || !lists->replacements.empty() || !lists->aliases.empty()) {
        AppendMenu(menu, MF_STRING | check(c.workDictionary), kCmdWorkDictionary,
                   T(L"Use imported lists (codes and replacements)",
                     L"Usar listas importadas (códigos e substituições)"));
    }
    if (c.workDictionary && !lists->programs.empty()) {
        // Os códigos são sempre corrigidos; o nome é opcional (estilos
        // importados podem pedir sempre).
        AppendMenu(menu, MF_STRING | check(g_programNames), kCmdProgramNames,
                   T(L"Codes: add the name", L"Códigos: incluir o nome"));
    }
    AppendMenu(menu, MF_STRING, kCmdReplacements,
               T(L"Open replacements list…", L"Abrir lista de substituições…"));
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(menu, MF_STRING, kCmdKey, T(L"Providers…", L"Provedores…"));
    AppendMenu(menu, MF_STRING, kCmdReport, T(L"Report a problem…", L"Reportar um problema…"));
    // Sem o Windhawk, quem liga, desliga e inicia o app com o Windows é ele mesmo.
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(menu, MF_STRING | check(platform::AutostartEnabled()), kCmdAutostart,
               T(L"Start with Windows", L"Iniciar com o Windows"));
    AppendMenu(menu, MF_STRING, kCmdQuit, T(L"Quit", L"Sair"));
    POINT cursor;
    GetCursorPos(&cursor);
    // The menu closes when clicked outside only if its window is in front.
    SetForegroundWindow(m_hwnd);
    const UINT command = (UINT)TrackPopupMenu(
        menu,
        TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, cursor.x, cursor.y, 0, m_hwnd, nullptr);
    PostMessage(m_hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    if (command) {
        Run(command);
    }
}

void TrayIcon::Run(UINT command) {
    const std::vector<StyleView> all = AllStyles(CurrentConfig());
    if (command >= kCmdStyle && command < kCmdStyle + all.size()) {
        const std::string id = all[command - kCmdStyle].id;
        UpdateConfig([&](Config& c) { c.style = id; });
    } else if (command >= kCmdStrength && command < kCmdStrength + 3) {
        UpdateConfig(
            [&](Config& c) { c.promptStrength = kStrengths[command - kCmdStrength]; });
    } else if (const std::vector<std::string> targets = LanguageList(true);
               command >= kCmdTranslate && command < kCmdTranslate + targets.size()) {
        UpdateConfig([&](Config& c) { c.translateTo = targets[command - kCmdTranslate]; });
    } else if (command >= kCmdTheme && command < kCmdTheme + 3) {
        UpdateConfig([&](Config& c) { c.theme = kThemes[command - kCmdTheme]; });
    } else if (command == kCmdPreview) {
        UpdateConfig([](Config& c) { c.livePreview = !c.livePreview; });
    } else if (command == kCmdFillers) {
        UpdateConfig([](Config& c) { c.removeFillers = !c.removeFillers; });
    } else if (command == kCmdWorkDictionary) {
        UpdateConfig([](Config& c) { c.workDictionary = !c.workDictionary; });
    } else if (command == kCmdAskAi) {
        UpdateConfig([](Config& c) { c.askAi = !c.askAi; });
    } else if (command == kCmdMeeting) {
        ToggleMeeting();
    } else if (command == kCmdProgramNames) {
        SetProgramNames(!g_programNames);
    } else if (command == kCmdReplacements) {
        OpenReplacementsFile();
    } else if (command == kCmdDictate) {
        PostCtl({CtlKind::DictateNow});
    } else if (command == kCmdPasteLast) {
        PostCtl({CtlKind::PasteLast, Mode::Dictate, "", "", true});
    } else if (command == kCmdSettings) {
        g_settingsUi->Open(Page::Home);
    } else if (command == kCmdKey) {
        OpenKeyWindowNow();
    } else if (command == kCmdReport) {
        OpenProblemReport(true);
    }
    else if (command == kCmdAutostart) {
        platform::SetAutostart(!platform::AutostartEnabled());
    } else if (command == kCmdQuit) {
        SetEvent(platform::g_quitEvent);
    }
}

LRESULT CALLBACK TrayIcon::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        SetWindowLongPtr(hwnd, GWLP_USERDATA,
                         (LONG_PTR)((CREATESTRUCT*)lp)->lpCreateParams);
    }
    auto* self = (TrayIcon*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    if (self && msg == self->m_taskbarCreated && msg) {
        // Explorer restarted: the icon is added again.
        self->Add();
        return 0;
    }
    if (self && msg == WM_APP_TRAY) {
        switch (LOWORD(lp)) {
            case NIN_SELECT:
            case NIN_KEYSELECT:
                if (g_settingsUi) {
                    g_settingsUi->Open(Page::Home);
                }
                break;
            case WM_CONTEXTMENU:
                self->ShowMenu();
                break;
        }
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

