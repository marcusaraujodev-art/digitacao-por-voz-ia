// 05_configuracao.h: a configuração do usuário (Config) e os modelos candidatos da Groq
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Per-user configuration (mod storage, JSON): what the tray menu, the
// result card and the model self-healing change

struct AppRule {
    std::string app;
    std::string style;
};

// A style the user wrote (always an AI style).
struct CustomStyle {
    std::string id;
    std::string name;
    std::string description;
    std::string prompt;
    // Os códigos do catálogo saem sempre com o nome ("AB0123 - Nome"), como
    // pede a coluna "Nome dos códigos" da planilha de estilos.
    bool codeNames = false;
};

// All of the mod's options (the settings window changes them), per Windows
// account.
struct Config {
    std::string style = "natural";
    // "Prompt" style intensity: "light", "medium", "strong".
    std::string promptStrength = "medium";
    std::string translateTo = "en";
    // "system", "light", "dark".
    std::string theme = "system";
    // The settings' language: "auto" (Windows'), "en", "pt", "es".
    std::string uiLanguage = "auto";
    bool removeFillers = true;
    bool livePreview = true;
    bool appStylesEnabled = true;
    // Spellings for the LLM only (never sent to Whisper).
    std::vector<std::string> dictionary;
    std::vector<AppRule> appStyles;
    std::vector<CustomStyle> customStyles;
    std::string dictateHotkey = "Ctrl+Shift+Space";
    std::string translateHotkey = "Ctrl+Shift+Y";
    // Command on the selection (FlowVoice's; not set when the keyboard types
    // a character with AltGr+K, see LoadConfig) and "paste again" (off: Ctrl+
    // Alt+V is Office's Paste Special; it's in the icon's menu).
    std::string commandHotkey = "Ctrl+Alt+K";
    std::string pasteLastHotkey;
    bool holdMode = false;
    // "auto" or a Whisper language code.
    std::string speechLanguage = "auto";
    // Part of the microphone's name ("" = the default one).
    std::string microphone;
    // Filtro de vozes ao redor: "off", "medium" ou "strong" (GateBackground).
    std::string micFilter = "off";
    // Listas importadas: catálogo de códigos (programas.csv) e substituições
    // (substituicoes.csv). Desligadas, o app ignora as duas (o Dicionário
    // pessoal continua valendo).
    bool workDictionary = true;
    // Ao ditar, a cápsula mostra "Com IA" e "Sem IA" para escolher antes de o
    // texto ir para a IA.
    bool askAi = true;
    bool autoPaste = true;
    bool overlayTop = false;
    // This session's dictations, in memory only.
    bool historyEnabled = true;
    // Grava cada ditado em arquivo (%LOCALAPPDATA%\AIVoiceTyping\historico, um
    // .txt por mês). Desligado por padrão: o texto ditado só vai para o disco
    // se a pessoa pedir.
    bool saveHistory = false;
    // Modo reunião: ao começar, copia um aviso para colar no chat da reunião.
    bool meetingNotice = true;
    // Modo reunião, a ata no fim: "ask" (pergunta), "always", "never" (só a
    // transcrição, sem gastar tokens).
    std::string meetingSummary = "ask";
    // A short blip when recording starts and ends.
    bool sounds = true;
    // The highlight color ("#RRGGBB").
    std::string accent = "#D7FF3F";
    // The result card's width: "compact", "normal", "wide".
    std::string overlayWidth = "normal";
    // The capsule: "solid", "glass", "translucent" (Windows' own blur).
    std::string overlayGlass = "solid";
    // Light and shadow on the glass (FlowVoice's "like macOS 27").
    bool glassLight = false;
    // The first-run wizard: the name it greets (optional) and whether it
    // was done (or closed); a config saved before it existed counts as done.
    std::string userName;
    bool onboarded = false;
    // Windows 11's acrylic behind the settings window too.
    bool windowGlass = false;
    // Kept up to date by the model self-healing. Groq's full large-v3
    // recognizes names and places much better than turbo, on the same free
    // tier; turbo has its own rate limit, so it's the fallback when large-v3
    // is rate limited.
    std::string chatModel = "openai/gpt-oss-20b";
    std::string sttModel = "whisper-large-v3";
    // The other providers' models (Groq's are the two above), and the
    // OpenAI-compatible one's address ("" = the provider's defaults).
    struct ProviderModels {
        std::string model;
        std::string sttModel;
        std::string baseUrl;
    };
    std::vector<std::pair<std::string, ProviderModels>> providers;
    // The order providers are tried in when one fails (FlowVoice's
    // failover): for speech and for the text.
    std::vector<std::string> sttOrder = {"groq", "openai", "gemini", "mistral"};
    std::vector<std::string> llmOrder = {"groq",    "gemini", "openrouter",
                                         "mistral", "openai", "custom"};
};

