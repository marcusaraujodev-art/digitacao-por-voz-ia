// 15_previa_ao_vivo.h: prévia ao vivo enquanto a pessoa fala
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Live preview: the phrase being spoken, re-transcribed about every second
// while recording (FlowVoice 2.1). whisper-large-v3 and
// whisper-large-v3-turbo (separate limits) each have one request in flight
// at a time, spaced by what's left of the model's budget and always leaving
// a request and the audio for the final transcription; an answer for audio
// a newer one already covered is dropped. A word turns solid
// only once two answers in a row agree on it (LocalAgreement-2); the rest
// may still change. A phrase is closed at a pause past 12 s, at 15 s at the
// latest. Whisper invents text on very short windows: a dictation's first
// text needs 2 s of voice, and below 3 s it shows only once a second answer
// agrees (1 s and 2 s for the next phrases).

constexpr ULONGLONG kPreviewGapMs = 950;
constexpr float kCommitAfterSeconds = 12;
constexpr float kForceCommitSeconds = 15;

// The phrase being spoken: its words, the first `locked` of them agreed on.
struct Phrase {
    std::vector<std::wstring> words;
    size_t locked = 0;

    static std::vector<std::wstring> Split(std::wstring_view text) {
        std::vector<std::wstring> words;
        size_t i = 0;
        while (i < text.size()) {
            while (i < text.size() && IsSpace(text[i])) {
                i++;
            }
            size_t end = i;
            while (end < text.size() && !IsSpace(text[end])) {
                end++;
            }
            if (end > i) {
                words.emplace_back(text.substr(i, end - i));
            }
            i = end;
        }
        return words;
    }

    static std::wstring Join(const std::vector<std::wstring>& words, size_t from, size_t to) {
        std::wstring text;
        for (size_t i = from; i < to && i < words.size(); i++) {
            text += (text.empty() ? L"" : L" ") + words[i];
        }
        return text;
    }

    std::wstring Text() const { return Join(words, 0, words.size()); }

    // The words a new answer shares with what's shown (the previous answer)
    // become stable.
    size_t Agree(const std::vector<std::wstring>& next) {
        auto norm = [](const std::wstring& w) {
            const std::vector<std::wstring> n = NormWords(w);
            return n.empty() ? std::wstring() : n[0];
        };
        size_t k = 0;
        while (k < words.size() && k < next.size() && norm(words[k]) == norm(next[k])) {
            k++;
        }
        locked = std::max(locked, k);
        return k;
    }

    // An answer from the main model: keeps the stable words, replaces the
    // rest. When it contradicts a stable word, only what it says after the
    // stable words (lined up) is used.
    void ApplyFull(const std::wstring& text) {
        const std::vector<std::wstring> next = Split(text);
        const size_t k = Agree(next);
        if (k >= locked) {
            words.resize(k);
            words.insert(words.end(), next.begin() + k, next.end());
            return;
        }
        size_t drop;
        std::wstring rest;
        if (PreviewExtension(Join(words, 0, locked), text, &drop, &rest, 0)) {
            words.resize(locked);
            for (std::wstring& w : Split(rest)) {
                words.push_back(std::move(w));
            }
        }
    }

    // An answer from the other model: agreement, then it only appends after
    // the shown words (it may replace up to two unstable ones). Not lined up:
    // it replaces the unstable words, but never shortens the text.
    void ApplyExtend(const std::wstring& text) {
        const std::vector<std::wstring> next = Split(text);
        const size_t k = Agree(next);
        size_t drop;
        std::wstring rest;
        if (PreviewExtension(Text(), text, &drop, &rest, words.size() - locked)) {
            words.resize(words.size() - drop);
            for (std::wstring& w : Split(rest)) {
                words.push_back(std::move(w));
            }
        } else if (k >= locked && next.size() >= words.size()) {
            words.resize(k);
            words.insert(words.end(), next.begin() + k, next.end());
        }
    }
};

struct PreviewLane {
    std::string provider;
    std::string key;
    std::string base;
    std::string model;
    // Re-transcribes the phrase; otherwise (turbo next to v3) it mostly
    // appends the words after it, keeping v3's wording.
    bool primary = false;
    ULONGLONG lastSent = 0;
    // Exactly one request at a time per model, on its own thread: its
    // answers land in order.
    HANDLE thread = nullptr;
    HttpCancel cancel;
    std::atomic<bool> busy{false};
    std::atomic<bool> off{false};
};

struct PreviewSession {
    std::shared_ptr<CaptureState> capture;
    HANDLE stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    std::wstring language;
    UINT64 session = 0;
    // Made by the preview thread.
    std::vector<std::unique_ptr<PreviewLane>> lanes;
    // The text so far, shared by the requests' threads.
    std::mutex lock;
    size_t committedAt = 0;
    // The newest audio an answer covered: an older answer is dropped (the
    // text never goes back in time).
    size_t appliedEnd = 0;
    // A phrase's closing answer is pending: nothing else goes until it
    // lands (it mustn't go stale).
    bool commitInFlight = false;
    std::vector<std::wstring> segments;
    Phrase phrase;
    // A phrase's first text, waiting for a second answer that agrees.
    std::wstring pending;
    std::atomic<bool> badKey{false};

