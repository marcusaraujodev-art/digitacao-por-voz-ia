// 12_area_de_transferencia.h: área de transferência, seleção e colar
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Clipboard and paste

// One synthetic key sequence at a time.
std::mutex g_inputLock;

// Another app may hold the clipboard for a moment: workers try for 200 ms;
// the UI thread (`wait` false) never sleeps, it tries once.
bool OpenClipboardRetrying(bool wait = true) {
    for (int i = 0; i < (wait ? 10 : 1); i++) {
        if (OpenClipboard(g_overlayWnd)) {
            return true;
        }
        if (wait) {
            Sleep(20);
        }
    }
    Log(L"Clipboard busy");
    return false;
}

// "a\nb" → "a\r\nb": Windows' text line breaks (edit controls show a bare
// "\n" as nothing).
std::wstring WithCrLf(std::wstring_view text) {
    std::wstring out;
    out.reserve(text.size() + 16);
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'\n' && (i == 0 || text[i - 1] != L'\r')) {
            out += L'\r';
        }
        out += text[i];
    }
    return out;
}

bool SetClipboardText(const std::wstring& plain, bool wait = true) {
    if (!OpenClipboardRetrying(wait)) {
        return false;
    }
    const std::wstring text = WithCrLf(plain);
    bool ok = false;
    const size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
        if (void* p = GlobalLock(memory)) {
            memcpy(p, text.c_str(), bytes);
            GlobalUnlock(memory);
            EmptyClipboard();
            ok = SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
        }
        if (!ok) {
            GlobalFree(memory);
        }
    }
    CloseClipboard();
    return ok;
}

// Terminals, where Ctrl+Z and Ctrl+C aren't undo and copy.
bool IsConsoleWindow(HWND hwnd) {
    static constexpr PCWSTR kClasses[] = {
        L"ConsoleWindowClass", L"CASCADIA_HOSTING_WINDOW_CLASS",
        L"mintty",             L"VirtualConsoleClass",
        L"PuTTY",              L"Alacritty",
        L"org.wezfurlong.wezterm",
    };
    WCHAR className[128];
    if (!hwnd || !GetClassName(hwnd, className, ARRAYSIZE(className))) {
        return false;
    }
    return std::any_of(std::begin(kClasses), std::end(kClasses),
                       [&](PCWSTR c) { return _wcsicmp(className, c) == 0; });
}

std::optional<bool> IsProcessElevated(HANDLE process) {
    HANDLE token;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token)) {
        return std::nullopt;
    }
    TOKEN_ELEVATION elevation{};
    DWORD size = 0;
    const BOOL ok = GetTokenInformation(token, TokenElevation, &elevation,
                                        sizeof(elevation), &size);
    CloseHandle(token);
    if (!ok) {
        return std::nullopt;
    }
    return elevation.TokenIsElevated != 0;
}

// The window belongs to an elevated process and this one isn't: Windows
// drops the keys sent to it (UIPI).
bool IsElevatedWindow(HWND hwnd) {
    DWORD processId = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &processId) ||
        IsProcessElevated(GetCurrentProcess()).value_or(false)) {
        return false;
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        // Not even that much access: a process above this one.
        return GetLastError() == ERROR_ACCESS_DENIED;
    }
    const bool elevated = IsProcessElevated(process).value_or(false);
    CloseHandle(process);
    return elevated;
}

bool KeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

// Waits for the shortcut's keys to be released, so the paste is a plain
// Ctrl+V (Ctrl+Shift+V runs other commands in some apps).
void WaitModifiersReleased() {
    static constexpr int kModifiers[] = {VK_SHIFT, VK_CONTROL, VK_MENU,
                                         VK_LWIN, VK_RWIN};
    auto anyHeld = [] {
        return std::any_of(std::begin(kModifiers), std::end(kModifiers),
                           KeyDown);
    };
    for (int i = 0; i < 60 && anyHeld(); i++) {
        if (WaitForSingleObject(g_stopEvent, 25) != WAIT_TIMEOUT) {
            return;
        }
    }
    // Still "held" after 1.5 s (a stuck key state): released, so the paste
    // isn't another combination.
    std::vector<INPUT> ups;
    for (int vk : kModifiers) {
        if (KeyDown(vk)) {
            INPUT input{.type = INPUT_KEYBOARD};
            input.ki.wVk = (WORD)vk;
            input.ki.dwFlags = KEYEVENTF_KEYUP;
            ups.push_back(input);
        }
    }
    if (!ups.empty()) {
        SendInput((UINT)ups.size(), ups.data(), sizeof(INPUT));
    }
}