// Every cloud provider (kProviders has their details).
constexpr const char* kProviderIds[] = {"groq", "gemini", "openrouter", "mistral", "openai",
                                        "custom"};

// "#D7FF3F" → 0xD7FF3F.
std::optional<UINT32> ParseAccent(std::string_view text) {
    if (text.size() != 7 || text[0] != '#') {
        return std::nullopt;
    }
    UINT32 rgb = 0;
    for (char c : text.substr(1)) {
        const int digit = c >= '0' && c <= '9'   ? c - '0'
                          : c >= 'a' && c <= 'f' ? c - 'a' + 10
                          : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                                 : -1;
        if (digit < 0) {
            return std::nullopt;
        }
        rgb = rgb * 16 + digit;
    }
    return rgb;
}

// 0xRRGGBB ↔ hue (0-360), saturation and value (0-1), for the color picker.
void RgbToHsv(UINT32 rgb, float* h, float* s, float* v) {
    const float r = ((rgb >> 16) & 0xFF) / 255.0f;
    const float g = ((rgb >> 8) & 0xFF) / 255.0f;
    const float b = (rgb & 0xFF) / 255.0f;
    const float max = std::max({r, g, b});
    const float d = max - std::min({r, g, b});
    *v = max;
    *s = max > 0 ? d / max : 0;
    if (d <= 0) {
        // (A grey has no hue: the picker keeps its own.)
        return;
    }
    float hue = max == r ? (g - b) / d : max == g ? 2 + (b - r) / d : 4 + (r - g) / d;
    *h = std::fmod(hue * 60 + 360, 360.0f);
}

UINT32 HsvToRgb(float h, float s, float v) {
    auto channel = [&](float n) {
        const float k = std::fmod(n + h / 60, 6.0f);
        return v - v * s * std::max(0.0f, std::min({k, 4 - k, 1.0f}));
    };
    auto byte = [](float c) { return (UINT32)std::lround(std::clamp(c, 0.0f, 1.0f) * 255); };
    return (byte(channel(5)) << 16) | (byte(channel(3)) << 8) | byte(channel(1));
}

std::string AccentText(UINT32 rgb) {
    char text[8];
    snprintf(text, sizeof(text), "#%06X", (unsigned)(rgb & 0xFFFFFF));
    return text;
}

// A red, coral or magenta-red accent: success there is shown in green, so
// it doesn't read as an error (FlowVoice's).
bool IsWarmAccent(UINT32 rgb) {
    float h = 0, s, v;
    const float r = ((rgb >> 16) & 0xFF) / 255.0f;
    const float g = ((rgb >> 8) & 0xFF) / 255.0f;
    const float b = (rgb & 0xFF) / 255.0f;
    const float d = std::max({r, g, b}) - std::min({r, g, b});
    RgbToHsv(rgb, &h, &s, &v);
    return d > 0.25f && r >= g && r >= b && (h < 28 || h > 330);
}

// The accent presets (FlowVoice's; the first is the default lime).
constexpr const char* kAccents[] = {"#D7FF3F", "#5BE3FF", "#4DFFB0", "#FFB13D",
                                    "#FF6B4A", "#FF5FA2", "#B69CFF", "#F2F2EE"};

// The mod's texts in the language chosen ("auto": Windows').
// Windows' display language as a language code ("pt-BR" -> "pt").
std::string WindowsUiLanguage() {
    WCHAR name[LOCALE_NAME_MAX_LENGTH];
    if (!LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT), name,
                          LOCALE_NAME_MAX_LENGTH, 0)) {
        return "en";
    }
    const std::string code = WideToUtf8(name);
    return code.substr(0, code.find('-'));
}