    ~PreviewSession() { CloseHandle(stopEvent); }
};

// One line, single spaces, first letter capitalized.
std::wstring TidyPreview(std::wstring_view text) {
    return CapitalizeFirst(OneLine(text));
}

void PublishPreview(UINT64 session, std::wstring text, size_t stable) {
    AcquireSRWLockExclusive(&g_overlayLock);
    if (g_previewSession == session && g_recording) {
        g_previewText = std::move(text);
        g_previewStable = stable;
        if (HWND hwnd = g_overlayWnd) {
            PostMessage(hwnd, WM_APP_PREVIEW, 0, 0);
        }
    }
    ReleaseSRWLockExclusive(&g_overlayLock);
}

// A phrase ends at a real pause once it's long, or when it's too long.
bool ShouldCommit(const std::vector<float>& window) {
    const float seconds = (float)window.size() / kSampleRate;
    if (seconds > kForceCommitSeconds) {
        return true;
    }
    if (seconds <= kCommitAfterSeconds) {
        return false;
    }
    const float level = std::max(Rms(window.data(), window.size()), 1e-4f);
    const size_t tail = std::min(window.size(), (size_t)(kSampleRate * 7 / 10));
    return Rms(window.data() + window.size() - tail, tail) < level * 0.2f;
}

// An answer for the audio [start, end): shown, or dropped. Call with the
// session's lock held.
bool AcceptPreview(PreviewSession& s,
                   bool primary,
                   size_t start,
                   size_t end,
                   const std::wstring& text,
                   float voiced,
                   float seconds,
                   bool commit) {
    // From a phrase already closed.
    if (start != s.committedAt) {
        return false;
    }
    // Covers less audio than what's shown.
    if (end <= s.appliedEnd) {
        return false;
    }
    s.appliedEnd = end;
    // A classic invention, or a loop (real speech is < ~25 characters a
    // second).
    if (IsHallucinationVoiced(text, voiced) || text.size() > seconds * 30 + 40) {
        return false;
    }
    if (s.phrase.words.empty() && !commit) {
        // A phrase's first text: only with enough voice or a second opinion.
        const bool anySegment = std::any_of(s.segments.begin(), s.segments.end(),
                                            [](const std::wstring& t) { return !t.empty(); });
        if (voiced < (anySegment ? 2.0f : 3.0f) &&
            !(!s.pending.empty() && Agrees(s.pending, text))) {
            s.pending = text;
            return false;
        }
    }
    s.pending.clear();
    if (!primary && !s.phrase.words.empty()) {
        s.phrase.ApplyExtend(text);
    } else {
        s.phrase.ApplyFull(text);
    }
    if (commit) {
        s.segments.push_back(s.phrase.Text());
        s.phrase = Phrase{};
        s.committedAt = end;
    }
    return true;
}

// The line shown and how much of its start is stable. Call with the
// session's lock held.
void PublishPreviewLocked(PreviewSession& s) {
    std::wstring full;
    auto push = [&](const std::wstring& part) {
        if (!part.empty()) {
            full += (full.empty() ? L"" : L" ") + part;
        }
    };
    for (const std::wstring& segment : s.segments) {
        push(segment);
    }
    push(Phrase::Join(s.phrase.words, 0, s.phrase.locked));
    const size_t stable = full.size();
    push(Phrase::Join(s.phrase.words, s.phrase.locked, s.phrase.words.size()));
    PublishPreview(s.session, full, stable);
}

struct PreviewRequest {
    std::shared_ptr<PreviewSession> session;
    PreviewLane* lane;
    size_t start;
    size_t end;
    std::vector<float> window;
    float voiced;
    bool commit;
};

DWORD WINAPI PreviewRequestThreadProc(void* param) {
    std::unique_ptr<PreviewRequest> r((PreviewRequest*)param);
    PreviewSession& s = *r->session;
    PreviewLane& lane = *r->lane;
    const float seconds = (float)r->window.size() / kSampleRate;
    const Transcript t = TranscribeOnce(ToWav(Normalize(GateBackground(
                                            r->window, CurrentConfig().micFilter))),
                                        lane.model, s.language,
                                        lane.key, GetTickCount64() + 15000, &lane.cancel, false,
                                        lane.provider, lane.base);
    {
        std::lock_guard guard(s.lock);
        if (r->commit) {
            s.commitInFlight = false;
        }
        if (!t.ok) {
            // (A 429 is in the model's budget now: it waits by itself.)
            if (t.error.badKey) {
                s.badKey = true;
            } else if (t.error.modelGone) {
                lane.off = true;
            }
        } else if (WaitForSingleObject(s.stopEvent, 0) == WAIT_TIMEOUT &&
                   AcceptPreview(s, lane.primary, r->start, r->end,
                                 TidyPreview(StripAnnotations(t.text)), r->voiced, seconds,
                                 r->commit)) {
            PublishPreviewLocked(s);
        }
    }
    lane.busy = false;
    return 0;
}