bool HasFocus(HWND target) {
    const HWND foreground = GetForegroundWindow();
    return foreground == target ||
           (foreground && GetAncestor(foreground, GA_ROOT) == target);
}

// Brings the window the dictation started in back to the front (the user
// may have clicked elsewhere meanwhile).
void FocusWindow(HWND target) {
    if (!IsWindow(target) || HasFocus(target)) {
        return;
    }
    // An input event lets this process set the foreground window.
    INPUT input{.type = INPUT_MOUSE};
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &input, sizeof(input));
    SetForegroundWindow(target);
}

void SendCtrlKey(WORD vk) {
    INPUT inputs[4] = {};
    for (INPUT& input : inputs) {
        input.type = INPUT_KEYBOARD;
    }
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[1].ki.wVk = vk;
    inputs[2].ki.wVk = vk;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
}

// Types one character, whatever the keyboard layout.
void SendChar(WCHAR c) {
    INPUT inputs[2] = {};
    for (INPUT& input : inputs) {
        input.type = INPUT_KEYBOARD;
        input.ki.wScan = c;
        input.ki.dwFlags = KEYEVENTF_UNICODE;
    }
    inputs[1].ki.dwFlags |= KEYEVENTF_KEYUP;
    SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
}

// Scripts written without spaces between words and sentences.
bool IsUnspacedScript(WCHAR c) {
    return (c >= 0x0E00 && c <= 0x0EFF) ||  // Thai, Lao
           (c >= 0x1000 && c <= 0x109F) ||  // Myanmar
           (c >= 0x1780 && c <= 0x17FF) ||  // Khmer
           (c >= 0x2E80 && c <= 0x9FFF) ||  // CJK, kana
           (c >= 0xF900 && c <= 0xFAFF) || (c >= 0xFF00 && c <= 0xFFEF);
}

// A dictation that continues the previous one in the same field gets a
// space in between ("...on Thursday. Then..."), unless the joint already
// has one, the previous one ends opening something, the new one starts
// with punctuation, or the script has no spaces (Japanese, Chinese, Thai).
bool NeedsJoinSpace(WCHAR previousLast, const std::wstring& text) {
    if (!previousLast || text.empty() || !text[0] || IsSpace(previousLast) ||
        IsSpace(text[0]) || IsUnspacedScript(previousLast) || IsUnspacedScript(text[0]) ||
        wcschr(L"([{“‘«¿¡-/", previousLast)) {
        return false;
    }
    return IsCharAlphaNumericW(text[0]) || wcschr(L"\"“‘«¿¡([", text[0]);
}

// Where the last dictation was pasted, to tell whether the next one goes
// right after it. Guarded by g_inputLock.
struct PasteMark {
    HWND window = nullptr;
    HWND focus = nullptr;
    ULONGLONG tick = 0;
    WCHAR last = 0;
    // The caret a moment after the paste, when the app uses Windows' caret
    // (browsers and many editors don't).
    HWND caretWindow = nullptr;
    RECT caret{};
};
PasteMark g_pasteMark;
constexpr ULONGLONG kJoinMs = 60000;

GUITHREADINFO FocusInfo(HWND window) {
    GUITHREADINFO info{sizeof(info)};
    if (!window || !GetGUIThreadInfo(GetWindowThreadProcessId(window, nullptr), &info)) {
        info = {sizeof(info)};
    }
    return info;
}

// After a dictation's or a Command's paste: where the app put the caret once
// it handled the Ctrl+V (moved since then = the user went elsewhere: no
// space, no "Replace").
void NoteCaretAfterPaste() {
    ULONGLONG tick;
    {
        std::lock_guard guard(g_inputLock);
        tick = g_pasteMark.tick;
    }
    if (!tick || WaitForSingleObject(g_stopEvent, 250) != WAIT_TIMEOUT) {
        return;
    }
    std::lock_guard guard(g_inputLock);
    const GUITHREADINFO info = FocusInfo(g_pasteMark.window);
    if (g_pasteMark.tick == tick && info.hwndFocus == g_pasteMark.focus) {
        g_pasteMark.caretWindow = info.hwndCaret;
        g_pasteMark.caret = info.rcCaret;
    }
}

enum class PasteOutcome { Pasted, Copied, Failed };

// What's pasted: a new dictation (spaced from the previous one when it
// continues it), a Command's result, or anything else. The first two can be
// replaced from the card afterwards.
enum class PasteFor { Other, Dictation, Command };

