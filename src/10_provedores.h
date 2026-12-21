// 10_provedores.h: chaves de API (DPAPI), provedores de voz e texto, gravação da configuração
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// API key: DPAPI-encrypted for the current Windows account, in the mod's
// storage (which belongs to the machine, so the value name carries the
// account's SID).

std::wstring g_userSid;

std::wstring CurrentUserSid() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return {};
    }
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    std::wstring sid;
    if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size)) {
        PWSTR text;
        if (ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid, &text)) {
            sid = text;
            LocalFree(text);
        }
    }
    CloseHandle(token);
    return sid;
}

// A provider's key, per Windows account (Groq's keeps its first name).
std::wstring KeyValueName(std::string_view provider = "groq") {
    return provider == "groq" ? L"groqKey_" + g_userSid
                              : L"key_" + Utf8ToWide(provider) + L"_" + g_userSid;
}

// Not the key's bytes alone: an app reading the mod's storage can't decrypt
// it with a plain CryptUnprotectData call.
DATA_BLOB KeyEntropy(const std::string& text) {
    return DATA_BLOB{(DWORD)text.size(), (BYTE*)text.data()};
}

std::string LoadApiKey(std::string_view provider = "groq") {
    BYTE blob[4096];
    const size_t size = StorageGetBinary(KeyValueName(provider).c_str(), blob,
                                          sizeof(blob));
    if (!size) {
        return {};
    }
    DATA_BLOB in{(DWORD)size, blob};
    const std::string entropyText = "ai-voice-typing/" + std::string(provider);
    DATA_BLOB entropy = KeyEntropy(entropyText);
    DATA_BLOB out{};
    if (!CryptUnprotectData(&in, nullptr, &entropy, nullptr, nullptr,
                            CRYPTPROTECT_UI_FORBIDDEN, &out)) {
        Log(L"Stored key not readable: error %u", GetLastError());
        return {};
    }
    std::string key((const char*)out.pbData, out.cbData);
    SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return key;
}

// Saves `key` (an empty key removes the stored one).
bool SaveApiKey(const std::string& key, std::string_view provider = "groq") {
    if (key.empty()) {
        return StorageDelete(KeyValueName(provider).c_str());
    }
    DATA_BLOB in{(DWORD)key.size(), (BYTE*)key.data()};
    const std::string entropyText = "ai-voice-typing/" + std::string(provider);
    DATA_BLOB entropy = KeyEntropy(entropyText);
    DATA_BLOB out{};
    if (!CryptProtectData(&in, nullptr, &entropy, nullptr, nullptr,
                          CRYPTPROTECT_UI_FORBIDDEN, &out)) {
        Log(L"Key not encrypted: error %u", GetLastError());
        return false;
    }
    const BOOL saved =
        StorageSetBinary(KeyValueName(provider).c_str(), out.pbData, out.cbData);
    LocalFree(out.pbData);
    return saved;
}

// "gsk_…a1b2": enough to tell keys apart, not enough to use one.
std::wstring MaskKey(std::string_view key) {
    if (key.size() <= 10) {
        return std::wstring(key.size(), L'•');
    }
    return Utf8ToWide(key.substr(0, 4)) + L"…" +
           Utf8ToWide(key.substr(key.size() - 4));
}

// What a user pastes: one key or several (FlowVoice's list: commas,
// semicolons or line breaks between them), maybe with spaces or quotes.
// Several come back joined by commas.
std::string CleanPastedKey(std::wstring_view text) {
    std::string key;
    for (wchar_t c : text) {
        if (c == L',' || c == L';' || c == L'\r' || c == L'\n') {
            if (!key.empty() && key.back() != ',') {
                key.push_back(',');
            }
        } else if (c > L' ' && c < 0x7F && c != L'"' && c != L'\'') {
            key.push_back((char)c);
        }
    }
    if (!key.empty() && key.back() == ',') {
        key.pop_back();
    }
    return key;
}

// A provider's saved keys, in order: they take turns when one is refused
// or out of quota (FlowVoice's).
std::vector<std::string> SplitKeys(std::string_view text) {
    std::vector<std::string> keys;
    size_t start = 0;
    while (start <= text.size()) {
        const size_t comma = std::min(text.find(',', start), text.size());
        if (comma > start) {
            keys.emplace_back(text.substr(start, comma - start));
        }
        start = comma + 1;
    }
    return keys;
}

// The list as it's stored (commas between the keys).
std::string JoinKeys(const std::vector<std::string>& keys) {
    std::string text;
    for (const std::string& key : keys) {
        text += (text.empty() ? "" : ",") + key;
    }
    return text;
}

////////////////////////////////////////////////////////////////////////////////
// The providers: speech to text, chat, and Groq's model list

// Set when the mod unloads: waits in progress end at once.
HANDLE g_stopEvent;

constexpr PCWSTR kGroqApi = L"https://api.groq.com/openai/v1";

// (None without a key: an OpenAI-compatible server may need none.)
std::wstring AuthHeader(const std::string& key) {
    return key.empty() ? std::wstring() : L"Authorization: Bearer " + Utf8ToWide(key) + L"\r\n";
}