void RunPreview(const std::shared_ptr<PreviewSession>& session) {
    constexpr size_t kSr = kSampleRate;
    PreviewSession& s = *session;
    // The first speech provider: Groq's two Whisper models take turns
    // (separate limits); another provider has one lane.
    const std::vector<ProviderUse> speech = UsableProviders(CurrentConfig(), true);
    if (speech.empty()) {
        return;
    }
    const ProviderUse& first = speech.front();
    auto addLane = [&](std::string name, bool primary) {
        auto lane = std::make_unique<PreviewLane>();
        lane->provider = first.id;
        lane->key = first.key;
        lane->base = first.base;
        lane->model = std::move(name);
        lane->primary = primary;
        s.lanes.push_back(std::move(lane));
    };
    addLane(first.model, true);
    if (first.id == "groq" &&
        (first.model == "whisper-large-v3" || first.model == "whisper-large-v3-turbo")) {
        addLane(first.model == "whisper-large-v3" ? "whisper-large-v3-turbo" : "whisper-large-v3",
                false);
    }
    ULONGLONG lastSend = 0;
    size_t lastEnd = 0;
    while (WaitForSingleObject(s.stopEvent, 50) == WAIT_TIMEOUT && !s.badKey) {
        const ULONGLONG now = GetTickCount64();
        if (now - lastSend < kPreviewGapMs) {
            continue;
        }
        size_t start;
        bool anyShown;
        {
            std::lock_guard guard(s.lock);
            if (s.commitInFlight) {
                continue;
            }
            start = s.committedAt;
            anyShown = !s.phrase.words.empty() ||
                       std::any_of(s.segments.begin(), s.segments.end(),
                                   [](const std::wstring& t) { return !t.empty(); });
        }
        std::vector<float> window;
        AcquireSRWLockShared(&s.capture->lock);
        const size_t total = s.capture->samples.size();
        if (total > start) {
            window.assign(s.capture->samples.begin() + start, s.capture->samples.end());
        }
        ReleaseSRWLockShared(&s.capture->lock);
        const size_t end = start + window.size();
        // Nothing new worth a request (silence after the last one).
        if (window.empty() || end < lastEnd + kSr * 3 / 10) {
            continue;
        }
        const auto [vs, ve] = TrimSilence(window);
        const float voiced = (float)(ve - vs) / kSr;
        if (voiced < (anyShown ? 1.0f : 2.0f)) {
            continue;
        }
        const float seconds = (float)window.size() / kSr;
        // The free model that has been due the longest.
        PreviewLane* lane = nullptr;
        ULONGLONG laneDue = 0;
        for (const std::unique_ptr<PreviewLane>& l : s.lanes) {
            if (l->off || l->busy) {
                continue;
            }
            // (Only Groq tells its limits: the others go every 3.1 s, FlowVoice's.)
            const LONGLONG gate =
                l->provider == "groq" ? WithBudget(l->model, [&](Budget& b) {
                    return b.Gate(now, seconds, l->primary ? (float)total / kSr : -1.0f);
                })
                                      : 3100;
            const ULONGLONG due = gate < 0 ? now + (ULONGLONG)-gate
                                           : std::max(now, l->lastSent + (ULONGLONG)gate);
            if (due <= now && (!lane || due < laneDue ||
                               (due == laneDue && l->lastSent < lane->lastSent))) {
                lane = l.get();
                laneDue = due;
            }
        }
        if (!lane) {
            continue;
        }
        // The main model closes the phrase; the other one only if the main
        // one can't get to it.
        const bool commit = ShouldCommit(window) &&
                            (lane->primary || seconds > kForceCommitSeconds + 3);
        if (lane->thread) {
            // (Finished: `busy` was cleared at its end.)
            WaitForSingleObject(lane->thread, INFINITE);
            CloseHandle(lane->thread);
            lane->thread = nullptr;
        }
        if (commit) {
            std::lock_guard guard(s.lock);
            s.commitInFlight = true;
        }
        lane->busy = true;
        lane->lastSent = now;
        lastSend = now;
        lastEnd = end;
        auto* request = new PreviewRequest{session, lane, start, end, std::move(window),
                                           voiced, commit};
        lane->thread = CreateThread(nullptr, 0, PreviewRequestThreadProc, request, 0, nullptr);
        if (!lane->thread) {
            delete request;
            lane->busy = false;
            std::lock_guard guard(s.lock);
            s.commitInFlight = false;
        }
    }
    // The requests in flight end at once.
    for (const std::unique_ptr<PreviewLane>& lane : s.lanes) {
        CancelHttp(&lane->cancel);
    }
    for (const std::unique_ptr<PreviewLane>& lane : s.lanes) {
        if (lane->thread) {
            WaitForSingleObject(lane->thread, INFINITE);
            CloseHandle(lane->thread);
            lane->thread = nullptr;
        }
    }
}

DWORD WINAPI PreviewThreadProc(void* param) {
    std::shared_ptr<PreviewSession> session =
        std::move(*(std::shared_ptr<PreviewSession>*)param);
    delete (std::shared_ptr<PreviewSession>*)param;
    RunPreview(session);
    return 0;
}