// What the user dictated reads in its own direction, from its first letter
// (an Arabic dictation right to left), like dir="auto" on the web.
DWRITE_READING_DIRECTION ContentDirection(const std::wstring& text) {
    for (const WCHAR c : text) {
        WORD type = 0;
        if (GetStringTypeW(CT_CTYPE2, &c, 1, &type)) {
            if (type == C2_LEFTTORIGHT) {
                return DWRITE_READING_DIRECTION_LEFT_TO_RIGHT;
            }
            if (type == C2_RIGHTTOLEFT) {
                return DWRITE_READING_DIRECTION_RIGHT_TO_LEFT;
            }
        }
    }
    return DWRITE_READING_DIRECTION_LEFT_TO_RIGHT;
}

// The interface language as a locale for DirectWrite (Chinese: simplified).
PCWSTR UiLocaleName() {
    static constexpr PCWSTR kLocales[] = {L"en-US", L"es-ES", L"pt-BR", L"fr-FR", L"de-DE",
                                          L"ja-JP", L"zh-CN", L"ru-RU", L"hi-IN", L"bn-BD"};
    static_assert(std::size(kLocales) == std::size(kUiLanguages));
    return kLocales[g_uiLanguage];
}

bool IsUiLanguage(std::string_view code) {
    return std::find(std::begin(kUiLanguages), std::end(kUiLanguages), code) !=
           std::end(kUiLanguages);
}

// The interface's language: the one chosen ("auto": Windows'), English when
// it isn't one of them.
void ApplyUiLanguage(std::string_view language) {
    const std::string code = language == "auto" ? WindowsUiLanguage() : std::string(language);
    int index = kUiEnglish;
    for (int i = 0; i < (int)std::size(kUiLanguages); i++) {
        if (code == kUiLanguages[i]) {
            index = i;
        }
    }
    g_uiLanguage = index;
}

// Every writer stays under this, so one read with this room is enough.
constexpr size_t kConfigMaxChars = 32 * 1024;
constexpr size_t kDictionaryMax = 200;
constexpr size_t kAppRulesMax = 100;
constexpr size_t kCustomStylesMax = 12;

// A style as the rest of the mod sees it: built-in or the user's.
struct StyleView {
    std::string id;
    std::wstring name;
    std::wstring description;
    StyleKind kind = StyleKind::Llm;
    std::string prompt;
    bool builtin = true;
};

std::vector<StyleView> AllStyles(const Config& c) {
    std::vector<StyleView> styles;
    for (const Style& s : kStyles) {
        styles.push_back({s.id, StyleName(s), T(s.descriptionEn, s.descriptionPt), s.kind,
                          s.prompt, true});
    }
    for (const CustomStyle& s : c.customStyles) {
        styles.push_back({s.id, Utf8ToWide(s.name), Utf8ToWide(s.description), StyleKind::Llm,
                          s.prompt, false});
    }
    return styles;
}

bool StyleExists(const Config& c, std::string_view id) {
    return IsStyleId(id) || std::any_of(c.customStyles.begin(), c.customStyles.end(),
                                        [&](const CustomStyle& s) { return s.id == id; });
}

// The style with this id, or the first built-in one.
// O estilo pede o nome junto dos códigos do catálogo (só estilos importados).
bool StyleWantsCodeNames(const Config& c, std::string_view id) {
    return std::any_of(c.customStyles.begin(), c.customStyles.end(),
                       [&](const CustomStyle& s) { return s.id == id && s.codeNames; });
}

StyleView ResolveStyle(const Config& c, std::string_view id) {
    for (const StyleView& style : AllStyles(c)) {
        if (style.id == id) {
            return style;
        }
    }
    return AllStyles(c).front();
}

// What a result shows as its style ("command": a spoken Command's result).
std::wstring StyleLabel(const Config& c, std::string_view id) {
    return id == "command" ? std::wstring(T(L"Command", L"Comando")) : ResolveStyle(c, id).name;
}

std::string NewCustomStyleId(const Config& c) {
    for (int n = 1;; n++) {
        const std::string id = "custom-" + std::to_string(n);
        if (!StyleExists(c, id)) {
            return id;
        }
    }
}

// Text that came from the settings window: trimmed and capped.
std::string CleanText(const std::string& text, size_t maxChars) {
    std::wstring t = Trim(Utf8ToWide(text));
    if (t.size() > maxChars) {
        t.resize(maxChars);
    }
    return WideToUtf8(t);
}

