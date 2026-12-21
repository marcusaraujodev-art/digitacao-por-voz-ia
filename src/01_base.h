// 01_base.h: includes, constantes, log, texto e JSON
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

#include <audioclient.h>
#include <commctrl.h>
#include <d2d1.h>
#include <d2d1_3.h>
#include <dpapi.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <mmdeviceapi.h>
#include <mmsystem.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shobjidl.h>
#include <windowsx.h>
#include <winhttp.h>
#include <wrl/client.h>
#include <dispatcherqueue.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <deque>
#include <memory>
#include <mutex>
#include <optional>
#include <regex>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using Microsoft::WRL::ComPtr;

////////////////////////////////////////////////////////////////////////////////
// Constants

constexpr int kSampleRate = 16000;
// A recording stops by itself here: the providers take about 25 MB per file
// (13 minutes of it), and a toggle left on mustn't fill the memory.
constexpr int kMaxRecordingSeconds = 12 * 60;
// A press shorter than this (a double press, a push-to-talk blip) isn't a
// dictation: it's dropped without an error.
constexpr ULONGLONG kTapMs = 250;
// Upper bound for a dictation's processing: past it the user gets an error
// instead of a bar stuck on "Transcribing".
constexpr ULONGLONG kProcessDeadlineMs = 75000;


// Messages to the mod's windows (all on the UI thread).
constexpr UINT WM_APP_OVERLAY = WM_APP + 1;
constexpr UINT WM_APP_KEY_WINDOW = WM_APP + 2;
constexpr UINT WM_APP_RELOAD = WM_APP + 3;
constexpr UINT WM_APP_QUIT = WM_APP + 4;
constexpr UINT WM_APP_PREVIEW = WM_APP + 5;
constexpr UINT WM_APP_TRAY = WM_APP + 6;
constexpr UINT WM_APP_HISTORY = WM_APP + 7;
constexpr UINT WM_APP_TEST = WM_APP + 8;
constexpr UINT WM_APP_EDIT_ENTER = WM_APP + 9;
constexpr UINT WM_APP_HOTKEYS_OFF = WM_APP + 10;
// Abrir as configurações (o .exe aberto de novo com o app já rodando).
constexpr UINT WM_APP_OPEN_SETTINGS = WM_APP + 11;

// Created by the UI thread. The overlay is also the clipboard owner.
std::atomic<HWND> g_overlayWnd;
std::atomic<HWND> g_settingsWnd;

////////////////////////////////////////////////////////////////////////////////
// The log

// As últimas linhas, guardadas na memória para o relatório de problema (o
// arquivo log.txt tem todas). Nada do que é ditado vai para o log.
SRWLOCK g_logLock = SRWLOCK_INIT;
std::deque<std::wstring> g_logLines;
constexpr size_t kLogLines = 200;

// PlatformLog, and a copy with the time for the report.
void Log(PCWSTR format, ...) {
    WCHAR line[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(line, _TRUNCATE, format, args);
    va_end(args);
    PlatformLog(L"%s", line);
    SYSTEMTIME now;
    GetLocalTime(&now);
    WCHAR stamp[16];
    swprintf_s(stamp, L"%02u:%02u:%02u ", now.wHour, now.wMinute, now.wSecond);
    AcquireSRWLockExclusive(&g_logLock);
    g_logLines.push_back(stamp + std::wstring(line));
    if (g_logLines.size() > kLogLines) {
        g_logLines.pop_front();
    }
    ReleaseSRWLockExclusive(&g_logLock);
}

////////////////////////////////////////////////////////////////////////////////
// Text helpers

// The interface's languages (the most spoken ones), English and Portuguese
// in the code, the others in the table at the end. Chosen in the settings,
// or Windows' display language; g_uiLanguage is the place in this list.
constexpr const char* kUiLanguages[] = {"en", "es", "pt", "fr", "de",
                                        "ja", "zh", "ru", "hi", "bn"};
constexpr int kUiEnglish = 0;
constexpr int kUiPortuguese = 2;
static_assert(std::string_view(kUiLanguages[kUiEnglish]) == "en" &&
              std::string_view(kUiLanguages[kUiPortuguese]) == "pt");
std::atomic<int> g_uiLanguage;

struct UiText;
const UiText* FindUiText(std::wstring_view english, std::wstring_view portuguese);
PCWSTR UiTextIn(const UiText* text, int language);

PCWSTR T(PCWSTR english, PCWSTR portuguese) {
    const int language = g_uiLanguage;
    if (language == kUiEnglish) {
        return english;
    }
    if (language == kUiPortuguese) {
        return portuguese;
    }
    if (const UiText* text = FindUiText(english, portuguese)) {
        if (PCWSTR translated = UiTextIn(text, language)) {
            return translated;
        }
    }
    return english;
}

// A translated text with its %s or %d filled in (each language puts them
// where its grammar wants).
std::wstring Printf(PCWSTR format, ...) {
    WCHAR text[1024];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(text, _TRUNCATE, format, args);
    va_end(args);
    return text;
}

std::wstring Utf8ToWide(std::string_view text) {
    if (text.empty()) {
        return {};
    }
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(),
                                           (int)text.size(), nullptr, 0);
    std::wstring result(length, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(),
                        result.data(), length);
    return result;
}

