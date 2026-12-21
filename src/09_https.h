// 09_https.h: requisições HTTPS e erros dos provedores
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// HTTPS

// Lets another thread abort a request in progress: the request is
// asynchronous, and closing its handle is WinHTTP's way to cancel it. The
// worker calls WinHTTP on the handle only under `lock`, while it's still
// `request`, so it never uses a closed one.
struct HttpCancel {
    SRWLOCK lock = SRWLOCK_INIT;
    HINTERNET request = nullptr;
    bool canceled = false;
};

void CancelHttp(HttpCancel* cancel) {
    AcquireSRWLockExclusive(&cancel->lock);
    cancel->canceled = true;
    if (cancel->request) {
        WinHttpCloseHandle(std::exchange(cancel->request, nullptr));
    }
    ReleaseSRWLockExclusive(&cancel->lock);
}

// "2m59.56s", "7.66s", "1h2m3s", "120ms", "0.5" → seconds; -1 if it isn't
// one.
float ParseDuration(std::wstring_view text) {
    const std::wstring t = Trim(text);
    if (t.empty()) {
        return -1;
    }
    wchar_t* end = nullptr;
    const float plain = wcstof(t.c_str(), &end);
    if (end != t.c_str() && !*end) {
        return plain;
    }
    float total = 0;
    std::wstring number;
    for (size_t i = 0; i < t.size(); i++) {
        const wchar_t c = t[i];
        if ((c >= L'0' && c <= L'9') || c == L'.') {
            number.push_back(c);
            continue;
        }
        if (number.empty()) {
            return -1;
        }
        const float value = wcstof(number.c_str(), nullptr);
        number.clear();
        float unit;
        if (c == L'h') {
            unit = 3600;
        } else if (c == L'm' && i + 1 < t.size() && t[i + 1] == L's') {
            unit = 0.001f;
            i++;
        } else if (c == L'm') {
            unit = 60;
        } else if (c == L's') {
            unit = 1;
        } else {
            return -1;
        }
        total += value * unit;
    }
    return number.empty() ? total : -1;
}

// What Groq says is left of its limits with an answer (x-ratelimit-*: the
// "requests" ones are per day, the "audio-seconds" ones per hour). -1 when
// absent.
struct RateInfo {
    float limitRequests = -1;
    float remainingRequests = -1;
    float resetRequests = -1;
    float limitAudio = -1;
    float remainingAudio = -1;
    float resetAudio = -1;
};

struct HttpResult {
    // A whole answer arrived (any status); otherwise `error` says why.
    bool done = false;
    DWORD error = 0;
    DWORD status = 0;
    std::string body;
    std::wstring retryAfter;
    RateInfo rate;
};

// One request's progress, from WinHTTP's callback (its threads) to the
// worker waiting for each step.
struct HttpCall {
    // Each step done (sent, headers, a read), or failed.
    HANDLE step = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    // The request handle is gone: no callback comes after it.
    HANDLE closed = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    std::atomic<DWORD> error = 0;
    std::atomic<DWORD> read = 0;

    ~HttpCall() {
        CloseHandle(step);
        CloseHandle(closed);
    }
};

void CALLBACK HttpCallback(HINTERNET, DWORD_PTR context, DWORD status, LPVOID info, DWORD length) {
    auto* call = (HttpCall*)context;
    if (!call) {
        return;
    }
    switch (status) {
        case WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE:
        case WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE:
            SetEvent(call->step);
            break;
        case WINHTTP_CALLBACK_STATUS_READ_COMPLETE:
            call->read = length;
            SetEvent(call->step);
            break;
        case WINHTTP_CALLBACK_STATUS_REQUEST_ERROR: {
            const DWORD error = ((WINHTTP_ASYNC_RESULT*)info)->dwError;
            call->error = error ? error : ERROR_WINHTTP_INTERNAL_ERROR;
            SetEvent(call->step);
            break;
        }
        case WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING:
            SetEvent(call->closed);
            break;
    }
}

