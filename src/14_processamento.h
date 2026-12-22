// 14_processamento.h: processamento de um ditado: transcrição, IA, substituições e colar
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Work done on its own thread: a dictation's processing, a chip's rewrite,
// the card's paste

std::atomic<bool> g_stopping;

// The result of the settings' key test buttons (and how long it took).
SRWLOCK g_keyTestLock = SRWLOCK_INIT;
std::wstring g_keyTestText;
bool g_keyTestOk;
unsigned g_keyTestMs;
bool g_keyTestRunning;
// Which provider was tested.
std::string g_keyTestProvider;

// The history's "Redo" (settings window): which dictation, and how it went.
SRWLOCK g_redoLock = SRWLOCK_INIT;
UINT64 g_redoId;
bool g_redoRunning;
bool g_redoOk;
std::wstring g_redoText;

enum class JobKind { Dictation, CommandStyle, Restyle, Paste, KeyTest, RedoHistory };

// "Command": the selected text. Copied when a toggle recording starts, or
// once the held keys are released (`atStop`).
struct Selection {
    bool atStop = false;
    std::wstring text;
};

struct Job {
    JobKind kind = JobKind::Dictation;
    UINT64 gen = 0;
    std::string key;
    Settings settings;
    Config config;
    HttpCancel cancel;
    ULONGLONG deadline = 0;
    // Dictation.
    std::vector<float> samples;
    HWND target = nullptr;
    Mode mode = Mode::Dictate;
    Selection selection;
    std::string styleId;
    std::string translateTo;
    std::wstring appName;
    std::wstring appId;
    std::vector<std::wstring> warnings;
    // Restyle: the chip ("" target = no translation).
    std::string chip;
    // Paste: Ctrl+Z first (the card's "Replace").
    bool replace = false;
    // Dictation: a failed recording tried again (its number).
    UINT64 retryOf = 0;
};

struct RunningJob {
    HANDLE thread;
    std::shared_ptr<Job> job;
};

std::mutex g_jobsLock;
std::vector<RunningJob> g_jobs;

struct CommandOutcome {
    bool ok = false;
    std::wstring text;
    // Who applied it.
    std::wstring provider;
    std::wstring error;
    bool badKey = false;
};

// "Command": the spoken instruction applied to the selected text (and
// translated to `target` when set).
CommandOutcome ApplyCommand(const std::wstring& instruction,
                            const std::wstring& selection,
                            const std::string& target,
                            const std::wstring& appName,
                            const Config& config,
                            ULONGLONG deadline,
                            HttpCancel* cancel) {
    CommandOutcome out;
    const std::string system = CommandPrompt(config.dictionary, WideToUtf8(appName), target);
    const std::string selection8 = WideToUtf8(selection);
    const std::string user = CommandMessage(WideToUtf8(instruction), selection8);
    const unsigned maxTokens =
        (unsigned)std::clamp<size_t>(selection8.size() + 1024, 1024, 8192);
    std::wstring used;
    const ChatReply r = ChatAny(system, user, maxTokens, config, deadline, cancel, &used);
    if (!r.ok) {
        out.error = T(L"Couldn't apply the command. ", L"Não foi possível aplicar o comando. ") +
                    used + L": " + r.error.message;
        out.badKey = r.error.badKey;
        return out;
    }
    out.provider = used;
    out.text = CleanCommandOutput(target.empty() ? r.text : DropEchoedSource(r.text, selection),
                                  selection);
    if (!HasWords(out.text) && HasWords(selection)) {
        out.error = T(L"The AI returned an empty text: nothing was changed.",
                      L"A IA devolveu um texto vazio: nada foi alterado.");
        return out;
    }
    out.ok = true;
    return out;
}