std::string WideToUtf8(std::wstring_view text) {
    if (text.empty()) {
        return {};
    }
    const int length = WideCharToMultiByte(
        CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string result(length, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(),
                        result.data(), length, nullptr, nullptr);
    return result;
}

std::string AsciiLower(std::string_view text) {
    std::string result(text);
    for (char& c : result) {
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
    }
    return result;
}

std::wstring Lower(std::wstring_view text) {
    std::wstring result(text);
    if (!result.empty()) {
        CharLowerBuffW(result.data(), (DWORD)result.size());
    }
    return result;
}

std::wstring CapitalizeFirst(std::wstring text) {
    if (!text.empty()) {
        CharUpperBuffW(text.data(), 1);
    }
    return text;
}

bool IsSpace(wchar_t c) {
    return c == L' ' || c == L'\t' || c == L'\n' || c == L'\r' ||
           c == L'\f' || c == L'\v' || c == 0xA0 || c == 0x3000 ||
           (c >= 0x2000 && c <= 0x200A);
}

std::wstring Trim(std::wstring_view text) {
    size_t start = 0;
    size_t end = text.size();
    while (start < end && IsSpace(text[start])) {
        start++;
    }
    while (end > start && IsSpace(text[end - 1])) {
        end--;
    }
    return std::wstring(text.substr(start, end - start));
}

bool HasWords(std::wstring_view text) {
    return std::any_of(text.begin(), text.end(),
                       [](wchar_t c) { return IsCharAlphaNumericW(c); });
}

// Whisper's transcripts have odd spacing around the bits taken out: commas
// before other punctuation, spaces before punctuation, double spaces, junk
// at the start ("." alone, ","), padded lines. A dot glued to a word
// (".NET", ".env") is kept.
std::wstring Tidy(std::wstring_view input) {
    auto isPunct = [](wchar_t c) {
        return c == L',' || c == L'.' || c == L';' || c == L':' || c == L'!' ||
               c == L'?';
    };
    // Punctuation on its own at `j`, not the start of a word like ".NET".
    auto loosePunct = [&](std::wstring_view text, size_t j) {
        return j < text.size() && isPunct(text[j]) &&
               !(j + 1 < text.size() && IsCharAlphaNumericW(text[j + 1]));
    };
    std::wstring a;
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == L',') {
            size_t j = i + 1;
            while (j < input.size() && IsSpace(input[j])) {
                j++;
            }
            if (loosePunct(input, j)) {
                i = j - 1;
                continue;
            }
        }
        a.push_back(input[i]);
    }
    std::wstring b;
    for (size_t i = 0; i < a.size(); i++) {
        if (IsSpace(a[i])) {
            size_t j = i;
            while (j < a.size() && IsSpace(a[j])) {
                j++;
            }
            if (loosePunct(a, j)) {
                i = j - 1;
                continue;
            }
        }
        b.push_back(a[i]);
    }
    std::wstring c;
    for (wchar_t ch : b) {
        const bool blank = ch == L' ' || ch == L'\t';
        if (blank && !c.empty() && (c.back() == L' ' || c.back() == L'\t')) {
            c.back() = L' ';
            continue;
        }
        c.push_back(ch);
    }
    size_t start = 0;
    while (start < c.size()) {
        const wchar_t ch = c[start];
        if (IsSpace(ch) || ch == L',' || ch == L';' || ch == L':' ||
            ch == 0x2026 || ch == L'-') {
            start++;
            continue;
        }
        if (ch == L'.') {
            size_t j = start;
            while (j < c.size() && c[j] == L'.') {
                j++;
            }
            if (j == c.size() || IsSpace(c[j])) {
                start = j;
                continue;
            }
        }
        break;
    }
    std::wstring result;
    size_t lineStart = start;
    while (lineStart <= c.size()) {
        size_t lineEnd = c.find(L'\n', lineStart);
        if (lineEnd == std::wstring::npos) {
            lineEnd = c.size();
        }
        if (lineStart > start) {
            result.push_back(L'\n');
        }
        result += Trim(std::wstring_view(c).substr(lineStart,
                                                    lineEnd - lineStart));
        lineStart = lineEnd + 1;
    }
    return Trim(result);
}