HttpResult HttpsRequest(PCWSTR method,
                        const std::wstring& url,
                        const std::wstring& headers,
                        const std::string& body,
                        DWORD timeoutMs,
                        HttpCancel* cancel) {
    constexpr size_t kMaxAnswer = 4 * 1024 * 1024;
    HttpResult result;
    URL_COMPONENTS parts{sizeof(parts)};
    parts.dwHostNameLength = (DWORD)-1;
    parts.dwUrlPathLength = (DWORD)-1;
    parts.dwExtraInfoLength = (DWORD)-1;
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &parts) ||
        parts.nScheme != INTERNET_SCHEME_HTTPS || !parts.lpszHostName) {
        result.error = ERROR_WINHTTP_INVALID_URL;
        return result;
    }
    const std::wstring host(parts.lpszHostName, parts.dwHostNameLength);
    const std::wstring path =
        parts.lpszUrlPath
            ? std::wstring(parts.lpszUrlPath,
                           parts.dwUrlPathLength + parts.dwExtraInfoLength)
            : std::wstring(L"/");
    HttpCall call;
    // (Lives until WinHTTP has let go of the request, waited for below.)
    char buffer[16 * 1024];
    HINTERNET session =
        call.step && call.closed
            ? WinHttpOpen(L"AIVoiceTyping", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                          WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, WINHTTP_FLAG_ASYNC)
            : nullptr;
    HINTERNET connection =
        session ? WinHttpConnect(session, host.c_str(), parts.nPort, 0)
                : nullptr;
    HINTERNET request =
        connection
            ? WinHttpOpenRequest(connection, method, path.c_str(), nullptr,
                                 WINHTTP_NO_REFERER,
                                 WINHTTP_DEFAULT_ACCEPT_TYPES,
                                 WINHTTP_FLAG_SECURE)
            : nullptr;
    DWORD_PTR context = (DWORD_PTR)&call;
    if (request &&
        (WinHttpSetStatusCallback(request, HttpCallback,
                                  WINHTTP_CALLBACK_FLAG_ALL_COMPLETIONS |
                                      WINHTTP_CALLBACK_FLAG_HANDLES,
                                  0) == WINHTTP_INVALID_STATUS_CALLBACK ||
         !WinHttpSetOption(request, WINHTTP_OPTION_CONTEXT_VALUE, &context, sizeof(context)))) {
        result.error = GetLastError();
        WinHttpSetStatusCallback(request, nullptr, 0, 0);
        WinHttpCloseHandle(std::exchange(request, nullptr));
    } else if (!request) {
        result.error = GetLastError();
    }
    // Canceled before it started: closed here, never sent.
    bool registered = false;
    if (request && cancel) {
        AcquireSRWLockExclusive(&cancel->lock);
        if (!cancel->canceled) {
            cancel->request = request;
            registered = true;
        }
        ReleaseSRWLockExclusive(&cancel->lock);
    }
    // A WinHTTP call on the request, unless it was canceled (closed).
    auto live = [&](auto&& fn) {
        if (!cancel) {
            return (bool)fn();
        }
        AcquireSRWLockShared(&cancel->lock);
        const bool ok = cancel->request == request && fn();
        ReleaseSRWLockShared(&cancel->lock);
        return ok;
    };
    // The step just started, done (false: failed, canceled or stuck).
    const DWORD stepMs = timeoutMs + 15000;
    bool stuck = false;
    auto wait = [&] {
        const HANDLE events[] = {call.step, call.closed};
        const DWORD waited = WaitForMultipleObjects(2, events, FALSE, stepMs);
        stuck = waited == WAIT_TIMEOUT;
        return waited == WAIT_OBJECT_0 && !call.error;
    };
    if (request) {
        const int connectMs = (int)std::min<DWORD>(timeoutMs, 10000);
        WinHttpSetTimeouts(request, connectMs, connectMs, (int)timeoutMs,
                           (int)timeoutMs);
        DWORD statusSize = sizeof(result.status);
        if (live([&] {
                return WinHttpSendRequest(request, headers.c_str(), (DWORD)-1L,
                                          (LPVOID)body.data(), (DWORD)body.size(),
                                          (DWORD)body.size(), 0);
            }) &&
            wait() && live([&] { return WinHttpReceiveResponse(request, nullptr); }) &&
            wait() &&
            live([&] {
                return WinHttpQueryHeaders(
                    request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                    WINHTTP_HEADER_NAME_BY_INDEX, &result.status, &statusSize,
                    WINHTTP_NO_HEADER_INDEX);
            })) {
            WCHAR retryAfter[64];
            DWORD retryAfterSize = sizeof(retryAfter);
            if (live([&] {
                    return WinHttpQueryHeaders(request, WINHTTP_QUERY_RETRY_AFTER,
                                               WINHTTP_HEADER_NAME_BY_INDEX, retryAfter,
                                               &retryAfterSize, WINHTTP_NO_HEADER_INDEX);
                })) {
                result.retryAfter = retryAfter;
            }
            auto header = [&](PCWSTR name, bool duration) {
                WCHAR value[64];
                DWORD size = sizeof(value);
                if (!live([&] {
                        return WinHttpQueryHeaders(request, WINHTTP_QUERY_CUSTOM, name, value,
                                                   &size, WINHTTP_NO_HEADER_INDEX);
                    })) {
                    return -1.0f;
                }
                if (duration) {
                    return ParseDuration(value);
                }
                wchar_t* end = nullptr;
                const float number = wcstof(value, &end);
                return end != value ? number : -1.0f;
            };
            RateInfo& rate = result.rate;
            rate.limitRequests = header(L"x-ratelimit-limit-requests", false);
            rate.remainingRequests = header(L"x-ratelimit-remaining-requests", false);
            rate.resetRequests = header(L"x-ratelimit-reset-requests", true);
            rate.limitAudio = header(L"x-ratelimit-limit-audio-seconds", false);
            rate.remainingAudio = header(L"x-ratelimit-remaining-audio-seconds", false);
            rate.resetAudio = header(L"x-ratelimit-reset-audio-seconds", true);
            // Whole, or nothing: a connection dropped halfway isn't taken
            // for the end of the answer.
            for (;;) {
                if (!live([&] { return WinHttpReadData(request, buffer, sizeof(buffer), nullptr); }) ||
                    !wait()) {
                    break;
                }
                const DWORD read = call.read;
                if (read == 0) {
                    result.done = true;
                    break;
                }
                if (result.body.size() + read > kMaxAnswer) {
                    result.error = ERROR_INSUFFICIENT_BUFFER;
                    break;
                }
                result.body.append(buffer, read);
            }
        }
        if (!result.done && !result.error) {
            result.error = call.error  ? call.error.load()
                           : stuck     ? (DWORD)ERROR_WINHTTP_TIMEOUT
                                       : GetLastError();
        }
        // (Unless canceled meanwhile: closed there already.)
        bool mine = true;
        if (cancel) {
            AcquireSRWLockExclusive(&cancel->lock);
            if (cancel->request == request) {
                cancel->request = nullptr;
            } else {
                mine = !registered;
                result.done = false;
                result.error = ERROR_WINHTTP_OPERATION_CANCELLED;
            }
            ReleaseSRWLockExclusive(&cancel->lock);
        }
        if (mine) {
            WinHttpCloseHandle(request);
        }
        // WinHTTP is done with `call` and the buffer only once it says so.
        WaitForSingleObject(call.closed, INFINITE);
    }
    if (connection) {
        WinHttpCloseHandle(connection);
    }
    if (session) {
        WinHttpCloseHandle(session);
    }
    if (cancel && !result.done) {
        AcquireSRWLockShared(&cancel->lock);
        if (cancel->canceled) {
            result.error = ERROR_WINHTTP_OPERATION_CANCELLED;
        }
        ReleaseSRWLockShared(&cancel->lock);
    }
    if (!result.done && !result.error) {
        result.error = ERROR_WINHTTP_INTERNAL_ERROR;
    }
    return result;
}