// Fills gaps and drops what doesn't fit, so the rest can rely on it.
void NormalizeConfig(Config* c) {
    std::vector<CustomStyle> custom;
    for (const CustomStyle& s : c->customStyles) {
        CustomStyle clean{s.id, CleanText(s.name, 40), CleanText(s.description, 120),
                          CleanText(s.prompt, 3000), s.codeNames};
        if (clean.id.starts_with("custom-") && !clean.name.empty() && !clean.prompt.empty() &&
            custom.size() < kCustomStylesMax &&
            std::none_of(custom.begin(), custom.end(),
                         [&](const CustomStyle& x) { return x.id == clean.id; })) {
            custom.push_back(std::move(clean));
        }
    }
    c->customStyles = std::move(custom);
    if (!StyleExists(*c, c->style)) {
        c->style = "natural";
    }
    if (c->promptStrength != "light" && c->promptStrength != "strong") {
        c->promptStrength = "medium";
    }
    if (!IsTranslateTarget(c->translateTo)) {
        c->translateTo = "en";
    }
    if (c->theme != "light" && c->theme != "dark") {
        c->theme = "system";
    }
    if (!IsUiLanguage(c->uiLanguage)) {
        c->uiLanguage = "auto";
    }
    if (c->speechLanguage != "auto" && !IsSpeechLanguage(c->speechLanguage)) {
        c->speechLanguage = "auto";
    }
    c->microphone = CleanText(c->microphone, 200);
    if (c->micFilter != "medium" && c->micFilter != "strong") {
        c->micFilter = "off";
    }
    if (c->meetingSummary != "always" && c->meetingSummary != "never") {
        c->meetingSummary = "ask";
    }
    c->userName = CleanText(c->userName, 40);
    c->dictateHotkey = CleanText(c->dictateHotkey, 60);
    c->translateHotkey = CleanText(c->translateHotkey, 60);
    c->commandHotkey = CleanText(c->commandHotkey, 60);
    c->pasteLastHotkey = CleanText(c->pasteLastHotkey, 60);
    if (!ParseAccent(c->accent)) {
        c->accent = Config{}.accent;
    }
    if (c->overlayWidth != "compact" && c->overlayWidth != "wide") {
        c->overlayWidth = "normal";
    }
    if (c->overlayGlass != "glass" && c->overlayGlass != "translucent") {
        c->overlayGlass = "solid";
    }
    if (Trim(Utf8ToWide(c->chatModel)).empty()) {
        c->chatModel = Config{}.chatModel;
    }
    if (Trim(Utf8ToWide(c->sttModel)).empty()) {
        c->sttModel = Config{}.sttModel;
    }
    std::vector<std::string> dictionary;
    for (const std::string& term : c->dictionary) {
        const std::wstring t = Trim(Utf8ToWide(term));
        if (!t.empty() && t.size() <= 60 && dictionary.size() < kDictionaryMax &&
            std::find(dictionary.begin(), dictionary.end(), WideToUtf8(t)) ==
                dictionary.end()) {
            dictionary.push_back(WideToUtf8(t));
        }
    }
    c->dictionary = std::move(dictionary);
    // Known providers only, once each; text short.
    std::vector<std::pair<std::string, Config::ProviderModels>> providers;
    for (auto& [id, models] : c->providers) {
        const bool known = std::any_of(std::begin(kProviderIds), std::end(kProviderIds),
                                       [&](const char* p) { return id == p; });
        if (known && id != "groq" &&
            std::none_of(providers.begin(), providers.end(),
                         [&](const auto& p) { return p.first == id; })) {
            providers.push_back({id, {CleanText(models.model, 120), CleanText(models.sttModel, 120),
                                      CleanText(models.baseUrl, 300)}});
        }
    }
    c->providers = std::move(providers);
    // Each order: its known ids once, then the ones it's missing.
    auto normalizeOrder = [](std::vector<std::string>* order, const std::vector<std::string>& all) {
        std::vector<std::string> clean;
        for (const std::string& id : *order) {
            if (std::find(all.begin(), all.end(), id) != all.end() &&
                std::find(clean.begin(), clean.end(), id) == clean.end()) {
                clean.push_back(id);
            }
        }
        for (const std::string& id : all) {
            if (std::find(clean.begin(), clean.end(), id) == clean.end()) {
                clean.push_back(id);
            }
        }
        *order = std::move(clean);
    };
    normalizeOrder(&c->sttOrder, Config{}.sttOrder);
    normalizeOrder(&c->llmOrder, Config{}.llmOrder);
    std::vector<AppRule> rules;
    for (const AppRule& rule : c->appStyles) {
        const std::string app = WideToUtf8(NormalizeAppId(Utf8ToWide(rule.app)));
        if (!app.empty() && app.size() <= 60 && StyleExists(*c, rule.style) &&
            rules.size() < kAppRulesMax &&
            std::none_of(rules.begin(), rules.end(),
                         [&](const AppRule& r) { return r.app == app; })) {
            rules.push_back({app, rule.style});
        }
    }
    c->appStyles = std::move(rules);
}