// Takes out the non-speech notes Whisper adds: [Música], (risos),
// [BLANK_AUDIO], *suspiro*, (Musik), (rires).
std::wstring StripAnnotations(std::wstring_view text) {
    static constexpr PCWSTR kNoiseWords[] = {
        L"risos",    L"música",    L"music",     L"aplausos",  L"applause",
        L"silêncio", L"silence",   L"inaudível", L"inaudible", L"musik",
        L"musique",  L"musica",    L"risas",     L"rires",     L"lachen",
        L"applaus",  L"silencio",  L"silenzio",  L"музыка",    L"音楽",
        L"音乐",     L"음악",
    };
    std::wstring result;
    for (size_t i = 0; i < text.size(); i++) {
        const wchar_t c = text[i];
        if (c == L'[') {
            const size_t close = text.find(L']', i + 1);
            if (close != std::wstring_view::npos) {
                result.push_back(L' ');
                i = close;
                continue;
            }
        } else if (c == L'(') {
            const size_t close = text.find(L')', i + 1);
            if (close != std::wstring_view::npos) {
                const std::wstring inside =
                    Lower(text.substr(i + 1, close - i - 1));
                if (std::any_of(std::begin(kNoiseWords), std::end(kNoiseWords),
                                [&](PCWSTR word) {
                                    return inside.find(word) !=
                                           std::wstring::npos;
                                })) {
                    result.push_back(L' ');
                    i = close;
                    continue;
                }
            }
        } else if (c == L'*') {
            const size_t close = text.find(L'*', i + 1);
            if (close != std::wstring_view::npos && close > i + 1 &&
                close - i - 1 <= 30) {
                result.push_back(L' ');
                i = close;
                continue;
            }
        }
        result.push_back(c);
    }
    return Tidy(result);
}

// Lowercase, punctuation as spaces, single spaces.
std::wstring NormalizeForMatch(std::wstring_view text) {
    std::wstring lower = Lower(text);
    for (wchar_t& c : lower) {
        if ((c && wcschr(L".,!?\"':-", c)) || c == 0x2026) {
            c = L' ';
        }
    }
    std::wstring result;
    for (wchar_t c : lower) {
        if (IsSpace(c)) {
            if (!result.empty() && result.back() != L' ') {
                result.push_back(L' ');
            }
        } else {
            result.push_back(c);
        }
    }
    if (!result.empty() && result.back() == L' ') {
        result.pop_back();
    }
    return result;
}

