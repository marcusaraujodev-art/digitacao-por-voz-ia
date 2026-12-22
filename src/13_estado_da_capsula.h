// 13_estado_da_capsula.h: estado da cápsula, compartilhado entre as threads
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Overlay state, shared by the threads that drive it

enum class Phase { Hidden, Listening, Transcribing, Refining, Done, Error };

// What a finished dictation produced (the result card shows it; the chips
// redo it from `raw`).
struct DictationResult {
    // The dictation's number.
    UINT64 id = 0;
    std::wstring raw;
    std::wstring text;
    std::string styleId;
    // Translation target ("" = none).
    std::string target;
    std::wstring appName;
    // "Groq" when the AI rewrote it.
    std::wstring provider;
    std::vector<std::wstring> warnings;
    // Where it was dictated.
    HWND window = nullptr;
    // The language spoken (as Refine takes it).
    std::wstring language = L"auto";
    // A Command: `raw` is the spoken instruction, `source` the text that
    // was selected (what the styles rewrite), styleId "command" for the
    // instruction's result.
    bool command = false;
    std::wstring source;
    // Who transcribed it ("Groq · whisper-large-v3").
    std::wstring voice;
};

// This session's dictations (the settings window's Home): in memory only.
struct HistoryItem {
    UINT64 id = 0;
    SYSTEMTIME time{};
    std::wstring raw;
    std::wstring text;
    std::string styleId;
    std::string target;
    std::wstring appName;
    std::wstring appId;
    bool command = false;
    std::wstring source;
    // The language spoken (as Refine takes it).
    std::wstring language = L"auto";
    // Who transcribed it and who rewrote it (for its details).
    std::wstring voice;
    std::wstring provider;
    bool pasted = false;
    unsigned words = 0;
    float seconds = 0;
    // The transcription failed (`error` says why): no text, the recording
    // kept to try again (see g_failed).
    bool failed = false;
    std::wstring error;
};

constexpr size_t kHistoryMax = 100;
SRWLOCK g_historyLock = SRWLOCK_INIT;
std::deque<HistoryItem> g_history;

// A recording whose transcription failed, kept in memory only (never on
// disk) to try again from the error card or the history, as it was
// dictated: same app, style and translation.
struct FailedRecording {
    UINT64 id = 0;
    // The voiced audio as 16-bit samples (half the room of floats).
    std::vector<int16_t> pcm;
    HWND target = nullptr;
    int mode = 0;
    std::string styleId;
    std::string translateTo;
    std::wstring appName;
    std::wstring appId;
    bool retrying = false;
};

// The newest few (a long dictation is a few MB).
constexpr size_t kFailedMax = 3;
SRWLOCK g_failedLock = SRWLOCK_INIT;
std::deque<FailedRecording> g_failed;

void DropFailed(UINT64 id) {
    AcquireSRWLockExclusive(&g_failedLock);
    std::erase_if(g_failed, [&](const FailedRecording& f) { return f.id == id; });
    ReleaseSRWLockExclusive(&g_failedLock);
}

// 0: not kept; 1: kept; 2: being tried again.
int FailedState(UINT64 id) {
    AcquireSRWLockShared(&g_failedLock);
    int state = 0;
    for (const FailedRecording& f : g_failed) {
        if (f.id == id) {
            state = f.retrying ? 2 : 1;
        }
    }
    ReleaseSRWLockShared(&g_failedLock);
    return state;
}

std::vector<int16_t> ToPcm16(const std::vector<float>& samples) {
    std::vector<int16_t> pcm(samples.size());
    for (size_t i = 0; i < samples.size(); i++) {
        pcm[i] = (int16_t)std::lround(std::clamp(samples[i], -1.0f, 1.0f) * 32767);
    }
    return pcm;
}

std::vector<float> FromPcm16(const std::vector<int16_t>& pcm) {
    std::vector<float> samples(pcm.size());
    for (size_t i = 0; i < pcm.size(); i++) {
        samples[i] = pcm[i] / 32767.0f;
    }
    return samples;
}

