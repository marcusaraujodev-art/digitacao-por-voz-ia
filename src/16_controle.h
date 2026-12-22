// 16_controle.h: fila de controle: iniciar, parar e cancelar ditados
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

///////////////////////////////////////////////////////////////////////////////
// Control worker: starts, stops and cancels run IN ORDER on one thread.
// Opening the microphone can block for seconds (Bluetooth), which must never
// freeze the UI thread, and a quick "stop" must never overtake the "start" it
// belongs to.

enum class CtlKind { Toggle, Hold, Stop, Escape, CommandStyle, PasteLast, DictateNow, Retry, ChooseAi };

// "Sem IA" na escolha da cápsula: a transcrição como saiu, sem passar por IA
// de texto (o Dicionário do trabalho e as substituições continuam valendo).
constexpr char kNoAiStyleId[] = "verbatim";

struct Ctl {
    CtlKind kind;
    Mode mode = Mode::Dictate;
    // CommandStyle: the style, and the translation ("" = none). ChooseAi:
    // "ai", "noai" ou "toggle".
    std::string style;
    std::string target;
    // PasteLast from the tray: into the app the user was in, not the menu.
    // Retry from the history: only copied (the user is in the settings).
    bool fromMenu = false;
    // Retry: the failed recording.
    UINT64 id = 0;
};

std::mutex g_ctlLock;
std::condition_variable g_ctlCondition;
std::deque<Ctl> g_ctlQueue;
bool g_ctlQuit;
HANDLE g_ctlThread;

void PostCtl(Ctl ctl) {
    {
        std::lock_guard guard(g_ctlLock);
        g_ctlQueue.push_back(std::move(ctl));
    }
    g_ctlCondition.notify_one();
}

// Worker thread only.
struct Session {
    std::unique_ptr<Recorder> recorder;
    HWND target = nullptr;
    ULONGLONG started = 0;
    Settings settings;
    Config config;
    Mode mode = Mode::Dictate;
    std::string styleId;
    std::string translateTo;
    std::wstring appName;
    std::wstring appId;
    Selection selection;
    std::shared_ptr<PreviewSession> preview;
    HANDLE previewThread = nullptr;
};
std::optional<Session> g_session;
UINT64 g_sessionCount;

// The recording started with a held shortcut: the UI thread stops it when
// the key is released.
std::atomic<bool> g_holdActive;
// That shortcut's key (set by the UI thread on the press).
std::atomic<UINT> g_holdVk;

void StopPreview(Session& session) {
    if (!session.previewThread) {
        return;
    }
    // (It cancels its requests in flight within 50 ms.)
    SetEvent(session.preview->stopEvent);
    // The thread owns its state: waiting longer is never needed.
    if (WaitForSingleObject(session.previewThread, 3000) != WAIT_OBJECT_0) {
        Log(L"The preview thread didn't stop in time");
    }
    CloseHandle(session.previewThread);
    session.previewThread = nullptr;
}

void CancelRecording() {
    if (!g_session) {
        return;
    }
    g_holdActive = false;
    StopPreview(*g_session);
    g_session->recorder->Finish();
    g_session.reset();
    AcquireSRWLockExclusive(&g_overlayLock);
    g_recording = false;
    g_releasedUpTo = g_dictation;
    PublishLocked(OverlayState{});
    ReleaseSRWLockExclusive(&g_overlayLock);
}