// True when Whisper returned one of its classic "no speech" inventions.
// `voicedSeconds` is how much real voiced audio the recording had: with
// enough of it, short replies such as "Obrigado!" are trusted.
bool IsHallucinationVoiced(std::wstring_view text, float voicedSeconds) {
    static constexpr PCWSTR kPhrases[] = {
        L"legendas por",           L"legenda por",
        L"legendado por",          L"subtitles by",
        L"subs by",                L"obrigado por assistir",
        L"obrigada por assistir",  L"thank you for watching",
        L"thanks for watching",    L"transcrição por",
        L"transcricao por",        L"transcrição e legendas",
        L"transcricao e legendas", L"adriana zanotto",
        L"pedro negri",            L"inscreva-se no canal",
        // The same ghosts in other languages (subtitle credits from its
        // training videos).
        L"untertitel der amara.org-community",
        L"untertitel im auftrag des zdf",
        L"untertitelung im auftrag des zdf",
        L"danke fürs zuschauen",
        L"sous-titres réalisés par la communauté d'amara.org",
        L"sous-titres réalisés para la communauté d'amara.org",
        L"sous-titrage st' 501",
        L"merci d'avoir regardé",
        L"subtítulos realizados por la comunidad de amara.org",
        L"subtítulos por la comunidad de amara.org",
        L"gracias por ver el video",
        L"sottotitoli creati dalla comunità amara.org",
        L"sottotitoli e revisione a cura di",
        L"grazie per la visione",
        L"ondertiteling door de amara.org gemeenschap",
        L"bedankt voor het kijken",
        L"napisy stworzone przez społeczność amara.org",
        L"dziękuję za obejrzenie",
        L"редактор субтитров",
        L"субтитры сделал",
        L"субтитры создавал",
        L"продолжение следует",
        L"спасибо за просмотр",
        L"altyazı m.k.",
        L"ご視聴ありがとうございました",
        L"チャンネル登録をお願いします",
        L"字幕由amara.org社区提供",
        L"请不吝点赞 订阅 转发 打赏支持明镜与点点栏目",
        L"시청해주셔서 감사합니다",
    };
    // Single outputs Whisper invents on silence or noise.
    static constexpr PCWSTR kWords[] = {
        L"robert",  L"sonia",    L"sônia",     L"ruberti", L"ruberty",
        L"legendas", L"legenda", L"amara.org", L"silêncio",
    };
    // Also real short replies: only when there was barely any voice.
    static constexpr PCWSTR kShortReplies[] = {
        L"you",    L"bye",   L"obrigado", L"obrigada", L"assistir",
        L"tchau",  L"e aí",  L"thank you", L"gracias", L"merci",
        L"danke",  L"grazie", L"спасибо",
    };
    const std::wstring norm = NormalizeForMatch(text);
    if (norm.empty()) {
        return true;
    }
    auto same = [&](PCWSTR word) { return NormalizeForMatch(word) == norm; };
    if (std::any_of(std::begin(kWords), std::end(kWords), same)) {
        return true;
    }
    if (voicedSeconds < 1.2f &&
        std::any_of(std::begin(kShortReplies), std::end(kShortReplies),
                    same)) {
        return true;
    }
    // Phrases only count when they ARE the output ("Legendas por Fulano de
    // Tal"), not inside a real sentence ("preciso da transcrição por
    // e-mail").
    auto countWords = [](std::wstring_view s) {
        return (size_t)std::count(s.begin(), s.end(), L' ') + 1;
    };
    const size_t words = countWords(norm);
    return std::any_of(std::begin(kPhrases), std::end(kPhrases),
                       [&](PCWSTR phrase) {
                           const std::wstring p = NormalizeForMatch(phrase);
                           return norm.starts_with(p) &&
                                  words <= countWords(p) + 3;
                       });
}

// The text on one line, with single spaces.
std::wstring OneLine(std::wstring_view text) {
    std::wstring line;
    for (wchar_t c : text) {
        if (IsSpace(c)) {
            if (!line.empty() && line.back() != L' ') {
                line.push_back(L' ');
            }
        } else {
            line.push_back(c);
        }
    }
    return Trim(line);
}

// One line of at most `maxChars` characters, cut at a word when one is close.
std::wstring OneLinePreview(std::wstring_view text, size_t maxChars) {
    const std::wstring line = OneLine(text);
    if (line.size() <= maxChars) {
        return line;
    }
    std::wstring cut = line.substr(0, maxChars - 1);
    const size_t space = cut.rfind(L' ');
    if (space != std::wstring::npos && space > maxChars * 2 / 3) {
        cut.resize(space);
    }
    while (!cut.empty() && cut.back() && wcschr(L",.;: ", cut.back())) {
        cut.pop_back();
    }
    return cut + L"…";
}