std::string ConfigToJson(const Config& c) {
    auto boolean = [](bool v) { return v ? "true" : "false"; };
    std::string json = "{\"style\":" + JsonQuote(c.style) +
                       ",\"promptStrength\":" + JsonQuote(c.promptStrength) +
                       ",\"translateTo\":" + JsonQuote(c.translateTo) +
                       ",\"theme\":" + JsonQuote(c.theme) +
                       ",\"uiLanguage\":" + JsonQuote(c.uiLanguage) +
                       ",\"removeFillers\":" + boolean(c.removeFillers) +
                       ",\"livePreview\":" + boolean(c.livePreview) +
                       ",\"appStylesEnabled\":" + boolean(c.appStylesEnabled) +
                       ",\"dictateHotkey\":" + JsonQuote(c.dictateHotkey) +
                       ",\"translateHotkey\":" + JsonQuote(c.translateHotkey) +
                       ",\"commandHotkey\":" + JsonQuote(c.commandHotkey) +
                       ",\"pasteLastHotkey\":" + JsonQuote(c.pasteLastHotkey) +
                       ",\"sounds\":" + boolean(c.sounds) +
                       ",\"accent\":" + JsonQuote(c.accent) +
                       ",\"overlayWidth\":" + JsonQuote(c.overlayWidth) +
                       ",\"overlayGlass\":" + JsonQuote(c.overlayGlass) +
                       ",\"glassLight\":" + boolean(c.glassLight) +
                       ",\"windowGlass\":" + boolean(c.windowGlass) +
                       ",\"holdMode\":" + boolean(c.holdMode) +
                       ",\"speechLanguage\":" + JsonQuote(c.speechLanguage) +
                       ",\"microphone\":" + JsonQuote(c.microphone) +
                       ",\"micFilter\":" + JsonQuote(c.micFilter) +
                       ",\"workDictionary\":" + boolean(c.workDictionary) +
                       ",\"askAi\":" + boolean(c.askAi) +
                       ",\"autoPaste\":" + boolean(c.autoPaste) +
                       ",\"overlayTop\":" + boolean(c.overlayTop) +
                       ",\"historyEnabled\":" + boolean(c.historyEnabled) +
                       ",\"saveHistory\":" + boolean(c.saveHistory) +
                       ",\"meetingNotice\":" + boolean(c.meetingNotice) +
                       ",\"meetingSummary\":" + JsonQuote(c.meetingSummary) +
                       ",\"userName\":" + JsonQuote(c.userName) +
                       ",\"onboarded\":" + boolean(c.onboarded) +
                       ",\"chatModel\":" + JsonQuote(c.chatModel) +
                       ",\"sttModel\":" + JsonQuote(c.sttModel) +
                       ",\"dictionary\":[";
    for (size_t i = 0; i < c.dictionary.size(); i++) {
        json += (i ? "," : "") + JsonQuote(c.dictionary[i]);
    }
    json += "],\"appStyles\":[";
    for (size_t i = 0; i < c.appStyles.size(); i++) {
        json += std::string(i ? "," : "") + "{\"app\":" +
                JsonQuote(c.appStyles[i].app) +
                ",\"style\":" + JsonQuote(c.appStyles[i].style) + "}";
    }
    json += "],\"customStyles\":[";
    for (size_t i = 0; i < c.customStyles.size(); i++) {
        const CustomStyle& s = c.customStyles[i];
        json += std::string(i ? "," : "") + "{\"id\":" + JsonQuote(s.id) +
                ",\"name\":" + JsonQuote(s.name) +
                ",\"description\":" + JsonQuote(s.description) +
                ",\"prompt\":" + JsonQuote(s.prompt) +
                ",\"codeNames\":" + (s.codeNames ? "true" : "false") + "}";
    }
    json += "],\"providers\":{";
    for (size_t i = 0; i < c.providers.size(); i++) {
        const auto& [id, models] = c.providers[i];
        json += std::string(i ? "," : "") + JsonQuote(id) + ":{\"model\":" +
                JsonQuote(models.model) + ",\"sttModel\":" + JsonQuote(models.sttModel) +
                ",\"baseUrl\":" + JsonQuote(models.baseUrl) + "}";
    }
    json += "}";
    for (const auto& [key, order] : {std::pair{"sttOrder", &c.sttOrder},
                                     std::pair{"llmOrder", &c.llmOrder}}) {
        json += std::string(",\"") + key + "\":[";
        for (size_t i = 0; i < order->size(); i++) {
            json += (i ? "," : "") + JsonQuote((*order)[i]);
        }
        json += "]";
    }
    return json + "}";
}