// multipart/form-data body for file uploads.
class Multipart {
   public:
    explicit Multipart(std::string boundary) : m_boundary(std::move(boundary)) {}

    void Field(std::string_view name, std::string_view value) {
        Header(name);
        m_body.append("\r\n\r\n").append(value).append("\r\n");
    }

    void File(std::string_view name,
              std::string_view fileName,
              std::string_view contentType,
              std::string_view data) {
        Header(name);
        m_body.append("; filename=\"")
            .append(fileName)
            .append("\"\r\nContent-Type: ")
            .append(contentType)
            .append("\r\n\r\n")
            .append(data)
            .append("\r\n");
    }

    std::string Finish() const {
        return m_body + "--" + m_boundary + "--\r\n";
    }

    std::wstring ContentTypeHeader() const {
        return L"Content-Type: multipart/form-data; boundary=" +
               Utf8ToWide(m_boundary) + L"\r\n";
    }

   private:
    void Header(std::string_view name) {
        m_body.append("--")
            .append(m_boundary)
            .append("\r\nContent-Disposition: form-data; name=\"")
            .append(name)
            .append("\"");
    }

    std::string m_boundary;
    std::string m_body;
};

std::string NewBoundary() {
    char boundary[64];
    snprintf(boundary, sizeof(boundary), "----AIVoiceTyping%08lx%08lx",
             GetCurrentThreadId(), (unsigned long)GetTickCount64());
    return boundary;
}