////////////////////////////////////////////////////////////////////////////////
// JSON (just what the providers' answers need)

struct JsonMember;

struct Json {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool boolean = false;
    double number = 0;
    std::string text;
    std::vector<Json> items;
    std::vector<JsonMember> members;

    const Json* Get(std::string_view key) const;
    const Json* At(size_t index) const {
        return type == Type::Array && index < items.size() ? &items[index]
                                                           : nullptr;
    }
    const std::string* String() const {
        return type == Type::String ? &text : nullptr;
    }
};

struct JsonMember {
    std::string key;
    Json value;
};

const Json* Json::Get(std::string_view key) const {
    if (type != Type::Object) {
        return nullptr;
    }
    for (const JsonMember& member : members) {
        if (member.key == key) {
            return &member.value;
        }
    }
    return nullptr;
}

void AppendUtf8(std::string* out, unsigned codePoint) {
    if (codePoint < 0x80) {
        out->push_back((char)codePoint);
    } else if (codePoint < 0x800) {
        out->push_back((char)(0xC0 | (codePoint >> 6)));
        out->push_back((char)(0x80 | (codePoint & 0x3F)));
    } else if (codePoint < 0x10000) {
        out->push_back((char)(0xE0 | (codePoint >> 12)));
        out->push_back((char)(0x80 | ((codePoint >> 6) & 0x3F)));
        out->push_back((char)(0x80 | (codePoint & 0x3F)));
    } else {
        out->push_back((char)(0xF0 | (codePoint >> 18)));
        out->push_back((char)(0x80 | ((codePoint >> 12) & 0x3F)));
        out->push_back((char)(0x80 | ((codePoint >> 6) & 0x3F)));
        out->push_back((char)(0x80 | (codePoint & 0x3F)));
    }
}

class JsonParser {
   public:
    explicit JsonParser(std::string_view text)
        : m_p(text.data()), m_end(text.data() + text.size()) {}

    bool Parse(Json* out) {
        if (!Value(out, 0)) {
            return false;
        }
        SkipSpace();
        return m_p == m_end;
    }

   private:
    static constexpr int kMaxDepth = 64;

    void SkipSpace() {
        while (m_p < m_end &&
               (*m_p == ' ' || *m_p == '\t' || *m_p == '\n' || *m_p == '\r')) {
            m_p++;
        }
    }

    bool Literal(std::string_view word) {
        if ((size_t)(m_end - m_p) < word.size() ||
            std::string_view(m_p, word.size()) != word) {
            return false;
        }
        m_p += word.size();
        return true;
    }

    bool Value(Json* out, int depth) {
        if (depth > kMaxDepth) {
            return false;
        }
        SkipSpace();
        if (m_p >= m_end) {
            return false;
        }
        switch (*m_p) {
            case '{':
                return Object(out, depth);
            case '[':
                return Array(out, depth);
            case '"':
                out->type = Json::Type::String;
                return String(&out->text);
            case 't':
                out->type = Json::Type::Bool;
                out->boolean = true;
                return Literal("true");
            case 'f':
                out->type = Json::Type::Bool;
                return Literal("false");
            case 'n':
                return Literal("null");
            default:
                return Number(out);
        }
    }

    bool Number(Json* out) {
        const char* start = m_p;
        while (m_p < m_end && strchr("+-.eE0123456789", *m_p)) {
            m_p++;
        }
        if (m_p == start) {
            return false;
        }
        const std::string copy(start, m_p);
        char* end = nullptr;
        out->type = Json::Type::Number;
        out->number = strtod(copy.c_str(), &end);
        return end == copy.c_str() + copy.size();
    }

    bool Hex4(unsigned* value) {
        if (m_end - m_p < 4) {
            return false;
        }
        unsigned v = 0;
        for (int i = 0; i < 4; i++) {
            const char c = *m_p++;
            v <<= 4;
            if (c >= '0' && c <= '9') {
                v |= c - '0';
            } else if (c >= 'a' && c <= 'f') {
                v |= c - 'a' + 10;
            } else if (c >= 'A' && c <= 'F') {
                v |= c - 'A' + 10;
            } else {
                return false;
            }
        }
        *value = v;
        return true;
    }