// Unknown or wrong-typed fields keep their defaults.
Config ConfigFromJson(std::string_view text) {
    Config c;
    Json json;
    if (!ParseJson(text, &json) || json.type != Json::Type::Object) {
        return c;
    }
    auto str = [&](const char* key, std::string* out) {
        if (const Json* v = json.Get(key); v && v->String()) {
            *out = *v->String();
        }
    };
    auto boolean = [&](const char* key, bool* out) {
        if (const Json* v = json.Get(key); v && v->type == Json::Type::Bool) {
            *out = v->boolean;
        }
    };
    str("style", &c.style);
    str("promptStrength", &c.promptStrength);
    str("translateTo", &c.translateTo);
    str("theme", &c.theme);
    str("uiLanguage", &c.uiLanguage);
    str("dictateHotkey", &c.dictateHotkey);
    str("translateHotkey", &c.translateHotkey);
    str("commandHotkey", &c.commandHotkey);
    str("pasteLastHotkey", &c.pasteLastHotkey);
    str("accent", &c.accent);
    str("overlayWidth", &c.overlayWidth);
    str("overlayGlass", &c.overlayGlass);
    boolean("sounds", &c.sounds);
    boolean("glassLight", &c.glassLight);
    boolean("windowGlass", &c.windowGlass);
    str("speechLanguage", &c.speechLanguage);
    str("microphone", &c.microphone);
    str("micFilter", &c.micFilter);
    str("chatModel", &c.chatModel);
    str("sttModel", &c.sttModel);
    boolean("removeFillers", &c.removeFillers);
    boolean("livePreview", &c.livePreview);
    boolean("appStylesEnabled", &c.appStylesEnabled);
    boolean("holdMode", &c.holdMode);
    boolean("autoPaste", &c.autoPaste);
    boolean("overlayTop", &c.overlayTop);
    boolean("historyEnabled", &c.historyEnabled);
    boolean("saveHistory", &c.saveHistory);
    boolean("meetingNotice", &c.meetingNotice);
    str("meetingSummary", &c.meetingSummary);
    boolean("workDictionary", &c.workDictionary);
    boolean("askAi", &c.askAi);
    str("userName", &c.userName);
    c.onboarded = true;
    boolean("onboarded", &c.onboarded);
    if (const Json* list = json.Get("dictionary");
        list && list->type == Json::Type::Array) {
        for (const Json& item : list->items) {
            if (item.String()) {
                c.dictionary.push_back(*item.String());
            }
        }
    }
    if (const Json* list = json.Get("appStyles");
        list && list->type == Json::Type::Array) {
        for (const Json& item : list->items) {
            const Json* app = item.Get("app");
            const Json* style = item.Get("style");
            if (app && app->String() && style && style->String()) {
                c.appStyles.push_back({*app->String(), *style->String()});
            }
        }
    }
    if (const Json* list = json.Get("customStyles");
        list && list->type == Json::Type::Array) {
        for (const Json& item : list->items) {
            CustomStyle s;
            const Json* fields[] = {item.Get("id"), item.Get("name"), item.Get("description"),
                                    item.Get("prompt")};
            std::string* outs[] = {&s.id, &s.name, &s.description, &s.prompt};
            for (int i = 0; i < 4; i++) {
                if (fields[i] && fields[i]->String()) {
                    *outs[i] = *fields[i]->String();
                }
            }
            if (const Json* names = item.Get("codeNames"); names && names->type == Json::Type::Bool) {
                s.codeNames = names->boolean;
            }
            c.customStyles.push_back(std::move(s));
        }
    }
    if (const Json* map = json.Get("providers"); map && map->type == Json::Type::Object) {
        for (const auto& [id, item] : map->members) {
            Config::ProviderModels models;
            const Json* fields[] = {item.Get("model"), item.Get("sttModel"), item.Get("baseUrl")};
            std::string* outs[] = {&models.model, &models.sttModel, &models.baseUrl};
            for (int i = 0; i < 3; i++) {
                if (fields[i] && fields[i]->String()) {
                    *outs[i] = *fields[i]->String();
                }
            }
            c.providers.push_back({id, std::move(models)});
        }
    }
    for (const auto& [key, order] : {std::pair{"sttOrder", &c.sttOrder},
                                     std::pair{"llmOrder", &c.llmOrder}}) {
        if (const Json* list = json.Get(key); list && list->type == Json::Type::Array) {
            order->clear();
            for (const Json& item : list->items) {
                if (item.String()) {
                    order->push_back(*item.String());
                }
            }
        }
    }
    NormalizeConfig(&c);
    return c;
}