// Time left for one request before the dictation's deadline (0 = none).
DWORD TimeLeft(ULONGLONG deadline) {
    const ULONGLONG now = GetTickCount64();
    if (now + 1500 > deadline) {
        return 0;
    }
    return (DWORD)std::min<ULONGLONG>(deadline - now, 60000);
}

ProviderError TooLong() {
    ProviderError e;
    e.message = T(L"it took too long", L"demorou demais");
    return e;
}

// What's left of one Whisper model's free limits, shared by the live
// preview and the final transcription (FlowVoice 2.1). Groq's limits are per
// model for the whole account: 20 requests a minute (not in the headers:
// estimated here), and per day and audio seconds per hour (from the
// x-ratelimit headers). A request under 10 s of audio is billed as 10 s.
constexpr float kRpm = 20;
constexpr float kRpmRefillSeconds = 3;
constexpr float kMinBilledSeconds = 10;
// Fastest spacing per model when the budget is plentiful.
constexpr float kLaneMinGapSeconds = 1.9f;
// Budget above what refills is spread over this much use.
constexpr float kSpreadSeconds = 900;

float Billed(float seconds) {
    return std::max(seconds, kMinBilledSeconds);
}

// A token bucket as Groq reports it: what's left, the capacity, the refill
// per second.
struct Bucket {
    float remaining = 0;
    float cap = 0;
    float rate = 0;

    void Refill(float dt) { remaining = std::min(remaining + rate * dt, cap); }

    // The spacing that spreads the spare budget (above `reserve`) over
    // kSpreadSeconds, or -(seconds to wait) until `cost` fits without
    // touching `reserve`.
    float Spacing(float cost, float reserve) const {
        const float available = remaining - reserve;
        if (available < cost) {
            return -std::min((cost - available) / std::max(rate, 1e-6f), 3600.0f);
        }
        return cost / (rate + (available - cost) / kSpreadSeconds);
    }
};

struct Budget {
    // Requests a minute: estimated, starts half full.
    Bucket rpm{kRpm / 2, kRpm, 1 / kRpmRefillSeconds};
    std::optional<Bucket> requests;
    std::optional<Bucket> audio;
    ULONGLONG at = GetTickCount64();
    ULONGLONG pausedUntil = 0;

    void Advance(ULONGLONG now) {
        const float dt = now > at ? (now - at) / 1000.0f : 0;
        at = std::max(at, now);
        rpm.Refill(dt);
        for (std::optional<Bucket>* b : {&requests, &audio}) {
            if (*b) {
                (*b)->Refill(dt);
            }
        }
    }

    void Book(ULONGLONG now, float seconds) {
        Advance(now);
        rpm.remaining -= 1;
        if (requests) {
            requests->remaining -= 1;
        }
        if (audio) {
            audio->remaining -= Billed(seconds);
        }
    }

    // Groq's own numbers replace the estimates.
    void Observe(ULONGLONG now, const RateInfo& r) {
        Advance(now);
        auto bucket = [](float remaining, float cap, float reset,
                         const std::optional<Bucket>& previous, float defaultRate) {
            const float rate = reset > 0 && cap > remaining ? (cap - remaining) / reset
                               : previous                  ? previous->rate
                                                           : defaultRate;
            return Bucket{remaining, cap, rate};
        };
        if (r.remainingRequests >= 0 && r.limitRequests > 0) {
            requests = bucket(r.remainingRequests, r.limitRequests, r.resetRequests, requests,
                              r.limitRequests / 86400);
        }
        if (r.remainingAudio >= 0 && r.limitAudio > 0) {
            audio = bucket(r.remainingAudio, r.limitAudio, r.resetAudio, audio,
                           r.limitAudio / 3600);
        }
    }

    // 429: wait what Groq asked; the minute's budget is spent.
    void Limited(ULONGLONG now, float seconds) {
        Advance(now);
        pausedUntil = now + (ULONGLONG)(std::clamp(seconds, 1.0f, 60.0f) * 1000);
        rpm.remaining = std::min(rpm.remaining, 0.0f);
    }

    // May a request with `seconds` of audio go now? Positive: the minimum
    // spacing (ms) since the model's last request; negative: wait this many
    // ms. `finalSeconds` >= 0 keeps one request and that much audio for the
    // final transcription.
    LONGLONG Gate(ULONGLONG now, float seconds, float finalSeconds) const {
        if (now < pausedUntil) {
            return -(LONGLONG)(pausedUntil - now);
        }
        Budget b = *this;
        b.Advance(now);
        const float keepRequests = finalSeconds >= 0 ? 1.0f : 0.0f;
        const float keepAudio = finalSeconds >= 0 ? Billed(finalSeconds) : 0.0f;
        // From ~3 s a request (the refill) when nearly empty down to
        // kLaneMinGapSeconds with room.
        const float available = b.rpm.remaining - keepRequests;
        if (available < 1) {
            return -(LONGLONG)((1 - available) * kRpmRefillSeconds * 1000);
        }
        const float room = std::clamp((available - 1) / (kRpm / 2), 0.0f, 1.0f);
        float gap = kRpmRefillSeconds - (kRpmRefillSeconds - kLaneMinGapSeconds) * room;
        const std::pair<const std::optional<Bucket>*, std::pair<float, float>> checks[] = {
            {&b.requests, {1.0f, keepRequests}},
            {&b.audio, {Billed(seconds), keepAudio}},
        };
        for (const auto& [bucket, costs] : checks) {
            if (*bucket) {
                const float spacing = (*bucket)->Spacing(costs.first, costs.second);
                if (spacing < 0) {
                    return (LONGLONG)(spacing * 1000);
                }
                gap = std::max(gap, spacing);
            }
        }
        return (LONGLONG)(std::max(gap, kLaneMinGapSeconds) * 1000);
    }
};