// Pastes `text` into `target` with Ctrl+V. Either way the text is left on
// the clipboard afterwards: pressing Ctrl+V again must paste THIS text.
// `why` says why it was only copied.
PasteOutcome PasteText(const std::wstring& text,
                       HWND target,
                       bool replace,
                       std::wstring* why,
                       PasteFor what = PasteFor::Other) {
    const bool dictation = what == PasteFor::Dictation;
    std::lock_guard guard(g_inputLock);
    if (!SetClipboardText(text)) {
        return PasteOutcome::Failed;
    }
    if (replace && IsConsoleWindow(target)) {
        // Ctrl+Z suspends the running program in terminals instead of
        // undoing.
        *why = T(L"Can't replace in a terminal: the text is copied, paste it "
                 L"with Ctrl+V.",
                 L"Não dá para substituir num terminal: o texto está copiado, "
                 L"cole com Ctrl+V.");
        return PasteOutcome::Copied;
    }
    if (IsElevatedWindow(target)) {
        *why = T(L"That app runs as administrator: the text is copied, paste "
                 L"it with Ctrl+V.",
                 L"Esse app roda como administrador: o texto está copiado, "
                 L"cole com Ctrl+V.");
        return PasteOutcome::Copied;
    }
    WaitModifiersReleased();
    FocusWindow(target);
    // (The window takes a moment to really get the focus.)
    for (int i = 0; i < 6 && target && !HasFocus(target); i++) {
        if (WaitForSingleObject(g_stopEvent, 25) != WAIT_TIMEOUT) {
            return PasteOutcome::Copied;
        }
    }
    if (target && !HasFocus(target)) {
        *why = T(L"Couldn't go back to the window: the text is copied, paste "
                 L"it with Ctrl+V.",
                 L"Não deu para voltar à janela: o texto está copiado, cole "
                 L"com Ctrl+V.");
        return PasteOutcome::Copied;
    }
    const GUITHREADINFO focus = FocusInfo(target);
    PasteMark& mark = g_pasteMark;
    // Still where the last paste left off: same field, and the caret where
    // it was (when the app uses Windows' caret).
    const bool samePlace =
        target && mark.window == target && mark.focus == focus.hwndFocus &&
        (!mark.caretWindow || !focus.hwndCaret ||
         (mark.caretWindow == focus.hwndCaret && EqualRect(&mark.caret, &focus.rcCaret)));
    if (replace) {
        // Ctrl+Z would undo what the user did since, not the paste.
        if (!samePlace) {
            *why = T(L"The text changed after the paste: the new version is copied, paste it "
                     L"with Ctrl+V.",
                     L"O texto mudou depois de colar: a nova versão está copiada, cole com "
                     L"Ctrl+V.");
            return PasteOutcome::Copied;
        }
        SendCtrlKey('Z');
        if (WaitForSingleObject(g_stopEvent, 80) != WAIT_TIMEOUT) {
            return PasteOutcome::Copied;
        }
    }
    // Typed, not on the clipboard: a "Replace" undoes only the paste.
    if (dictation && !replace && !IsConsoleWindow(target) && samePlace &&
        GetTickCount64() - mark.tick < kJoinMs && NeedsJoinSpace(mark.last, text)) {
        SendChar(L' ');
    }
    SendCtrlKey('V');
    if (what != PasteFor::Other || replace) {
        // (A "Replace" keeps the place: the next dictation continues it.)
        if (what != PasteFor::Other) {
            mark = {target, focus.hwndFocus};
        }
        mark.tick = GetTickCount64();
        // (After a Command, the next dictation isn't spaced from it.)
        mark.last = text.empty() || what == PasteFor::Command ? 0 : text.back();
        mark.caretWindow = nullptr;
    } else {
        mark = {};
    }
    return PasteOutcome::Pasted;
}

// "Command" (FlowVoice's): the longest selection it takes (the AI has to
// send all of it back).
constexpr size_t kSelectionMaxChars = 12000;

std::wstring NoSelectionText() {
    return T(L"Select some text before using Command.",
             L"Selecione um texto antes de usar o Comando.");
}

std::wstring NoTerminalText() {
    return T(L"Command doesn't work in terminals (Ctrl+C stops the program there). Use it "
             L"in an editor or a text field.",
             L"O Comando não funciona em terminais (lá o Ctrl+C interrompe o programa). Use "
             L"num editor ou campo de texto.");
}