// The style a per-app rule picks (the web app's rule first, then its
// browser's), or "".
std::string RuleStyle(const Config& c, const AppContext& app) {
    if (!c.appStylesEnabled) {
        return {};
    }
    auto find = [&](const std::wstring& id) -> std::string {
        const std::string key = WideToUtf8(id);
        for (const AppRule& rule : c.appStyles) {
            if (rule.app == key && StyleExists(c, rule.style)) {
                return rule.style;
            }
        }
        return {};
    };
    std::string style = find(app.id);
    if (style.empty() && !app.browser.empty()) {
        style = find(app.browser);
    }
    return style;
}

////////////////////////////////////////////////////////////////////////////////
// Model self-healing: Groq retires model ids without notice. The candidates
// from the live /models list, best first.

struct ModelName {
    // First version-like number group ("whisper-large-v3" → [3]).
    std::vector<unsigned> version;
    // Largest parameter count in billions ("llama-3.3-70b" → 70).
    unsigned sizeB = 0;
    // Pinned snapshot or date suffix ("-001", "-2507").
    bool snapshot = false;
};

ModelName ParseModelName(std::string_view id) {
    std::string s = AsciiLower(id);
    if (const size_t slash = s.rfind('/'); slash != std::string::npos) {
        s = s.substr(slash + 1);
    }
    if (s.ends_with(":free")) {
        s.resize(s.size() - 5);
    }
    auto digit = [](char c) { return c >= '0' && c <= '9'; };
    auto alpha = [](char c) { return (c >= 'a' && c <= 'z'); };
    ModelName out;
    size_t i = 0;
    while (i < s.size()) {
        if (!digit(s[i])) {
            i++;
            continue;
        }
        const size_t start = i;
        while (i < s.size() &&
               (digit(s[i]) ||
                (s[i] == '.' && i + 1 < s.size() && digit(s[i + 1])))) {
            i++;
        }
        const std::string run = s.substr(start, i - start);
        const size_t firstLength = std::min(run.find('.'), run.size());
        const char next = i < s.size() ? s[i] : 0;
        const char after = i + 1 < s.size() ? s[i + 1] : 0;
        if ((next == 'b' || next == 'm') && !alpha(after)) {
            // Parameter size: "70b", "8b", "270m", "1.5b".
            const float v = strtof(run.c_str(), nullptr);
            const float billions = next == 'b' ? v : v / 1000;
            out.sizeB = std::max(out.sizeB, (unsigned)std::lround(billions));
            continue;
        }
        if (firstLength >= 3) {
            out.snapshot = true;
            continue;
        }
        const char before = start ? s[start - 1] : 0;
        const bool afterSeparator = !start || before == '-' || before == '_' ||
                                    before == 'v' || before == '.' ||
                                    alpha(before);
        if (out.version.empty() && afterSeparator) {
            size_t p = 0;
            while (p < run.size()) {
                size_t q = run.find('.', p);
                if (q == std::string::npos) {
                    q = run.size();
                }
                out.version.push_back((unsigned)atoi(run.substr(p, q - p).c_str()));
                p = q + 1;
            }
        } else if (!out.version.empty() && firstLength <= 2 && before == '-' &&
                   i == s.size()) {
            out.snapshot = true;
        }
    }
    return out;
}