unsigned CountWords(std::wstring_view text) {
    unsigned words = 0;
    bool inWord = false;
    for (wchar_t c : text) {
        const bool letter = IsCharAlphaNumericW(c);
        if (letter && !inWord) {
            words++;
        }
        inWord = letter || (inWord && !IsSpace(c));
    }
    return words;
}

// "now", "5 min ago", "2 h ago", or the time (FlowVoice's).
std::wstring RelativeTime(const SYSTEMTIME& time) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    FILETIME a;
    FILETIME b;
    SystemTimeToFileTime(&time, &a);
    SystemTimeToFileTime(&now, &b);
    const LONGLONG seconds =
        ((LONGLONG)ULARGE_INTEGER{{b.dwLowDateTime, b.dwHighDateTime}}.QuadPart -
         (LONGLONG)ULARGE_INTEGER{{a.dwLowDateTime, a.dwHighDateTime}}.QuadPart) /
        10000000;
    WCHAR text[48];
    if (seconds < 45) {
        return T(L"now", L"agora");
    }
    if (seconds < 3600) {
        swprintf_s(text, T(L"%d min ago", L"há %d min"), (int)std::max<LONGLONG>(1, (seconds + 30) / 60));
    } else if (seconds < 3600 * 20) {
        swprintf_s(text, T(L"%d h ago", L"há %d h"), (int)((seconds + 1800) / 3600));
    } else {
        swprintf_s(text, L"%02u/%02u %02u:%02u", time.wDay, time.wMonth, time.wHour,
                   time.wMinute);
    }
    return text;
}

void NotifyHistory() {
    if (HWND settings = g_settingsWnd) {
        PostMessage(settings, WM_APP_HISTORY, 0, 0);
    }
}

void AddHistory(HistoryItem item) {
    AcquireSRWLockExclusive(&g_historyLock);
    g_history.push_back(std::move(item));
    while (g_history.size() > kHistoryMax) {
        g_history.pop_front();
    }
    ReleaseSRWLockExclusive(&g_historyLock);
    NotifyHistory();
}

// Histórico salvo (Config::saveHistory): cada ditado vai para o fim de
// %LOCALAPPDATA%\AIVoiceTyping\historico\historico-AAAA-MM.txt, um arquivo por
// mês, em texto simples (Bloco de Notas, Ctrl+F). Sem criptografia: fica
// legível para quem usa a mesma conta do Windows.
std::mutex g_savedHistoryLock;

// A pasta do histórico salvo (criada se preciso); vazio se não deu.
std::wstring SavedHistoryFolder() {
    WCHAR path[MAX_PATH];
    if (!platform::DataFolder(path)) {
        return L"";
    }
    std::wstring folder = std::wstring(path) + L"\\historico";
    CreateDirectory(folder.c_str(), nullptr);
    return folder;
}

void SaveHistoryItem(const HistoryItem& item, const std::wstring& styleName) {
    if (Trim(item.text).empty()) {
        return;
    }
    const std::wstring folder = SavedHistoryFolder();
    if (folder.empty()) {
        return;
    }
    WCHAR name[64];
    swprintf_s(name, L"\\historico-%04u-%02u.txt", item.time.wYear, item.time.wMonth);
    WCHAR when[64];
    swprintf_s(when, L"%02u/%02u/%04u %02u:%02u", item.time.wDay, item.time.wMonth,
               item.time.wYear, item.time.wHour, item.time.wMinute);
    std::wstring entry = L"==== " + std::wstring(when);
    entry += item.command ? L" · Comando" : !item.target.empty() ? L" · Tradução" : L" · Ditado";
    if (!item.appName.empty()) {
        entry += L" · " + item.appName;
    }
    if (!styleName.empty()) {
        entry += L" · " + styleName;
    }
    entry += L"\r\n" + item.text + L"\r\n";
    // A transcrição como saiu (só quando a IA mudou o texto).
    if (!item.command && !Trim(item.raw).empty() && Trim(item.raw) != Trim(item.text)) {
        entry += L"-- transcrição original:\r\n" + item.raw + L"\r\n";
    }
    entry += L"\r\n";
    std::string bytes = WideToUtf8(entry);
    std::lock_guard guard(g_savedHistoryLock);
    HANDLE file = CreateFile((folder + name).c_str(), FILE_APPEND_DATA, FILE_SHARE_READ, nullptr,
                             OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        Log(L"Saved history: couldn't open the file");
        return;
    }
    if (GetLastError() != ERROR_ALREADY_EXISTS) {
        bytes = "\xEF\xBB\xBF" + bytes;  // Arquivo novo: UTF-8 com BOM (Bloco de Notas).
    }
    DWORD written = 0;
    WriteFile(file, bytes.data(), (DWORD)bytes.size(), &written, nullptr);
    CloseHandle(file);
}