////////////////////////////////////////////////////////////////////////////////
// Provider errors

struct ProviderError {
    std::wstring message;
    // HTTP status and the provider's own words (for the log).
    std::wstring detail;
    int status = 0;
    // Worth trying another key (auth, limits).
    bool keyProblem = false;
    // The key itself was refused: the key window opens.
    bool badKey = false;
    // The model id was retired or is unknown.
    bool modelGone = false;
    // Seconds the provider asked to wait (429), or -1.
    float retryAfter = -1;
};

// True when the error says the model id itself is gone (retired, renamed,
// unknown). Not for a parameter the model doesn't take ("temperature is not
// supported with this model"): that one isn't fixed by another model.
bool ModelGone(int status, std::string_view lowerMessage) {
    static constexpr const char* kGone[] = {
        "not found",           "does not exist",       "decommissioned",
        "invalid model",       "unknown model",        "unsupported model",
        "not a valid model",   "no longer supported",  "no longer available",
        "retired",             "model_not_found",
    };
    if (lowerMessage.find("model_not_found") != std::string_view::npos ||
        lowerMessage.find("no endpoints found") != std::string_view::npos) {
        return true;
    }
    switch (status) {
        case 404:
            return true;
        case 400:
        case 403:
        case 422:
            return lowerMessage.find("model") != std::string_view::npos &&
                   std::any_of(std::begin(kGone), std::end(kGone),
                               [&](const char* word) {
                                   return lowerMessage.find(word) !=
                                          std::string_view::npos;
                               });
    }
    return false;
}

// Seconds to wait from an answer's body: Gemini's "retryDelay": "21s",
// "Please retry in 21.4s", Groq's "try again in 1m2.5s". -1 when absent.
float RetryFromBody(std::string_view body) {
    const std::string lower = AsciiLower(body);
    for (const char* marker : {"\"retrydelay\": \"", "retry in ", "try again in "}) {
        const size_t at = lower.find(marker);
        if (at == std::string::npos) {
            continue;
        }
        const char* p = lower.c_str() + at + strlen(marker);
        char* end = nullptr;
        const float value = strtof(p, &end);
        if (end == p) {
            continue;
        }
        if (end[0] == 'm' && end[1] == 's') {
            return value / 1000;
        }
        if (end[0] == 'm') {
            const char* secondsText = end + 1;
            char* secondsEnd = nullptr;
            const float seconds = strtof(secondsText, &secondsEnd);
            return value * 60 + (secondsEnd == secondsText ? 0 : seconds);
        }
        return value;
    }
    return -1;
}