// The clipboard's contents in every format that is plain memory (text,
// rich text, HTML, images as DIB, files), to put them back.
struct ClipboardSnapshot {
    std::vector<std::pair<UINT, std::vector<BYTE>>> formats;
};

ClipboardSnapshot SaveClipboard() {
    constexpr size_t kMaxBytes = 64 * 1024 * 1024;
    ClipboardSnapshot snapshot;
    if (!OpenClipboardRetrying()) {
        return snapshot;
    }
    size_t total = 0;
    for (UINT format = 0; (format = EnumClipboardFormats(format)) != 0;) {
        // Handles that aren't memory (GDI objects), and what Windows makes
        // from the DIB and the text by itself.
        if (format == CF_BITMAP || format == CF_ENHMETAFILE || format == CF_METAFILEPICT ||
            format == CF_PALETTE || format == CF_OWNERDISPLAY || format == CF_DSPBITMAP ||
            format == CF_DSPENHMETAFILE || format == CF_DSPMETAFILEPICT ||
            format == CF_DIBV5 || format == CF_TEXT || format == CF_OEMTEXT) {
            continue;
        }
        HANDLE data = GetClipboardData(format);
        const SIZE_T size = data ? GlobalSize(data) : 0;
        if (!size || total + size > kMaxBytes) {
            continue;
        }
        if (const void* p = GlobalLock(data)) {
            snapshot.formats.push_back({format, std::vector<BYTE>((const BYTE*)p,
                                                                  (const BYTE*)p + size)});
            total += size;
            GlobalUnlock(data);
        }
    }
    CloseClipboard();
    return snapshot;
}

void RestoreClipboard(const ClipboardSnapshot& snapshot) {
    if (!OpenClipboardRetrying()) {
        return;
    }
    EmptyClipboard();
    for (const auto& [format, bytes] : snapshot.formats) {
        if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes.size())) {
            if (void* p = GlobalLock(memory)) {
                memcpy(p, bytes.data(), bytes.size());
                GlobalUnlock(memory);
                if (SetClipboardData(format, memory)) {
                    continue;
                }
            }
            GlobalFree(memory);
        }
    }
    // What's put back isn't a new copy: kept out of the clipboard history.
    if (!snapshot.formats.empty()) {
        if (HGLOBAL flag = GlobalAlloc(GMEM_MOVEABLE, sizeof(DWORD))) {
            if (!SetClipboardData(
                    RegisterClipboardFormat(L"ExcludeClipboardContentFromMonitorProcessing"),
                    flag)) {
                GlobalFree(flag);
            }
        }
    }
    CloseClipboard();
}

std::wstring ClipboardText() {
    std::wstring text;
    if (!OpenClipboardRetrying()) {
        return text;
    }
    if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
        if (const auto* p = (const WCHAR*)GlobalLock(data)) {
            text.assign(p, wcsnlen(p, GlobalSize(data) / sizeof(WCHAR)));
            GlobalUnlock(data);
        }
    }
    CloseClipboard();
    return text;
}

struct SelectionCopy {
    // False: `error` says why it couldn't be read.
    bool ok = false;
    // "" = nothing selected.
    std::wstring text;
    std::wstring error;
};