// A chip redid this dictation.
void UpdateHistory(UINT64 id,
                   const std::wstring& text,
                   const std::string& styleId,
                   const std::string& target) {
    AcquireSRWLockExclusive(&g_historyLock);
    for (HistoryItem& item : g_history) {
        if (item.id == id) {
            item.text = text;
            item.styleId = styleId;
            item.target = target;
            item.words = CountWords(text);
        }
    }
    ReleaseSRWLockExclusive(&g_historyLock);
    NotifyHistory();
}

std::vector<HistoryItem> HistorySnapshot() {
    AcquireSRWLockShared(&g_historyLock);
    std::vector<HistoryItem> items(g_history.begin(), g_history.end());
    ReleaseSRWLockShared(&g_historyLock);
    return items;
}

void DeleteHistory(UINT64 id) {
    AcquireSRWLockExclusive(&g_historyLock);
    std::erase_if(g_history, [&](const HistoryItem& item) { return item.id == id; });
    ReleaseSRWLockExclusive(&g_historyLock);
    DropFailed(id);
    NotifyHistory();
}

void ClearHistory() {
    AcquireSRWLockExclusive(&g_historyLock);
    g_history.clear();
    ReleaseSRWLockExclusive(&g_historyLock);
    AcquireSRWLockExclusive(&g_failedLock);
    g_failed.clear();
    ReleaseSRWLockExclusive(&g_failedLock);
    NotifyHistory();
}

// Keeps a failed recording (dropping the oldest past kFailedMax) and, with
// the history on, shows it there.
void KeepFailed(FailedRecording recording, HistoryItem item, bool history) {
    AcquireSRWLockExclusive(&g_failedLock);
    g_failed.push_back(std::move(recording));
    std::vector<UINT64> dropped;
    while (g_failed.size() > kFailedMax) {
        dropped.push_back(g_failed.front().id);
        g_failed.pop_front();
    }
    ReleaseSRWLockExclusive(&g_failedLock);
    // (An item whose recording is gone can't be tried again: it goes too.)
    for (UINT64 id : dropped) {
        DeleteHistory(id);
    }
    if (history) {
        AddHistory(std::move(item));
    }
    NotifyHistory();
}

void SetRetrying(UINT64 id, bool retrying) {
    AcquireSRWLockExclusive(&g_failedLock);
    for (FailedRecording& f : g_failed) {
        if (f.id == id) {
            f.retrying = retrying;
        }
    }
    ReleaseSRWLockExclusive(&g_failedLock);
    NotifyHistory();
}

// What a shortcut records for.
enum class Mode { Dictate, Translate, Command };

struct OverlayState {
    Phase phase = Phase::Hidden;
    // Listening: the recording's start, mode and style.
    ULONGLONG listenStart = 0;
    bool translating = false;
    // Processing: who transcribes or rewrites it.
    std::wstring provider;
    // A Command (listening and processing): what's selected (or that it's
    // being read), and the styles that apply to it without speaking.
    bool command = false;
    std::wstring selection;
    bool commandChips = false;
    // Um ditado: a escolha "Com IA" (no estilo aiStyleId) ou "Sem IA", feita
    // enquanto fala, antes de qualquer texto ir para a IA (Config::askAi).
    bool aiChoice = false;
    bool noAi = false;
    std::string aiStyleId;
    std::wstring aiStyleName;
    std::string target;
    std::wstring styleName;
    std::wstring appName;
    // Done: the result, and what of it is in the app now.
    DictationResult result;
    bool pasted = false;
    bool pastedCurrent = false;
    // A chip being applied ("" = none), and its error.
    std::string busyChip;
    std::wstring actionError;
    // Error: the message; a hint has no "error" look.
    std::wstring message;
    bool hint = false;
    bool keyProblem = false;
    // A failed transcription whose recording is kept (0 = none).
    UINT64 retryId = 0;
    // Changes with every new state.
    UINT64 seq = 0;
};