// The id without numbers: "whisper-large-v3" and "-v3-turbo" are different
// families, "gpt-oss-20b" and "gpt-oss-120b" the same one.
std::string ModelFamily(std::string_view id) {
    std::string s = AsciiLower(id);
    for (const char* suffix : {":free", "-latest"}) {
        if (s.ends_with(suffix)) {
            s.resize(s.size() - strlen(suffix));
        }
    }
    std::string out;
    bool lastHash = false;
    for (char c : s) {
        if ((c >= '0' && c <= '9') || (c == '.' && lastHash)) {
            if (!lastHash) {
                out.push_back('#');
                lastHash = true;
            }
        } else {
            lastHash = false;
            out.push_back(c);
        }
    }
    while (out.ends_with("-#")) {
        out.resize(out.size() - 2);
    }
    return out;
}

enum class ModelKind { Stt, Chat };

// Rank tier (lower is better), or -1 for "never for this kind".
int ModelTier(ModelKind kind, std::string_view id) {
    static constexpr const char* kNever[] = {
        "preview",  "-exp",         "experimental", "embed",   "tts",
        "image",    "guard",        "moderation",   "realtime", "native-audio",
        "-live",    "search",       "ocr",          "safeguard", "orpheus",
        "playai",   "deep-research", "diarize",     "thinking",
    };
    const std::string m = AsciiLower(id);
    auto has = [&](const char* word) { return m.find(word) != std::string::npos; };
    if (std::any_of(std::begin(kNever), std::end(kNever), has)) {
        return -1;
    }
    if (kind == ModelKind::Stt) {
        if (!has("whisper")) {
            return -1;
        }
        return has("whisper-large") && !has("turbo") ? 0
               : has("whisper-large")                ? 1
                                                     : 2;
    }
    for (const char* skip : {"whisper", "distil", "compound", "allam", "prompt-guard"}) {
        if (has(skip)) {
            return -1;
        }
    }
    static constexpr const char* kOrder[] = {
        "gpt-oss-20b", "gpt-oss", "llama-4-scout", "llama-3.3-70b",
        "llama-4",     "kimi",    "qwen",          "llama",
    };
    for (size_t i = 0; i < std::size(kOrder); i++) {
        if (has(kOrder[i])) {
            return (int)i;
        }
    }
    return 9;
}

// Candidates for `kind`, best first, without `old` (the gone model); models
// of its family first.
std::vector<std::string> RankModels(ModelKind kind,
                                    const std::vector<std::string>& ids,
                                    std::string_view old) {
    struct Scored {
        int affinity;
        int tier;
        ModelName name;
        const std::string* id;
    };
    const std::string oldFamily = ModelFamily(old);
    const std::string oldLower = AsciiLower(old);
    std::vector<Scored> scored;
    for (const std::string& id : ids) {
        if (AsciiLower(id) == oldLower) {
            continue;
        }
        const int tier = ModelTier(kind, id);
        if (tier < 0) {
            continue;
        }
        const int affinity = !old.empty() && ModelFamily(id) == oldFamily ? 0 : 1;
        scored.push_back({affinity, tier, ParseModelName(id), &id});
    }
    std::sort(scored.begin(), scored.end(), [](const Scored& a, const Scored& b) {
        if (a.affinity != b.affinity) return a.affinity < b.affinity;
        if (a.tier != b.tier) return a.tier < b.tier;
        if (a.name.version != b.name.version) return a.name.version > b.name.version;
        if (a.name.snapshot != b.name.snapshot) return !a.name.snapshot;
        if (a.name.sizeB != b.name.sizeB) return a.name.sizeB > b.name.sizeB;
        if (a.id->size() != b.id->size()) return a.id->size() < b.id->size();
        return *a.id < *b.id;
    });
    std::vector<std::string> result;
    for (const Scored& s : scored) {
        result.push_back(*s.id);
    }
    return result;
}