// `target`: the window the text goes to (and, for Command, the one with the
// selection).
void StartRecording(Mode mode, bool hold, HWND target) {
    if (g_session) {
        return;
    }
    Session session;
    session.settings = CurrentSettings();
    session.config = CurrentConfig();
    if (UsableProviders(session.config, true).empty()) {
        OpenKeyWindow();
        return;
    }
    const bool command = mode == Mode::Command;
    if (command && IsConsoleWindow(target)) {
        ShowError(NoTerminalText(), true);
        return;
    }
    session.target = target;
    session.mode = mode;
    const std::optional<AppContext> app = WindowApp(session.target);
    // A per-app rule overrides the chosen style for this dictation only.
    const std::string rule = app ? RuleStyle(session.config, *app) : std::string();
    session.styleId = rule.empty() ? session.config.style : rule;
    session.translateTo = mode == Mode::Translate ? session.config.translateTo : "";
    session.appName = app ? app->name : L"";
    session.appId = app ? app->id : L"";
    session.selection.atStop = command && hold;
    session.recorder = std::make_unique<Recorder>();
    std::wstring error;
    if (!session.recorder->Start(session.settings.microphone, &error)) {
        ShowError(error);
        return;
    }
    session.started = GetTickCount64();
    Log(L"Recording started");
    const UINT64 sessionNumber = ++g_sessionCount;
    AcquireSRWLockExclusive(&g_overlayLock);
    g_recording = true;
    g_previewSession = sessionNumber;
    g_previewText.clear();
    g_previewStable = 0;
    OverlayState state;
    state.phase = Phase::Listening;
    state.listenStart = session.started;
    state.translating = mode == Mode::Translate;
    state.command = command;
    state.target = session.translateTo;
    state.styleName = ResolveStyle(session.config, session.styleId).name;
    state.appName = command ? L"" : session.appName;
    // Com IA ou sem IA: escolhido durante a fala, antes de o texto ir para a
    // IA. Com um estilo sem IA já escolhido, "Com IA" usa o Natural.
    if (mode == Mode::Dictate && session.config.askAi) {
        const StyleView style = ResolveStyle(session.config, session.styleId);
        const bool llm = style.kind == StyleKind::Llm;
        state.aiChoice = true;
        state.noAi = !llm;
        state.aiStyleId = llm ? style.id : std::string("natural");
        state.aiStyleName = ResolveStyle(session.config, state.aiStyleId).name;
    }
    if (command) {
        state.selection = hold ? T(L"Reads the selection when you let go",
                                   L"Lê a seleção ao soltar")
                               : T(L"Reading the selection…", L"Lendo a seleção…");
    }
    PublishLocked(std::move(state));
    ReleaseSRWLockExclusive(&g_overlayLock);
    g_holdActive = hold;
    if (session.config.livePreview) {
        session.preview = std::make_shared<PreviewSession>();
        session.preview->capture = session.recorder->State();
        session.preview->language = session.settings.speechLanguage;
        session.preview->session = sessionNumber;
        auto* param = new std::shared_ptr<PreviewSession>(session.preview);
        session.previewThread =
            CreateThread(nullptr, 0, PreviewThreadProc, param, 0, nullptr);
        if (!session.previewThread) {
            delete param;
        }
    }
    g_session = std::move(session);
    if (!command || hold) {
        return;
    }
    // Command by toggle: the selection is copied now, while the user starts
    // speaking (with held keys, Ctrl+C would be another combination: it
    // waits for the release).
    const SelectionCopy copy = CopySelection(target);
    if (!copy.ok || copy.text.empty()) {
        CancelRecording();
        ShowError(copy.ok ? NoSelectionText() : copy.error, true);
        return;
    }
    g_session->selection.text = copy.text;
    // The card shows what's selected, and the styles that apply to it
    // without speaking.
    AcquireSRWLockExclusive(&g_overlayLock);
    if (g_recording && g_overlayState.phase == Phase::Listening) {
        OverlayState next = g_overlayState;
        next.selection = L"“" + OneLinePreview(copy.text, 60) + L"”";
        next.commandChips = true;
        PublishLocked(std::move(next));
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
}

// "Com IA" / "Sem IA" na cápsula (ou Tab) enquanto o ditado grava: troca o
// estilo deste ditado. Nada foi para a IA ainda: o texto só vai depois de
// parar.
void ChooseAi(const std::string& choice) {
    if (!g_session || g_session->mode != Mode::Dictate) {
        return;
    }
    AcquireSRWLockExclusive(&g_overlayLock);
    if (g_recording && g_overlayState.phase == Phase::Listening && g_overlayState.aiChoice) {
        OverlayState next = g_overlayState;
        next.noAi = choice == "toggle" ? !next.noAi : choice == "noai";
        g_session->styleId = next.noAi ? std::string(kNoAiStyleId) : next.aiStyleId;
        next.styleName = ResolveStyle(g_session->config, g_session->styleId).name;
        Log(L"Dictation style chosen while recording: %s", next.noAi ? L"no AI" : L"AI");
        PublishLocked(std::move(next));
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
}

// The stopped recording's job (its audio goes, or stays, with the caller).
std::shared_ptr<Job> JobFromSession(Session& session) {
    auto job = std::make_shared<Job>();
    job->target = session.target;
    job->settings = std::move(session.settings);
    job->config = std::move(session.config);
    job->mode = session.mode;
    job->styleId = std::move(session.styleId);
    job->translateTo = std::move(session.translateTo);
    job->appName = std::move(session.appName);
    job->appId = std::move(session.appId);
    job->selection = std::move(session.selection);
    job->deadline = GetTickCount64() + kProcessDeadlineMs;
    return job;
}

void StopRecording() {
    if (!g_session) {
        return;
    }
    const ULONGLONG elapsed = GetTickCount64() - g_session->started;
    if (elapsed < kTapMs) {
        Log(L"Recording too short: dropped");
        CancelRecording();
        return;
    }
    g_holdActive = false;
    StopPreview(*g_session);
    std::shared_ptr<Job> job = JobFromSession(*g_session);
    job->samples = g_session->recorder->Finish();
    if (g_session->recorder->UsedFallback()) {
        job->warnings.push_back(
            T(L"The chosen microphone wasn't found: the default one recorded.",
              L"O microfone escolhido não foi encontrado: gravado com o "
              L"padrão."));
    }
    if (g_session->recorder->Failed()) {
        job->warnings.push_back(
            T(L"The microphone failed while recording: the audio may be "
              L"incomplete.",
              L"O microfone falhou durante a gravação: o áudio pode estar "
              L"incompleto."));
    }
    g_session.reset();
    Log(L"Recording stopped: %u ms, %u samples", (unsigned)elapsed,
           (unsigned)job->samples.size());
    AcquireSRWLockExclusive(&g_overlayLock);
    g_recording = false;
    job->gen = ++g_dictation;
    OverlayState state;
    state.phase = Phase::Transcribing;
    state.provider = FirstProviderName(job->config, true);
    PublishLocked(std::move(state));
    ReleaseSRWLockExclusive(&g_overlayLock);
    StartJob(std::move(job));
}

// The Command card's chips while listening: the recording stops (its audio
// is dropped) and the selection gets that style (or translation).
void CommandStyle(const std::string& styleId, const std::string& target) {
    if (!g_session || g_session->mode != Mode::Command || g_session->selection.text.empty()) {
        return;
    }
    g_holdActive = false;
    StopPreview(*g_session);
    g_session->recorder->Finish();
    std::shared_ptr<Job> job = JobFromSession(*g_session);
    job->kind = JobKind::CommandStyle;
    job->styleId = styleId;
    job->translateTo = target;
    g_session.reset();
    Log(L"Command: a style on the selection");
    AcquireSRWLockExclusive(&g_overlayLock);
    g_recording = false;
    job->gen = ++g_dictation;
    OverlayState state;
    state.phase = Phase::Refining;
    state.command = true;
    PublishLocked(std::move(state));
    ReleaseSRWLockExclusive(&g_overlayLock);
    StartJob(std::move(job));
}

// "Try again" on a failed transcription: its kept recording processed again
// as it was dictated (the providers as they are now), pasted into its app,
// or only copied when asked from the history.
void RetryFailed(UINT64 id, bool onlyCopy) {
    if (g_session) {
        return;
    }
    auto job = std::make_shared<Job>();
    bool found = false;
    AcquireSRWLockExclusive(&g_failedLock);
    for (FailedRecording& f : g_failed) {
        if (f.id == id && !f.retrying) {
            f.retrying = true;
            found = true;
            job->samples = FromPcm16(f.pcm);
            job->target = f.target;
            job->mode = (Mode)f.mode;
            job->styleId = f.styleId;
            job->translateTo = f.translateTo;
            job->appName = f.appName;
            job->appId = f.appId;
        }
    }
    ReleaseSRWLockExclusive(&g_failedLock);
    if (!found) {
        return;
    }
    NotifyHistory();
    Log(L"Trying a failed recording again");
    job->retryOf = id;
    job->settings = CurrentSettings();
    job->config = CurrentConfig();
    if (onlyCopy) {
        job->settings.autoPaste = false;
    }
    job->deadline = GetTickCount64() + kProcessDeadlineMs;
    AcquireSRWLockExclusive(&g_overlayLock);
    job->gen = ++g_dictation;
    OverlayState state;
    state.phase = Phase::Transcribing;
    state.provider = FirstProviderName(job->config, true);
    PublishLocked(std::move(state));
    ReleaseSRWLockExclusive(&g_overlayLock);
    StartJob(std::move(job));
}

// "Paste again": the last dictation into the app in front now (from the
// tray: the app the user was in).
void PasteLast(bool fromMenu) {
    if (g_session) {
        return;
    }
    std::wstring text;
    AcquireSRWLockShared(&g_overlayLock);
    if (g_last) {
        text = g_last->text;
    }
    ReleaseSRWLockShared(&g_overlayLock);
    if (Trim(text).empty()) {
        // (The newest with a text: a failed one has none.)
        const std::vector<HistoryItem> history = HistorySnapshot();
        for (auto it = history.rbegin(); it != history.rend() && Trim(text).empty(); ++it) {
            text = it->text;
        }
    }
    if (Trim(text).empty()) {
        ShowError(T(L"Nothing dictated to paste yet.", L"Nenhum ditado para colar ainda."), true);
        return;
    }
    Log(L"Paste again: %u characters", (unsigned)text.size());
    const HWND target = fromMenu ? g_lastAppWindow.load() : GetForegroundWindow();
    std::wstring why;
    const PasteOutcome outcome = PasteText(text, target, false, &why);
    if (outcome == PasteOutcome::Failed) {
        ShowError(T(L"Couldn't copy the text: the clipboard is busy.",
                    L"Não foi possível copiar o texto: a área de transferência está ocupada."));
    } else if (!why.empty()) {
        ShowError(why, true);
    }
}

// Esc: cancels the recording, or the processing on screen, or closes the
// bar.
void Escape() {
    if (g_session) {
        CancelRecording();
        return;
    }
    AcquireSRWLockExclusive(&g_overlayLock);
    UINT64 canceledGen = 0;
    if (g_overlayState.phase == Phase::Transcribing ||
        g_overlayState.phase == Phase::Refining) {
        canceledGen = g_dictation;
        g_canceled.insert(canceledGen);
        Log(L"Processing of dictation %u canceled", (unsigned)canceledGen);
    }
    g_releasedUpTo = g_dictation;
    PublishLocked(OverlayState{});
    ReleaseSRWLockExclusive(&g_overlayLock);
    if (canceledGen) {
        CancelJob(canceledGen);
    }
}

DWORD WINAPI ControlThreadProc(void*) {
    for (;;) {
        Ctl ctl;
        {
            std::unique_lock lock(g_ctlLock);
            g_ctlCondition.wait(lock,
                                [] { return g_ctlQuit || !g_ctlQueue.empty(); });
            if (g_ctlQuit) {
                break;
            }
            ctl = std::move(g_ctlQueue.front());
            g_ctlQueue.pop_front();
        }
        switch (ctl.kind) {
            case CtlKind::Toggle:
                if (g_session) {
                    StopRecording();
                } else {
                    StartRecording(ctl.mode, false, GetForegroundWindow());
                }
                break;
            case CtlKind::Hold:
                StartRecording(ctl.mode, true, GetForegroundWindow());
                break;
            case CtlKind::DictateNow:
                // From the tray: the menu has the focus, so the text goes to
                // the app the user was in.
                if (g_session) {
                    StopRecording();
                } else {
                    HWND target = g_lastAppWindow;
                    if (target && IsWindow(target)) {
                        FocusWindow(target);
                    } else {
                        target = GetForegroundWindow();
                    }
                    StartRecording(Mode::Dictate, false, target);
                }
                break;
            case CtlKind::Stop:
                StopRecording();
                break;
            case CtlKind::Escape:
                Escape();
                break;
            case CtlKind::CommandStyle:
                CommandStyle(ctl.style, ctl.target);
                break;
            case CtlKind::PasteLast:
                PasteLast(ctl.fromMenu);
                break;
            case CtlKind::Retry:
                RetryFailed(ctl.id, ctl.fromMenu);
                break;
            case CtlKind::ChooseAi:
                ChooseAi(ctl.style);
                break;
        }
    }
    // Unloading: the recording is dropped.
    if (g_session) {
        StopPreview(*g_session);
        g_session->recorder->Finish();
        g_session.reset();
    }
    return 0;
}

// Modo reunião (23_reuniao.h), usado pela bandeja, pelas configurações e no
// encerramento.
bool MeetingRunning();
ULONGLONG MeetingElapsedMs();
void ToggleMeeting();
std::wstring MeetingsFolder();
void StopMeetingForShutdown();