ProviderError FriendlyError(int status,
                            std::string_view body,
                            std::wstring_view retryAfterHeader) {
    Json json;
    std::string apiMessage;
    if (ParseJson(body, &json)) {
        const Json* candidates[] = {
            json.Get("error") ? json.Get("error")->Get("message") : nullptr,
            json.At(0) && json.At(0)->Get("error")
                ? json.At(0)->Get("error")->Get("message")
                : nullptr,
            json.Get("message"),
            json.Get("detail"),
        };
        for (const Json* candidate : candidates) {
            if (candidate && candidate->String()) {
                apiMessage = *candidate->String();
                break;
            }
        }
    }
    if (apiMessage.empty()) {
        apiMessage = std::string(body.substr(0, 300));
    }
    const std::string lower = AsciiLower(apiMessage);
    auto has = [&](const char* word) {
        return lower.find(word) != std::string::npos;
    };
    ProviderError e;
    e.status = status;
    e.detail = L"HTTP " + std::to_wstring(status) + L": " + Utf8ToWide(apiMessage);
    if (status == 401 || status == 403) {
        e.message = T(L"invalid, expired or unauthorized key",
                      L"chave inválida, expirada ou sem permissão");
        e.keyProblem = e.badKey = true;
    } else if (status == 429 && (has("credit") || has("billing") || has("quota"))) {
        e.message = T(L"no credits, or the quota is used up on this account",
                      L"sem créditos ou cota esgotada nesta conta");
        e.keyProblem = true;
    } else if (status == 429) {
        e.message = T(L"usage limit reached (try again in a moment)",
                      L"limite de uso atingido (tente de novo em instantes)");
        e.keyProblem = true;
    } else if (status == 402) {
        e.message = T(L"no credits on the account", L"sem créditos na conta");
        e.keyProblem = true;
    } else if (status == 404) {
        e.message = T(L"model not found", L"modelo não encontrado");
    } else if (status == 400 && (has("api key") || has("api_key"))) {
        e.message = T(L"invalid key", L"chave inválida");
        e.keyProblem = e.badKey = true;
    } else if (status == 400 && has("model")) {
        e.message = T(L"model refused: ", L"modelo recusado: ") +
                    Utf8ToWide(apiMessage);
    } else if (status == 413) {
        e.message = T(L"the audio is too long for this provider",
                      L"áudio grande demais para este provedor");
    } else if (status >= 500 && status <= 599) {
        e.message = T(L"the service is unstable right now",
                      L"o serviço está instável agora");
    } else {
        e.message = Utf8ToWide(apiMessage);
    }
    if (ModelGone(status, lower)) {
        e.message = T(L"model discontinued or unavailable",
                      L"modelo descontinuado ou indisponível");
        e.modelGone = true;
        e.keyProblem = false;
    }
    if (status == 429) {
        if (!retryAfterHeader.empty()) {
            const std::wstring text(retryAfterHeader);
            wchar_t* end = nullptr;
            const float seconds = wcstof(text.c_str(), &end);
            if (end != text.c_str()) {
                e.retryAfter = seconds;
            }
        }
        if (e.retryAfter < 0) {
            e.retryAfter = RetryFromBody(body);
        }
    }
    return e;
}

ProviderError NetError(DWORD error) {
    ProviderError e;
    e.detail = L"WinHTTP error " + std::to_wstring(error);
    switch (error) {
        case ERROR_WINHTTP_TIMEOUT:
            e.message = T(L"timed out", L"tempo esgotado");
            break;
        case ERROR_WINHTTP_NAME_NOT_RESOLVED:
        case ERROR_WINHTTP_CANNOT_CONNECT:
        case ERROR_WINHTTP_CONNECTION_ERROR:
            e.message = T(L"no internet connection",
                          L"sem conexão com a internet");
            break;
        case ERROR_WINHTTP_OPERATION_CANCELLED:
            e.message = T(L"canceled", L"cancelado");
            break;
        default:
            e.message = T(L"network failure", L"falha de rede");
    }
    return e;
}