// The end of every dictation and Command: the paste (or only the copy), the
// last result, the card and the history.
void FinishResult(Job& job, DictationResult result, float seconds) {
    // Substituições e códigos de programa no padrão do catálogo. Não num
    // Comando: ali o texto é a seleção reescrita, não um ditado.
    if (!result.command) {
        result.text = FinishDictatedText(result.text, job.config.dictionary,
                                         StyleWantsCodeNames(job.config, result.styleId),
                                         job.config.workDictionary);
    }
    std::wstring why;
    PasteOutcome outcome;
    if (job.settings.autoPaste) {
        outcome = PasteText(result.text, job.target, false, &why,
                            result.command ? PasteFor::Command : PasteFor::Dictation);
    } else {
        std::lock_guard guard(g_inputLock);
        outcome = SetClipboardText(result.text) ? PasteOutcome::Copied
                                                : PasteOutcome::Failed;
    }
    if (outcome == PasteOutcome::Failed) {
        result.warnings.push_back(
            T(L"Couldn't copy the text: the clipboard is busy.",
              L"Não foi possível copiar o texto: a área de transferência "
              L"está ocupada."));
    }
    if (!why.empty()) {
        result.warnings.insert(result.warnings.begin(), why);
    }
    AcquireSRWLockExclusive(&g_overlayLock);
    // Only the newest finished dictation becomes the last one.
    if (!g_last || g_last->id < result.id) {
        g_last = result;
        g_lastPasted =
            outcome == PasteOutcome::Pasted ? result.text : std::wstring();
        if (OwnsOverlayLocked(job.gen)) {
            PublishLocked(ResultCardLocked());
        }
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
    if (job.config.historyEnabled || job.config.saveHistory) {
        HistoryItem item;
        item.id = result.id;
        GetLocalTime(&item.time);
        item.raw = result.raw;
        item.text = result.text;
        item.styleId = result.styleId;
        item.target = result.target;
        item.appName = result.appName;
        item.appId = job.appId;
        item.command = result.command;
        item.source = result.source;
        item.language = result.language;
        item.pasted = outcome == PasteOutcome::Pasted;
        item.words = CountWords(result.text);
        item.seconds = seconds;
        item.provider = result.provider;
        item.voice = result.voice;
        if (job.config.saveHistory) {
            SaveHistoryItem(item, result.command ? std::wstring()
                                                 : ResolveStyle(job.config, result.styleId).name);
        }
        if (job.config.historyEnabled) {
            AddHistory(std::move(item));
        }
    }
    if (outcome == PasteOutcome::Pasted) {
        NoteCaretAfterPaste();
    }
}

void ProcessDictation(Job& job) {
    auto fail = [&](const std::wstring& message, bool hint = false) {
        OverlayState state;
        state.phase = Phase::Error;
        state.message = message;
        state.hint = hint;
        PublishOwned(job.gen, std::move(state));
    };
    const bool command = job.mode == Mode::Command;
    // A retry ends here one way or another: its recording, if still kept,
    // can be tried again.
    struct RetryEnd {
        UINT64 id;
        ~RetryEnd() {
            if (id) {
                SetRetrying(id, false);
            }
        }
    } retryEnd{job.retryOf};
    // Command: the selection first (nothing selected, nothing to do). Held
    // keys are released by now.
    if (command && job.selection.atStop) {
        const SelectionCopy copy = CopySelection(job.target);
        if (!copy.ok) {
            fail(copy.error, true);
            return;
        }
        job.selection.text = copy.text;
    }
    if (command && job.selection.text.empty()) {
        fail(NoSelectionText(), true);
        return;
    }
    const auto [start, end] = TrimSilence(job.samples);
    if (end - start < kSampleRate / 4) {
        fail(T(L"No speech detected. Check the microphone.",
               L"Nenhuma fala detectada. Verifique o microfone."));
        return;
    }
    const std::vector<float> voiced(job.samples.begin() + start,
                                    job.samples.begin() + end);
    const float voicedSeconds = (float)voiced.size() / kSampleRate;
    const std::wstring& language = job.settings.speechLanguage;
    const ULONGLONG started = GetTickCount64();
    std::wstring voice;
    // (O filtro de vozes ao redor vem antes do volume: senão elas também
    // seriam aumentadas.)
    const Transcript t = TranscribeAny(ToWav(Normalize(GateBackground(voiced, job.config.micFilter))),
                                       language, job.config,
                                       job.deadline, &job.cancel, &voice);
    if (g_stopping || !IsCurrent(job.gen)) {
        return;
    }
    if (!t.ok) {
        Log(L"Transcription failed: %s (%s)", t.error.message.c_str(),
               t.error.detail.c_str());
        OverlayState state;
        state.phase = Phase::Error;
        state.message = T(L"Transcription failed. ", L"Falha na transcrição. ") + voice +
                        L": " + t.error.message;
        state.keyProblem = t.error.badKey;
        // The recording is kept to try again, so a long dictation isn't
        // lost (not a Command's: its selection may be gone by then).
        if (!command) {
            if (job.retryOf) {
                DeleteHistory(job.retryOf);
            }
            FailedRecording recording;
            recording.id = job.gen;
            recording.pcm = ToPcm16(voiced);
            recording.target = job.target;
            recording.mode = (int)job.mode;
            recording.styleId = job.styleId;
            recording.translateTo = job.translateTo;
            recording.appName = job.appName;
            recording.appId = job.appId;
            HistoryItem item;
            item.id = job.gen;
            GetLocalTime(&item.time);
            item.styleId = job.styleId;
            item.target = job.translateTo;
            item.appName = job.appName;
            item.appId = job.appId;
            item.language = language;
            item.voice = voice;
            item.seconds = voicedSeconds;
            item.failed = true;
            item.error = state.message;
            KeepFailed(std::move(recording), std::move(item), job.config.historyEnabled);
            state.retryId = job.gen;
            state.message += L"\n" + std::wstring(T(L"The recording is kept: you can try again.",
                                                    L"A gravação foi guardada: dá para tentar "
                                                    L"de novo."));
        }
        PublishOwned(job.gen, std::move(state));
        if (t.error.badKey) {
            OpenKeyWindow();
        }
        return;
    }
    // Transcribed at last: the failed one is done with.
    if (job.retryOf) {
        DeleteHistory(job.retryOf);
    }
    const std::wstring raw = StripAnnotations(t.text);
    // Never the dictated text in the log (privacy): only its length.
    Log(L"Transcribed %.1f s of voice in %u ms: %u characters (%S)",
           voicedSeconds, (unsigned)(GetTickCount64() - started),
           (unsigned)raw.size(), t.language.empty() ? "?" : t.language.c_str());
    // What was heard decides the clean-up (Portuguese fillers only in
    // Portuguese) and keeps the AI in that language.
    const std::wstring spoken = t.language.empty() ? language : Utf8ToWide(t.language);
    // "Ah." alone is a hesitation, not speech: never sent to the LLM.
    if (IsHallucinationVoiced(raw, voicedSeconds) ||
        !HasWords(RemoveFillers(raw, spoken))) {
        fail(T(L"No speech detected.", L"Nenhuma fala detectada."));
        return;
    }
    DictationResult result;
    result.id = job.gen;
    result.raw = raw;
    result.target = job.translateTo;
    result.appName = job.appName;
    result.warnings = job.warnings;
    result.window = job.target;
    result.language = spoken;
    result.voice = voice;
    if (command) {
        OverlayState state;
        state.phase = Phase::Refining;
        state.command = true;
        state.provider = FirstProviderName(job.config, false);
        PublishOwned(job.gen, std::move(state));
        const std::wstring instruction =
            job.config.removeFillers ? RemoveFillers(raw, spoken) : raw;
        const CommandOutcome out =
            ApplyCommand(instruction, job.selection.text, "", job.appName, job.config,
                         job.deadline, &job.cancel);
        if (g_stopping || !IsCurrent(job.gen)) {
            return;
        }
        if (!out.ok) {
            fail(out.error);
            if (out.badKey) {
                OpenKeyWindow();
            }
            return;
        }
        result.text = out.text;
        result.styleId = "command";
        result.command = true;
        result.source = job.selection.text;
        result.provider = out.provider;
    } else {
        const StyleView style = ResolveStyle(job.config, job.styleId);
        if (style.kind == StyleKind::Llm || !job.translateTo.empty()) {
            OverlayState state;
            state.phase = Phase::Refining;
            state.provider = FirstProviderName(job.config, false);
            PublishOwned(job.gen, std::move(state));
        }
        const Refined refined =
            // Substituições já aqui: a IA recebe o termo certo, não o ouvido.
            Refine(ApplyReplacements(*ListsFor(job.config.workDictionary), job.config.dictionary,
                                     raw, false),
                   style,
                   job.translateTo, job.appName, job.config, spoken,
                   job.deadline, &job.cancel);
        if (g_stopping || !IsCurrent(job.gen)) {
            return;
        }
        result.text = refined.text;
        result.styleId = style.id;
        result.provider = refined.provider;
        if (!refined.warning.empty()) {
            result.warnings.push_back(refined.warning);
        }
    }
    FinishResult(job, std::move(result), voicedSeconds);
}

// The Command card's style chips while listening: the selection rewritten
// in a style (or translated) without a spoken instruction.
void ProcessCommandStyle(Job& job) {
    const StyleView style = ResolveStyle(job.config, job.styleId);
    const Refined refined =
        Refine(job.selection.text, style, job.translateTo, job.appName, job.config, L"auto",
               job.deadline, &job.cancel, true);
    if (g_stopping || !IsCurrent(job.gen)) {
        return;
    }
    DictationResult result;
    result.id = job.gen;
    // Also the instruction "Another version" sends later (to the AI, so in
    // the prompts' language).
    result.raw = L"Reescreva no estilo " + style.name;
    result.text = refined.text;
    result.styleId = style.id;
    result.target = job.translateTo;
    result.appName = job.appName;
    result.provider = refined.provider;
    result.warnings = job.warnings;
    result.window = job.target;
    result.command = true;
    result.source = job.selection.text;
    if (!refined.warning.empty()) {
        result.warnings.push_back(refined.warning);
    }
    FinishResult(job, std::move(result), 0);
}

// A chip: the last result redone from its transcript with another style or
// translation ("lang:xx", "notranslate", a style id, or "command": another
// version of a Command).
void ProcessRestyle(Job& job) {
    AcquireSRWLockShared(&g_overlayLock);
    std::optional<DictationResult> last = g_last;
    ReleaseSRWLockShared(&g_overlayLock);
    if (!last || last->id != job.gen) {
        return;
    }
    std::string styleId = last->styleId;
    std::string target = last->target;
    if (job.chip.starts_with("lang:")) {
        target = job.chip.substr(5);
    } else if (job.chip == "notranslate") {
        target.clear();
    } else {
        styleId = job.chip;
    }
    const ULONGLONG deadline = GetTickCount64() + kProcessDeadlineMs;
    Refined refined;
    if (last->command && styleId == "command") {
        const CommandOutcome out =
            ApplyCommand(last->raw, last->source, target, last->appName, job.config, deadline,
                         &job.cancel);
        refined.text = out.ok ? out.text : last->text;
        refined.provider = out.provider;
        refined.warning = out.error;
    } else if (last->command) {
        // A Command's styles rewrite the text that was selected.
        refined = Refine(last->source, ResolveStyle(job.config, styleId), target, last->appName,
                         job.config, L"auto", deadline, &job.cancel, true);
    } else {
        refined = Refine(last->raw, ResolveStyle(job.config, styleId), target, last->appName,
                         job.config, last->language, deadline, &job.cancel);
    }
    if (g_stopping) {
        return;
    }
    AcquireSRWLockExclusive(&g_overlayLock);
    // A newer dictation finished, or a recording started, meanwhile: the
    // screen belongs to it.
    const bool stillLast = g_last && g_last->id == job.gen;
    if (stillLast) {
        g_last->text = refined.text;
        g_last->styleId = styleId;
        g_last->target = target;
        g_last->provider = refined.provider;
        g_last->warnings.clear();
        if (!refined.warning.empty()) {
            g_last->warnings.push_back(refined.warning);
        }
        if (!g_recording && g_overlayState.phase == Phase::Done &&
            g_overlayState.result.id == job.gen) {
            PublishLocked(ResultCardLocked());
        }
    }
    const std::wstring text = refined.text;
    ReleaseSRWLockExclusive(&g_overlayLock);
    if (stillLast) {
        {
            std::lock_guard guard(g_inputLock);
            SetClipboardText(text);
        }
        UpdateHistory(job.gen, text, styleId, target);
    }
}

// The card's "Paste" / "Replace": the shown version into the app it was
// dictated in.
void ProcessPaste(Job& job) {
    AcquireSRWLockShared(&g_overlayLock);
    std::optional<DictationResult> last = g_last;
    ReleaseSRWLockShared(&g_overlayLock);
    if (!last || last->id != job.gen) {
        return;
    }
    std::wstring why;
    const PasteOutcome outcome =
        PasteText(last->text, last->window, job.replace, &why);
    AcquireSRWLockExclusive(&g_overlayLock);
    if (g_last && g_last->id == job.gen) {
        if (outcome == PasteOutcome::Pasted) {
            g_lastPasted = last->text;
        }
        if (!g_recording && g_overlayState.phase == Phase::Done &&
            g_overlayState.result.id == job.gen) {
            OverlayState state = ResultCardLocked();
            state.actionError = why;
            PublishLocked(std::move(state));
        }
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
    if (outcome == PasteOutcome::Pasted && job.replace) {
        NoteCaretAfterPaste();
    }
}

// The settings' "Test text" / "Test voice": a tiny real request with the
// saved key.
void ProcessKeyTest(Job& job) {
    const ULONGLONG started = GetTickCount64();
    const ULONGLONG deadline = started + 20000;
    bool ok;
    ProviderError error;
    // (The provider is in translateTo.)
    const std::string& provider = job.translateTo;
    const Config::ProviderModels models = ModelsOf(job.config, provider);
    if (job.chip == "voice") {
        // 1.2 s of quiet tone: checks the key, the model and the audio path.
        std::vector<float> samples(19200);
        for (size_t i = 0; i < samples.size(); i++) {
            samples[i] = std::sin(i * 0.37f) * 0.002f;
        }
        const Transcript t = TranscribeOnce(ToWav(samples), models.sttModel, L"en", job.key,
                                            deadline, &job.cancel, false, provider,
                                            models.baseUrl);
        ok = t.ok;
        error = t.error;
    } else {
        const ChatReply r = ProviderChat(provider, models.baseUrl, models.model,
                                         "Responda exatamente: OK", "teste", 256, job.key,
                                         deadline, &job.cancel);
        ok = r.ok;
        error = r.error;
    }
    WCHAR elapsed[32];
    swprintf_s(elapsed, L" \u00B7 %u ms", (unsigned)(GetTickCount64() - started));
    AcquireSRWLockExclusive(&g_keyTestLock);
    g_keyTestRunning = false;
    g_keyTestOk = ok;
    g_keyTestMs = (unsigned)(GetTickCount64() - started);
    g_keyTestText = ok ? std::wstring(T(L"The key works", L"A chave funciona")) + elapsed +
                             L" · " +
                             Utf8ToWide(job.chip == "voice" ? models.sttModel : models.model)
                       : ProviderName(provider) + L": " + error.message;
    ReleaseSRWLockExclusive(&g_keyTestLock);
    if (HWND settings = g_settingsWnd) {
        PostMessage(settings, WM_APP_TEST, 0, 0);
    }
}

// The history's "Redo": a dictation done again, always from its original
// transcript (or the original selection and instruction of a Command), in
// another style or translation. The item changes in place and the new text
// is copied.
void ProcessRedoHistory(Job& job) {
    auto finish = [&](bool ok, std::wstring text) {
        AcquireSRWLockExclusive(&g_redoLock);
        if (g_redoId == job.gen) {
            g_redoRunning = false;
            g_redoOk = ok;
            g_redoText = std::move(text);
        }
        ReleaseSRWLockExclusive(&g_redoLock);
        if (HWND settings = g_settingsWnd) {
            PostMessage(settings, WM_APP_TEST, 0, 0);
        }
    };
    std::optional<HistoryItem> found;
    for (const HistoryItem& item : HistorySnapshot()) {
        if (item.id == job.gen) {
            found = item;
        }
    }
    if (!found) {
        finish(false, T(L"This dictation isn't in the history anymore.",
                        L"Esse ditado não está mais no histórico."));
        return;
    }
    const HistoryItem& item = *found;
    const ULONGLONG deadline = GetTickCount64() + kProcessDeadlineMs;
    Refined refined;
    if (item.command && job.chip == "command") {
        const CommandOutcome out = ApplyCommand(item.raw, item.source, job.translateTo,
                                                item.appName, job.config, deadline, &job.cancel);
        if (!out.ok) {
            finish(false, out.error);
            return;
        }
        refined.text = out.text;
    } else if (item.command) {
        refined = Refine(item.source, ResolveStyle(job.config, job.chip), job.translateTo,
                         item.appName, job.config, L"auto", deadline, &job.cancel, true);
    } else {
        refined = Refine(item.raw, ResolveStyle(job.config, job.chip), job.translateTo,
                         item.appName, job.config, item.language, deadline, &job.cancel);
    }
    if (g_stopping) {
        return;
    }
    {
        std::lock_guard guard(g_inputLock);
        SetClipboardText(refined.text);
    }
    UpdateHistory(item.id, refined.text, job.chip, job.translateTo);
    // The card's chips and "paste again" use the new version too.
    AcquireSRWLockExclusive(&g_overlayLock);
    if (g_last && g_last->id == item.id) {
        g_last->text = refined.text;
        g_last->styleId = job.chip;
        g_last->target = job.translateTo;
        if (!g_recording && g_overlayState.phase == Phase::Done &&
            g_overlayState.result.id == item.id) {
            PublishLocked(ResultCardLocked());
        }
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
    finish(refined.warning.empty(), refined.warning.empty()
                                        ? std::wstring(T(L"Redone and copied", L"Refeito e copiado"))
                                        : refined.warning);
}

DWORD WINAPI JobThreadProc(void* param) {
    std::shared_ptr<Job> job = std::move(*(std::shared_ptr<Job>*)param);
    delete (std::shared_ptr<Job>*)param;
    // (An exception here, out of memory say, would end the whole process.)
    try {
        switch (job->kind) {
            case JobKind::Dictation:
                ProcessDictation(*job);
                break;
            case JobKind::CommandStyle:
                ProcessCommandStyle(*job);
                break;
            case JobKind::Restyle:
                ProcessRestyle(*job);
                break;
            case JobKind::Paste:
                ProcessPaste(*job);
                break;
            case JobKind::KeyTest:
                ProcessKeyTest(*job);
                break;
            case JobKind::RedoHistory:
                ProcessRedoHistory(*job);
                break;
        }
    } catch (const std::exception& e) {
        Log(L"Job stopped by an error: %S", e.what());
        // Its "Transcribing…" bar doesn't stay up.
        AcquireSRWLockExclusive(&g_overlayLock);
        if (job->gen == g_dictation && (g_overlayState.phase == Phase::Transcribing ||
                                        g_overlayState.phase == Phase::Refining)) {
            g_releasedUpTo = g_dictation;
            PublishLocked(OverlayState{});
        }
        ReleaseSRWLockExclusive(&g_overlayLock);
    }
    if (job->kind == JobKind::Dictation || job->kind == JobKind::CommandStyle) {
        // Nothing asks about this dictation any more.
        AcquireSRWLockExclusive(&g_overlayLock);
        g_canceled.erase(job->gen);
        ReleaseSRWLockExclusive(&g_overlayLock);
    }
    return 0;
}

void StartJob(std::shared_ptr<Job> job) {
    std::lock_guard guard(g_jobsLock);
    // Checked under the lock the teardown also takes: no thread starts once
    // it began.
    if (g_stopping) {
        return;
    }
    std::erase_if(g_jobs, [](const RunningJob& running) {
        if (WaitForSingleObject(running.thread, 0) != WAIT_OBJECT_0) {
            return false;
        }
        CloseHandle(running.thread);
        return true;
    });
    auto* param = new std::shared_ptr<Job>(job);
    HANDLE thread = CreateThread(nullptr, 0, JobThreadProc, param, 0, nullptr);
    if (!thread) {
        delete param;
        Log(L"CreateThread failed");
        return;
    }
    g_jobs.push_back({thread, std::move(job)});
}

void CancelJob(UINT64 gen) {
    std::lock_guard guard(g_jobsLock);
    for (RunningJob& running : g_jobs) {
        if ((running.job->kind == JobKind::Dictation ||
             running.job->kind == JobKind::CommandStyle) &&
            running.job->gen == gen) {
            CancelHttp(&running.job->cancel);
        }
    }
}

void StopJobs() {
    std::vector<RunningJob> jobs;
    {
        std::lock_guard guard(g_jobsLock);
        jobs.swap(g_jobs);
    }
    for (RunningJob& running : jobs) {
        CancelHttp(&running.job->cancel);
    }
    for (RunningJob& running : jobs) {
        // A canceled request ends at once; the paste waits 1.5 s at most.
        if (WaitForSingleObject(running.thread, 10000) != WAIT_OBJECT_0) {
            Log(L"A worker thread didn't stop in time");
        }
        CloseHandle(running.thread);
    }
}

// From the result card (UI thread): a chip, or the paste buttons.
void StartCardJob(JobKind kind, UINT64 gen, std::string chip, bool replace) {
    auto job = std::make_shared<Job>();
    job->kind = kind;
    job->gen = gen;
    job->chip = std::move(chip);
    job->replace = replace;
    job->settings = CurrentSettings();
    job->config = CurrentConfig();
    StartJob(std::move(job));
}