    bool String(std::string* out) {
        m_p++;
        while (m_p < m_end) {
            const char c = *m_p++;
            if (c == '"') {
                return true;
            }
            if ((unsigned char)c < 0x20) {
                return false;
            }
            if (c != '\\') {
                out->push_back(c);
                continue;
            }
            if (m_p >= m_end) {
                return false;
            }
            switch (*m_p++) {
                case '"':
                    out->push_back('"');
                    break;
                case '\\':
                    out->push_back('\\');
                    break;
                case '/':
                    out->push_back('/');
                    break;
                case 'b':
                    out->push_back('\b');
                    break;
                case 'f':
                    out->push_back('\f');
                    break;
                case 'n':
                    out->push_back('\n');
                    break;
                case 'r':
                    out->push_back('\r');
                    break;
                case 't':
                    out->push_back('\t');
                    break;
                case 'u': {
                    unsigned cp;
                    if (!Hex4(&cp)) {
                        return false;
                    }
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        unsigned low;
                        if (m_end - m_p >= 6 && m_p[0] == '\\' &&
                            m_p[1] == 'u') {
                            m_p += 2;
                            if (!Hex4(&low)) {
                                return false;
                            }
                            cp = low >= 0xDC00 && low <= 0xDFFF
                                     ? 0x10000 + ((cp - 0xD800) << 10) +
                                           (low - 0xDC00)
                                     : 0xFFFD;
                        } else {
                            cp = 0xFFFD;
                        }
                    } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                        cp = 0xFFFD;
                    }
                    AppendUtf8(out, cp);
                    break;
                }
                default:
                    return false;
            }
        }
        return false;
    }

    bool Array(Json* out, int depth) {
        out->type = Json::Type::Array;
        m_p++;
        SkipSpace();
        if (m_p < m_end && *m_p == ']') {
            m_p++;
            return true;
        }
        for (;;) {
            out->items.emplace_back();
            if (!Value(&out->items.back(), depth + 1)) {
                return false;
            }
            SkipSpace();
            if (m_p >= m_end) {
                return false;
            }
            if (*m_p == ',') {
                m_p++;
                continue;
            }
            if (*m_p == ']') {
                m_p++;
                return true;
            }
            return false;
        }
    }

    bool Object(Json* out, int depth) {
        out->type = Json::Type::Object;
        m_p++;
        SkipSpace();
        if (m_p < m_end && *m_p == '}') {
            m_p++;
            return true;
        }
        for (;;) {
            SkipSpace();
            if (m_p >= m_end || *m_p != '"') {
                return false;
            }
            out->members.emplace_back();
            JsonMember& member = out->members.back();
            if (!String(&member.key)) {
                return false;
            }
            SkipSpace();
            if (m_p >= m_end || *m_p != ':') {
                return false;
            }
            m_p++;
            if (!Value(&member.value, depth + 1)) {
                return false;
            }
            SkipSpace();
            if (m_p >= m_end) {
                return false;
            }
            if (*m_p == ',') {
                m_p++;
                continue;
            }
            if (*m_p == '}') {
                m_p++;
                return true;
            }
            return false;
        }
    }

    const char* m_p;
    const char* m_end;
};

bool ParseJson(std::string_view text, Json* out) {
    *out = Json{};
    return JsonParser(text).Parse(out);
}

// A JSON string literal (quotes included) for UTF-8 text.
std::string JsonQuote(std::string_view text) {
    std::string result = "\"";
    for (char c : text) {
        switch (c) {
            case '"':
                result += "\\\"";
                break;
            case '\\':
                result += "\\\\";
                break;
            case '\n':
                result += "\\n";
                break;
            case '\r':
                result += "\\r";
                break;
            case '\t':
                result += "\\t";
                break;
            default:
                if ((unsigned char)c < 0x20) {
                    char escaped[8];
                    snprintf(escaped, sizeof(escaped), "\\u%04x",
                             (unsigned char)c);
                    result += escaped;
                } else {
                    result.push_back(c);
                }
        }
    }
    result.push_back('"');
    return result;
}