// What's selected in `target`, copied with Ctrl+C. The user's clipboard
// is put back as it was right after (only if the app copied something:
// with nothing selected it's never touched).
SelectionCopy CopySelection(HWND target) {
    SelectionCopy copy;
    std::lock_guard guard(g_inputLock);
    if (IsConsoleWindow(target)) {
        // Ctrl+C would stop the program running there.
        copy.error = NoTerminalText();
        return copy;
    }
    if (IsElevatedWindow(target)) {
        copy.error = T(L"That app runs as administrator: Windows doesn't let this app read "
                       L"its selection.",
                       L"Esse app roda como administrador: o Windows não deixa a Digitação por Voz ler a "
                       L"seleção dele.");
        return copy;
    }
    // Reading the clipboard asks its owner for delayed formats: an app that
    // doesn't answer would hold this thread (and the mod's unloading).
    if (const HWND owner = GetClipboardOwner(); owner && IsHungAppWindow(owner)) {
        copy.error = T(L"The app holding the clipboard isn't responding. Try again in a moment.",
                       L"O app que está com a área de transferência não está respondendo. Tente "
                       L"de novo em instantes.");
        return copy;
    }
    const ClipboardSnapshot saved = SaveClipboard();
    const DWORD before = GetClipboardSequenceNumber();
    WaitModifiersReleased();
    FocusWindow(target);
    for (int i = 0; i < 6 && target && !HasFocus(target); i++) {
        if (WaitForSingleObject(g_stopEvent, 25) != WAIT_TIMEOUT) {
            return copy;
        }
    }
    if (target && !HasFocus(target)) {
        copy.error = T(L"The window with the selected text lost the focus.",
                       L"A janela com o texto selecionado perdeu o foco.");
        return copy;
    }
    SendCtrlKey('C');
    std::wstring text;
    // Electron and Office apps can take a moment to answer Ctrl+C.
    for (int i = 0; i < 20 && text.empty(); i++) {
        if (WaitForSingleObject(g_stopEvent, 20) != WAIT_TIMEOUT) {
            break;
        }
        if (GetClipboardSequenceNumber() != before) {
            text = ClipboardText();
        }
    }
    if (GetClipboardSequenceNumber() != before) {
        RestoreClipboard(saved);
    }
    // (Never the selected text in the log: only its length.)
    Log(L"Selection: %u characters", (unsigned)text.size());
    if (text.size() > kSelectionMaxChars) {
        WCHAR message[200];
        swprintf_s(message,
                   T(L"The selection is too long for Command (%u thousand characters at most).",
                     L"A seleção é grande demais para o Comando (máximo de %u mil caracteres)."),
                   (unsigned)(kSelectionMaxChars / 1000));
        copy.error = message;
        return copy;
    }
    copy.ok = true;
    copy.text = Trim(text).empty() ? std::wstring() : text;
    return copy;
}

// The last window of another app the user worked in: the tray's actions
// (the menu takes the focus) go there. Kept by the foreground event, no
// polling.
std::atomic<HWND> g_lastAppWindow;

// A window of another app: not the taskbar, its menus or the desktop.
bool IsAppWindow(HWND hwnd) {
    DWORD processId = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &processId) ||
        processId == GetCurrentProcessId()) {
        return false;
    }
    static constexpr PCWSTR kShellClasses[] = {
        L"Shell_TrayWnd",          L"Shell_SecondaryTrayWnd",
        L"NotifyIconOverflowWindow", L"TopLevelWindowForOverflowXamlIsland",
        L"#32768",                 L"Progman",
        L"WorkerW",                L"XamlExplorerHostIslandWindow",
        L"Windows.UI.Core.CoreWindow",
    };
    WCHAR className[128];
    if (!GetClassName(hwnd, className, ARRAYSIZE(className))) {
        return false;
    }
    return std::none_of(std::begin(kShellClasses), std::end(kShellClasses),
                        [&](PCWSTR c) { return _wcsicmp(className, c) == 0; });
}

void CALLBACK ForegroundChanged(HWINEVENTHOOK, DWORD, HWND hwnd, LONG object, LONG, DWORD,
                                DWORD) {
    if (object == OBJID_WINDOW && IsAppWindow(hwnd)) {
        g_lastAppWindow = hwnd;
    }
}

std::wstring ProcessPath(DWORD processId) {
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH * 2];
    DWORD size = ARRAYSIZE(path);
    std::wstring result;
    if (QueryFullProcessImageName(process, 0, path, &size)) {
        result.assign(path, size);
    }
    CloseHandle(process);
    return result;
}

struct UwpChildSearch {
    DWORD host;
    DWORD found;
};

BOOL CALLBACK FindUwpChild(HWND child, LPARAM param) {
    auto* search = (UwpChildSearch*)param;
    DWORD processId = 0;
    GetWindowThreadProcessId(child, &processId);
    if (processId && processId != search->host) {
        search->found = processId;
        return FALSE;
    }
    return TRUE;
}

// The app that owns a window (Store apps live in ApplicationFrameHost: the
// real process owns a child window).
std::optional<AppContext> WindowApp(HWND hwnd) {
    DWORD processId = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &processId)) {
        return std::nullopt;
    }
    std::wstring exe = ProcessPath(processId);
    if (NormalizeAppId(exe) == L"applicationframehost") {
        UwpChildSearch search{processId, 0};
        EnumChildWindows(hwnd, FindUwpChild, (LPARAM)&search);
        if (search.found) {
            const std::wstring child = ProcessPath(search.found);
            if (!child.empty()) {
                exe = child;
            }
        }
    }
    // (Doesn't wait for a window that hangs, unlike GetWindowText.)
    WCHAR title[512];
    const int length = InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    return DetectApp(exe, std::wstring_view(title, std::max(length, 0)));
}