// Per model, for as long as the mod runs (dictations share it).
SRWLOCK g_budgetLock = SRWLOCK_INIT;
std::vector<std::pair<std::string, Budget>> g_budgets;

template <typename Work>
auto WithBudget(const std::string& model, Work work) {
    AcquireSRWLockExclusive(&g_budgetLock);
    auto it = std::find_if(g_budgets.begin(), g_budgets.end(),
                           [&](const auto& b) { return b.first == model; });
    if (it == g_budgets.end()) {
        g_budgets.push_back({model, Budget{}});
        it = g_budgets.end() - 1;
    }
    auto result = work(it->second);
    ReleaseSRWLockExclusive(&g_budgetLock);
    return result;
}

// The cloud providers (FlowVoice's, without the local ones): where their
// OpenAI-style API is, their default models and where to get a key.
struct ProviderSpec {
    const char* id;
    PCWSTR name;
    // "" = the address the user gives (OpenAI-compatible).
    const char* base;
    const char* model;
    // "" = it doesn't transcribe.
    const char* sttModel;
    const char* keyUrl;
};

constexpr ProviderSpec kProviders[] = {
    {"groq", L"Groq", "https://api.groq.com/openai/v1", "openai/gpt-oss-20b", "whisper-large-v3",
     "https://console.groq.com/keys"},
    {"gemini", L"Google Gemini", "https://generativelanguage.googleapis.com/v1beta/openai",
     "gemini-3.1-flash-lite", "gemini-3.1-flash-lite", "https://aistudio.google.com/apikey"},
    {"openrouter", L"OpenRouter", "https://openrouter.ai/api/v1", "google/gemma-4-31b-it:free", "",
     "https://openrouter.ai/settings/keys"},
    {"mistral", L"Mistral", "https://api.mistral.ai/v1", "mistral-small-latest",
     "voxtral-mini-latest", "https://console.mistral.ai"},
    {"openai", L"OpenAI", "https://api.openai.com/v1", "gpt-6-luna", "gpt-transcribe",
     "https://platform.openai.com/api-keys"},
    {"custom", L"OpenAI-compatible", "", "", "", ""},
};

const ProviderSpec* FindProvider(std::string_view id) {
    for (const ProviderSpec& spec : kProviders) {
        if (id == spec.id) {
            return &spec;
        }
    }
    return nullptr;
}

std::wstring ProviderName(std::string_view id) {
    if (id == "custom") {
        return T(L"OpenAI-compatible", L"Compatível com OpenAI");
    }
    const ProviderSpec* spec = FindProvider(id);
    return spec ? spec->name : Utf8ToWide(id);
}

// The API's address: the provider's own, or the user's (custom).
std::wstring ProviderBase(std::string_view id, std::string_view custom) {
    const ProviderSpec* spec = FindProvider(id);
    std::string base = spec && spec->base[0] ? spec->base : std::string(custom);
    while (!base.empty() && base.back() == '/') {
        base.pop_back();
    }
    return Utf8ToWide(base);
}

struct Transcript {
    bool ok = false;
    std::wstring text;
    // The code of the language Whisper heard ("" = not asked or unknown).
    std::string language;
    ProviderError error;
};

struct ChatReply {
    bool ok = false;
    std::wstring text;
    ProviderError error;
};

// A chat completion request (any provider), its answer's text.
ChatReply PostChat(std::string_view provider,
                   const std::wstring& base,
                   const std::string& key,
                   const std::string& body,
                   DWORD timeout,
                   HttpCancel* cancel) {
    ChatReply r;
    std::wstring headers = L"Content-Type: application/json\r\n" + AuthHeader(key);
    if (provider == "openrouter") {
        // (OpenRouter's app attribution.)
        headers += L"X-Title: AI Voice Typing\r\n";
    }
    const HttpResult http =
        HttpsRequest(L"POST", base + L"/chat/completions", headers, body, timeout, cancel);
    if (!http.done) {
        r.error = NetError(http.error);
        return r;
    }
    if (http.status < 200 || http.status >= 300) {
        r.error = FriendlyError(http.status, http.body, http.retryAfter);
        return r;
    }
    Json json;
    std::string text;
    const Json* choice = nullptr;
    if (ParseJson(http.body, &json) && json.Get("choices")) {
        choice = json.Get("choices")->At(0);
    }
    const Json* message = choice ? choice->Get("message") : nullptr;
    const Json* content = message ? message->Get("content") : nullptr;
    if (content && content->String()) {
        text = *content->String();
    } else if (content && content->type == Json::Type::Array) {
        for (const Json& part : content->items) {
            if (const Json* t = part.Get("text"); t && t->String()) {
                text += *t->String();
            }
        }
    }
    r.text = Trim(Utf8ToWide(text));
    if (r.text.empty()) {
        r.error.message = T(L"the AI returned an empty answer",
                            L"a IA devolveu uma resposta vazia");
        const Json* finish = choice ? choice->Get("finish_reason") : nullptr;
        r.error.detail =
            finish && finish->String() ? Utf8ToWide(*finish->String()) : L"";
        return r;
    }
    r.ok = true;
    return r;
}