// Guards the overlay state and the dictation numbers below, so a check
// ("does this dictation still own the overlay?") and the change it allows
// happen together.
SRWLOCK g_overlayLock = SRWLOCK_INIT;
OverlayState g_overlayState;
bool g_recording;
// Number of the newest stopped dictation. Only the newest one, and only
// while nothing records, drives the overlay; older ones finish quietly
// (they still paste).
UINT64 g_dictation;
// The user closed the overlay: dictations up to this number finish without
// showing it again.
UINT64 g_releasedUpTo;
// Dropped with Esc while their processing was on screen (no paste).
std::set<UINT64> g_canceled;
// The newest finished dictation (chips, paste buttons) and the text of it
// that is in its app now ("" = nothing pasted).
std::optional<DictationResult> g_last;
std::wstring g_lastPasted;
// The live preview of the recording on screen.
std::wstring g_previewText;
size_t g_previewStable;
UINT64 g_previewSession;

// Call with g_overlayLock held.
void PublishLocked(OverlayState state) {
    state.seq = g_overlayState.seq + 1;
    g_overlayState = std::move(state);
    if (HWND hwnd = g_overlayWnd) {
        PostMessage(hwnd, WM_APP_OVERLAY, 0, 0);
    }
}

void Publish(OverlayState state) {
    AcquireSRWLockExclusive(&g_overlayLock);
    PublishLocked(std::move(state));
    ReleaseSRWLockExclusive(&g_overlayLock);
}

// Call with g_overlayLock held.
bool OwnsOverlayLocked(UINT64 gen) {
    return !g_canceled.contains(gen) && g_dictation == gen &&
           gen > g_releasedUpTo && !g_recording;
}

// Shows `state` if dictation `gen` still owns the overlay.
bool PublishOwned(UINT64 gen, OverlayState state) {
    AcquireSRWLockExclusive(&g_overlayLock);
    const bool owns = OwnsOverlayLocked(gen);
    if (owns) {
        PublishLocked(std::move(state));
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
    return owns;
}

bool IsCurrent(UINT64 gen) {
    AcquireSRWLockShared(&g_overlayLock);
    const bool current = !g_canceled.contains(gen);
    ReleaseSRWLockShared(&g_overlayLock);
    return current;
}

// Hides the overlay; what is still processing finishes without showing it.
// With `onlySeq`, only if nothing newer was shown meanwhile.
void HideOverlay(UINT64 onlySeq = 0) {
    AcquireSRWLockExclusive(&g_overlayLock);
    if (!onlySeq || g_overlayState.seq == onlySeq) {
        g_releasedUpTo = g_dictation;
        PublishLocked(OverlayState{});
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
}

void ShowError(std::wstring message, bool hint = false) {
    OverlayState state;
    state.phase = Phase::Error;
    state.message = std::move(message);
    state.hint = hint;
    Publish(std::move(state));
}

// The settings window, on the Groq key.
void OpenKeyWindow() {
    if (HWND hwnd = g_overlayWnd) {
        PostMessage(hwnd, WM_APP_KEY_WINDOW, 0, 0);
    }
}

// The result card for the last dictation, as it is now. Call with
// g_overlayLock held.
OverlayState ResultCardLocked() {
    OverlayState state;
    state.phase = Phase::Done;
    state.result = *g_last;
    state.pasted = !g_lastPasted.empty();
    state.pastedCurrent = g_lastPasted == g_last->text;
    return state;
}