std::string Base64(std::string_view data) {
    static constexpr char kDigits[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve((data.size() + 2) / 3 * 4);
    for (size_t i = 0; i < data.size(); i += 3) {
        const UINT32 n = ((UINT32)(BYTE)data[i] << 16) |
                         (i + 1 < data.size() ? (UINT32)(BYTE)data[i + 1] << 8 : 0) |
                         (i + 2 < data.size() ? (UINT32)(BYTE)data[i + 2] : 0);
        out.push_back(kDigits[(n >> 18) & 63]);
        out.push_back(kDigits[(n >> 12) & 63]);
        out.push_back(i + 1 < data.size() ? kDigits[(n >> 6) & 63] : '=');
        out.push_back(i + 2 < data.size() ? kDigits[n & 63] : '=');
    }
    return out;
}

// One attempt. `language` is "auto" or an ISO code. Whisper gets no
// "prompt": an instruction or a word list isn't obeyed by Whisper, and on
// quiet or ambiguous audio it's transcribed as if it had been spoken.
// `detect`: also ask which language it heard (Groq: a longer answer, only
// for the final transcription). Gemini listens through its chat
// (FlowVoice's instruction).
Transcript TranscribeOnce(const std::string& wav,
                          const std::string& model,
                          const std::wstring& language,
                          const std::string& key,
                          ULONGLONG deadline,
                          HttpCancel* cancel,
                          bool detect = false,
                          std::string_view provider = "groq",
                          std::string_view customBase = "") {
    Transcript t;
    const DWORD timeout = TimeLeft(deadline);
    if (!timeout) {
        t.error = TooLong();
        return t;
    }
    const std::wstring base = ProviderBase(provider, customBase);
    if (provider == "gemini") {
        const std::string where =
            language == L"auto" ? "no idioma falado"
                                : "no idioma \"" + WideToUtf8(language) + "\"";
        const std::string instruction =
            "Transcreva este áudio literalmente " + where +
            ", palavra por palavra, com pontuação. Não resuma, não traduza, não comente e "
            "nunca censure palavrões. Responda somente com a transcrição. Se não houver fala, "
            "responda vazio.";
        const std::string body =
            "{\"model\":" + JsonQuote(model) +
            ",\"temperature\":0,\"messages\":[{\"role\":\"user\",\"content\":[{\"type\":"
            "\"text\",\"text\":" +
            JsonQuote(instruction) +
            "},{\"type\":\"input_audio\",\"input_audio\":{\"data\":\"" + Base64(wav) +
            "\",\"format\":\"wav\"}}]}]}";
        const ChatReply r = PostChat(provider, base, key, body, timeout, cancel);
        t.ok = r.ok;
        t.text = r.text;
        t.error = r.error;
        return t;
    }
    Multipart form(NewBoundary());
    form.File("file", "audio.wav", "audio/wav", wav);
    form.Field("model", model);
    const bool groq = provider == "groq";
    form.Field("response_format", detect && groq ? "verbose_json" : "json");
    form.Field("temperature", "0");
    if (language != L"auto") {
        // (OpenAI's newer transcription models take a list: FlowVoice's.)
        form.Field(provider == "openai" ? "languages" : "language", WideToUtf8(language));
    }
    const HttpResult http = HttpsRequest(
        L"POST", base + L"/audio/transcriptions",
        AuthHeader(key) + form.ContentTypeHeader(), form.Finish(), timeout,
        cancel);
    if (!http.done) {
        t.error = NetError(http.error);
        return t;
    }
    const bool ok = http.status >= 200 && http.status < 300;
    if (!ok) {
        t.error = FriendlyError(http.status, http.body, http.retryAfter);
    }
    if (groq) {
        // Every request Groq answered counts against the model's limits.
        const float seconds = wav.size() > 44 ? (wav.size() - 44) / (kSampleRate * 2.0f) : 0;
        WithBudget(model, [&](Budget& b) {
            const ULONGLONG now = GetTickCount64();
            b.Book(now, seconds);
            if (ok) {
                b.Observe(now, http.rate);
            } else if (http.status == 429) {
                b.Limited(now, t.error.retryAfter >= 0 ? t.error.retryAfter : 10);
            }
            return 0;
        });
    }
    if (!ok) {
        return t;
    }
    Json json;
    const Json* text = ParseJson(http.body, &json) ? json.Get("text") : nullptr;
    if (!text || !text->String()) {
        t.error.message = T(L"unexpected answer from the service",
                            L"resposta inesperada do serviço");
        t.error.detail = Utf8ToWide(http.body.substr(0, 300));
        return t;
    }
    t.ok = true;
    t.text = Trim(Utf8ToWide(*text->String()));
    if (const Json* heard = json.Get("language"); heard && heard->String()) {
        t.language = LanguageFromWhisper(Utf8ToWide(*heard->String()));
    }
    return t;
}

// `bare`: without the optional knobs some models refuse.
ChatReply ChatOnce(const std::string& model,
                   const std::string& system,
                   const std::string& user,
                   unsigned maxTokens,
                   const std::string& key,
                   ULONGLONG deadline,
                   HttpCancel* cancel,
                   bool bare,
                   std::string_view provider = "groq",
                   std::string_view customBase = "") {
    ChatReply r;
    const DWORD timeout = TimeLeft(deadline);
    if (!timeout) {
        r.error = TooLong();
        return r;
    }
    std::string body = "{\"model\":" + JsonQuote(model) +
                       ",\"messages\":[{\"role\":\"system\",\"content\":" +
                       JsonQuote(system) +
                       "},{\"role\":\"user\",\"content\":" + JsonQuote(user) + "}]" +
                       // (OpenAI's newer models refuse max_tokens.)
                       (provider == "openai" ? ",\"max_completion_tokens\":" : ",\"max_tokens\":") +
                       std::to_string(maxTokens) + ",\"stream\":false";
    if (!bare) {
        // Fast, non-thinking rewrites (FlowVoice's knobs per provider).
        const std::string m = AsciiLower(model);
        if (provider != "openai") {
            body += ",\"temperature\":0.2";
        }
        if (provider == "groq") {
            body += ",\"include_reasoning\":false";
        }
        if ((provider == "groq" && m.find("gpt-oss") != std::string::npos) ||
            (provider == "openai" &&
             (m.starts_with("gpt-5") || m.starts_with("gpt-6") || m.starts_with("o"))) ||
            provider == "gemini") {
            body += ",\"reasoning_effort\":\"low\"";
        }
    }
    body += "}";
    return PostChat(provider, ProviderBase(provider, customBase), key, body, timeout, cancel);
}

ChatReply ProviderChat(std::string_view provider,
                       std::string_view customBase,
                       const std::string& model,
                       const std::string& system,
                       const std::string& user,
                       unsigned maxTokens,
                       const std::string& key,
                       ULONGLONG deadline,
                       HttpCancel* cancel) {
    ChatReply r = ChatOnce(model, system, user, maxTokens, key, deadline, cancel, false, provider,
                           customBase);
    // Some models reject the optional knobs: once more, bare.
    if (!r.ok && r.error.status == 400 && !r.error.keyProblem && !r.error.modelGone) {
        r = ChatOnce(model, system, user, maxTokens, key, deadline, cancel, true, provider,
                     customBase);
    }
    return r;
}

ChatReply GroqChat(const std::string& model,
                   const std::string& system,
                   const std::string& user,
                   unsigned maxTokens,
                   const std::string& key,
                   ULONGLONG deadline,
                   HttpCancel* cancel) {
    return ProviderChat("groq", "", model, system, user, maxTokens, key, deadline, cancel);
}

bool ListGroqModels(const std::string& key,
                    HttpCancel* cancel,
                    std::vector<std::string>* ids) {
    const HttpResult http =
        HttpsRequest(L"GET", std::wstring(kGroqApi) + L"/models",
                     AuthHeader(key), {}, 15000, cancel);
    Json json;
    const Json* data = nullptr;
    if (http.done && http.status == 200 && ParseJson(http.body, &json)) {
        data = json.Get("data");
    }
    if (!data || data->type != Json::Type::Array) {
        Log(L"Model list not read: HTTP %u, error %u", http.status,
               http.error);
        return false;
    }
    for (const Json& model : data->items) {
        if (const Json* id = model.Get("id"); id && id->String()) {
            ids->push_back(*id->String());
        }
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Per-user configuration storage

SRWLOCK g_configLock = SRWLOCK_INIT;
Config g_config;

std::wstring ConfigValueName() {
    return L"config_" + g_userSid;
}

// True when, on a keyboard layout the user has, AltGr (which is Ctrl+Alt)
// with this key types something: Hungarian and Czech type "@" with AltGr+V,
// "ł" with AltGr+K. A Ctrl+Alt shortcut there would take that character.
bool AltGrTypesWith(UINT vk) {
    HKL layouts[32];
    const int count = GetKeyboardLayoutList(ARRAYSIZE(layouts), layouts);
    BYTE state[256] = {};
    state[VK_CONTROL] = state[VK_LCONTROL] = state[VK_MENU] = state[VK_RMENU] = 0x80;
    for (int i = 0; i < count; i++) {
        WCHAR typed[8];
        const UINT scan = MapVirtualKeyEx(vk, MAPVK_VK_TO_VSC, layouts[i]);
        // 4: without changing the keyboard's state (dead keys).
        const int n = ToUnicodeEx(vk, scan, state, typed, ARRAYSIZE(typed), 4, layouts[i]);
        if (n < 0 || (n > 0 && typed[0] >= L' ')) {
            return true;
        }
    }
    return false;
}

void LoadConfig() {
    // Every writer stays under kConfigMaxChars: one read.
    auto buffer = std::make_unique_for_overwrite<WCHAR[]>(kConfigMaxChars + 1);
    const size_t length = StorageGetString(ConfigValueName().c_str(),
                                            buffer.get(), kConfigMaxChars + 1);
    const std::string stored =
        length ? WideToUtf8(std::wstring_view(buffer.get(), length)) : std::string();
    Config config = length ? ConfigFromJson(stored) : Config{};
    // The Ctrl+Alt default, until saved once: not where it'd take a
    // character the keyboard types (the user can still choose it).
    Json json;
    if ((!ParseJson(stored, &json) || !json.Get("commandHotkey")) && AltGrTypesWith('K')) {
        Log(L"AltGr types with K: no default Command shortcut");
        config.commandHotkey.clear();
    }
    AcquireSRWLockExclusive(&g_configLock);
    g_config = std::move(config);
    ReleaseSRWLockExclusive(&g_configLock);
}

Config CurrentConfig() {
    AcquireSRWLockShared(&g_configLock);
    Config config = g_config;
    ReleaseSRWLockShared(&g_configLock);
    return config;
}

void ShowError(std::wstring message, bool hint);

template <typename Change>
void UpdateConfig(Change change) {
    AcquireSRWLockExclusive(&g_configLock);
    const Config before = g_config;
    change(g_config);
    NormalizeConfig(&g_config);
    const std::wstring json = Utf8ToWide(ConfigToJson(g_config));
    const bool tooBig = json.size() > kConfigMaxChars;
    if (tooBig) {
        // Saved, it couldn't be read back (everything would reset at the
        // next start): the change isn't kept. Only many long custom styles
        // get here.
        Log(L"Change not saved: the configuration would be too big");
        g_config = before;
    } else if (!StorageSetString(ConfigValueName().c_str(), json.c_str())) {
        Log(L"Configuration not saved");
    }
    ReleaseSRWLockExclusive(&g_configLock);
    if (tooBig) {
        ShowError(T(L"Too many long custom styles to save this change: shorten or delete one.",
                    L"Estilos personalizados longos demais para salvar esta mudança: encurte ou "
                    L"apague um."),
                  false);
    }
    if (HWND overlay = g_overlayWnd) {
        PostMessage(overlay, WM_APP_RELOAD, 0, 0);
    }
    if (HWND settings = g_settingsWnd) {
        PostMessage(settings, WM_APP_TEST, 0, 0);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Model self-healing: when Groq says a model is gone, the best working one
// from its live list replaces it (saved), and the call is retried once

std::mutex g_healLock;
// Last attempt per failed model: the same thing is never retried in a loop.
std::vector<std::pair<std::string, ULONGLONG>> g_healAttempts;

// 1: works; 0: not for us (try the next one); -1: can't tell now (key).
int VerifyModel(ModelKind kind,
                const std::string& model,
                const std::string& key,
                HttpCancel* cancel) {
    const ULONGLONG deadline = GetTickCount64() + 20000;
    ProviderError error;
    bool ok;
    if (kind == ModelKind::Stt) {
        // 1.2 s of quiet tone: checks the model and the audio input.
        std::vector<float> samples(19200);
        for (size_t i = 0; i < samples.size(); i++) {
            samples[i] = std::sin(i * 0.37f) * 0.002f;
        }
        const Transcript t =
            TranscribeOnce(ToWav(samples), model, L"en", key, deadline, cancel);
        ok = t.ok;
        error = t.error;
    } else {
        const ChatReply r = GroqChat(model, "Responda exatamente: OK", "teste",
                                     256, key, deadline, cancel);
        ok = r.ok;
        error = r.error;
    }
    if (ok) {
        return 1;
    }
    if (error.keyProblem) {
        return -1;
    }
    Log(L"Model %S doesn't serve: %s", model.c_str(), error.detail.c_str());
    return 0;
}

// The model to use instead of `failed`, or nothing (the caller keeps its
// error).
std::optional<std::string> HealModel(ModelKind kind,
                                     const std::string& failed,
                                     const std::string& key,
                                     HttpCancel* cancel) {
    std::lock_guard guard(g_healLock);
    const Config config = CurrentConfig();
    const std::string& current =
        kind == ModelKind::Stt ? config.sttModel : config.chatModel;
    if (current != failed) {
        return current;  // healed by another dictation meanwhile
    }
    const std::string attempt = (kind == ModelKind::Stt ? "stt:" : "chat:") + failed;
    const ULONGLONG now = GetTickCount64();
    for (const auto& [name, at] : g_healAttempts) {
        if (name == attempt && now - at < 10 * 60 * 1000) {
            return std::nullopt;
        }
    }
    std::erase_if(g_healAttempts,
                  [&](const auto& a) { return a.first == attempt; });
    g_healAttempts.push_back({attempt, now});
    std::vector<std::string> ids;
    if (!ListGroqModels(key, cancel, &ids)) {
        return std::nullopt;
    }
    const std::vector<std::string> candidates = RankModels(kind, ids, failed);
    for (size_t i = 0; i < candidates.size() && i < 4; i++) {
        const int verdict = VerifyModel(kind, candidates[i], key, cancel);
        if (verdict < 0) {
            // Not the model's fault: another attempt may come soon.
            std::erase_if(g_healAttempts,
                          [&](const auto& a) { return a.first == attempt; });
            return std::nullopt;
        }
        if (verdict > 0) {
            Log(L"Model %S replaced by %S", failed.c_str(),
                   candidates[i].c_str());
            UpdateConfig([&](Config& c) {
                (kind == ModelKind::Stt ? c.sttModel : c.chatModel) =
                    candidates[i];
            });
            return candidates[i];
        }
    }
    return std::nullopt;
}

Transcript TranscribeGroq(const std::string& wav,
                          const std::wstring& language,
                          const std::string& key,
                          ULONGLONG deadline,
                          HttpCancel* cancel) {
    std::string model = CurrentConfig().sttModel;
    Transcript t = TranscribeOnce(wav, model, language, key, deadline, cancel, true);
    if (!t.ok && t.error.modelGone) {
        if (auto healed = HealModel(ModelKind::Stt, model, key, cancel)) {
            model = *healed;
            t = TranscribeOnce(wav, model, language, key, deadline, cancel, true);
        }
    }
    // Rate limited (often by the live preview a moment ago): a short wait,
    // or the other Whisper model (it has its own limit).
    if (!t.ok && t.error.status == 429) {
        if (t.error.retryAfter >= 0 && t.error.retryAfter <= 3) {
            Log(L"Rate limited, retrying in %.1f s", t.error.retryAfter);
            const DWORD waitMs =
                (DWORD)(std::max(t.error.retryAfter, 0.3f) * 1000);
            if (WaitForSingleObject(g_stopEvent, waitMs) == WAIT_TIMEOUT) {
                t = TranscribeOnce(wav, model, language, key, deadline, cancel, true);
            }
        } else if (model.find("whisper-large-v3") != std::string::npos) {
            const std::string alt = model.find("turbo") != std::string::npos
                                        ? "whisper-large-v3"
                                        : "whisper-large-v3-turbo";
            Log(L"Rate limited, trying %S", alt.c_str());
            t = TranscribeOnce(wav, alt, language, key, deadline, cancel, true);
        }
    }
    return t;
}

// A provider's models and address as the user set them (Groq's are
// chatModel and sttModel), else its defaults.
Config::ProviderModels ModelsOf(const Config& c, std::string_view id) {
    if (id == "groq") {
        return {c.chatModel, c.sttModel, ""};
    }
    const ProviderSpec* spec = FindProvider(id);
    Config::ProviderModels models{spec ? spec->model : "", spec ? spec->sttModel : "", ""};
    for (const auto& [name, set] : c.providers) {
        if (name == id) {
            if (!Trim(Utf8ToWide(set.model)).empty()) {
                models.model = set.model;
            }
            if (!Trim(Utf8ToWide(set.sttModel)).empty()) {
                models.sttModel = set.sttModel;
            }
            models.baseUrl = set.baseUrl;
        }
    }
    return models;
}

// A provider ready to be called.
struct ProviderUse {
    std::string id;
    std::string key;
    std::string model;
    std::string base;
};

// The providers to try, in the user's order: the ones with a key (and, for
// the OpenAI-compatible one, an https address) and a model for the job.
std::vector<ProviderUse> UsableProviders(const Config& c, bool speech) {
    std::vector<ProviderUse> usable;
    for (const std::string& id : speech ? c.sttOrder : c.llmOrder) {
        const Config::ProviderModels models = ModelsOf(c, id);
        const std::string& model = speech ? models.sttModel : models.model;
        if (Trim(Utf8ToWide(model)).empty() ||
            (id == "custom" && !models.baseUrl.starts_with("https://"))) {
            continue;
        }
        const std::vector<std::string> keys = SplitKeys(LoadApiKey(id));
        // (The OpenAI-compatible server may need no key.)
        if (keys.empty() && id == "custom") {
            usable.push_back({id, "", model, models.baseUrl});
        }
        // Each key is a try of its own.
        for (const std::string& key : keys) {
            usable.push_back({id, key, model, models.baseUrl});
        }
    }
    return usable;
}

// The first provider that would be called ("Groq"), for the bar.
std::wstring FirstProviderName(const Config& c, bool speech) {
    const std::vector<ProviderUse> usable = UsableProviders(c, speech);
    return usable.empty() ? std::wstring() : ProviderName(usable.front().id);
}

// "Groq · whisper-large-v3", for the card and the history.
std::wstring ProviderLabel(const ProviderUse& use) {
    return ProviderName(use.id) + L" · " + Utf8ToWide(use.model);
}

// Each speech provider in turn until one transcribes (FlowVoice's
// failover). `used`: the one that answered, or the first one's error.
Transcript TranscribeAny(const std::string& wav,
                         const std::wstring& language,
                         const Config& c,
                         ULONGLONG deadline,
                         HttpCancel* cancel,
                         std::wstring* used) {
    Transcript first;
    bool failed = false;
    for (const ProviderUse& p : UsableProviders(c, true)) {
        const Transcript t =
            p.id == "groq"
                ? TranscribeGroq(wav, language, p.key, deadline, cancel)
                : TranscribeOnce(wav, p.model, language, p.key, deadline, cancel, false, p.id,
                                 p.base);
        if (t.ok) {
            *used = ProviderLabel(p);
            return t;
        }
        Log(L"%s: %s (%s)", ProviderName(p.id).c_str(), t.error.message.c_str(),
               t.error.detail.c_str());
        if (!failed) {
            first = t;
            *used = ProviderName(p.id);
            failed = true;
        }
        // Canceled or out of time: no point in the next one.
        if (t.error.detail == L"WinHTTP error " + std::to_wstring(ERROR_WINHTTP_OPERATION_CANCELLED) ||
            !TimeLeft(deadline)) {
            break;
        }
    }
    if (!failed) {
        first.error.message = T(L"no speech provider set up", L"nenhum provedor de voz configurado");
    }
    return first;
}

// Each text provider in turn until one answers. Groq's retired models are
// healed on the way. `used`: who answered, or the first one's name.
ChatReply ChatAny(const std::string& system,
                  const std::string& user,
                  unsigned maxTokens,
                  const Config& c,
                  ULONGLONG deadline,
                  HttpCancel* cancel,
                  std::wstring* used) {
    ChatReply first;
    bool failed = false;
    for (const ProviderUse& p : UsableProviders(c, false)) {
        std::string model = p.model;
        ChatReply r = ProviderChat(p.id, p.base, model, system, user, maxTokens, p.key, deadline,
                                   cancel);
        if (!r.ok && r.error.modelGone && p.id == "groq") {
            if (auto healed = HealModel(ModelKind::Chat, model, p.key, cancel)) {
                model = *healed;
                r = ProviderChat(p.id, p.base, model, system, user, maxTokens, p.key, deadline,
                                 cancel);
            }
        }
        if (r.ok) {
            *used = ProviderName(p.id);
            return r;
        }
        Log(L"%s: %s (%s)", ProviderName(p.id).c_str(), r.error.message.c_str(),
               r.error.detail.c_str());
        if (!failed) {
            first = r;
            *used = ProviderName(p.id);
            failed = true;
        }
        if (r.error.detail == L"WinHTTP error " + std::to_wstring(ERROR_WINHTTP_OPERATION_CANCELLED) ||
            !TimeLeft(deadline)) {
            break;
        }
    }
    if (!failed) {
        first.error.message = T(L"no AI provider set up", L"nenhum provedor de IA configurado");
    }
    return first;
}

struct Refined {
    std::wstring text;
    // "Groq" when the AI rewrote the text.
    std::wstring provider;
    std::wstring warning;
};

// The style (and translation) applied to a transcript. `language`: the
// language spoken (the one Whisper heard, else the setting: "auto" or a
// code). `written`: text the user typed, not speech (no filler removal:
// "tipo" can be meant there).
Refined Refine(const std::wstring& raw,
               const StyleView& style,
               const std::string& target,
               const std::wstring& appName,
               const Config& config,
               const std::wstring& language,
               ULONGLONG deadline,
               HttpCancel* cancel,
               bool written = false) {
    const std::wstring cleaned = config.removeFillers && !written
                                     ? RemoveFillers(raw, language)
                                     : raw;
    std::string system;
    const std::string spoken = language == L"auto" ? std::string() : WideToUtf8(language);
    if (style.kind == StyleKind::Llm) {
        system = SystemPrompt(std::string_view(style.id) == "prompt"
                                  ? PromptStyleText(config.promptStrength)
                                  : std::string(style.prompt),
                              target, config.dictionary, WideToUtf8(appName), spoken,
                              config.workDictionary);
    } else if (!target.empty()) {
        system = TranslationPrompt(target);
    }
    const std::wstring source = style.kind == StyleKind::Verbatim ? raw : cleaned;
    Refined result;
    result.text = source;
    if (!HasWords(source)) {
        return result;
    }
    if (!system.empty()) {
        const std::string source8 = WideToUtf8(source);
        const std::string user = "<transcricao>\n" + source8 + "\n</transcricao>";
        const unsigned maxTokens =
            (unsigned)std::clamp<size_t>(source8.size() + 1024, 1024, 8192);
        std::wstring used;
        const ChatReply r = ChatAny(system, user, maxTokens, config, deadline, cancel, &used);
        if (r.ok) {
            const std::wstring out = CleanLlmOutput(r.text);
            if (!out.empty() && !IsPromptRefusal(out)) {
                result.text = out;
                result.provider = used;
            }
        } else {
            Log(L"Rewrite failed: %s (%s)", r.error.message.c_str(),
                   r.error.detail.c_str());
            result.warning =
                T(L"No AI rewrite (", L"Sem refinamento por IA (") +
                r.error.message +
                T(L"): the text was delivered cleaned, without AI.",
                  L"): texto entregue limpo, sem IA.");
        }
    }
    if (style.kind == StyleKind::Raw) {
        result.text = RawStyle(result.text);
    }
    return result;
}

