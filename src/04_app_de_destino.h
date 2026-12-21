// 04_app_de_destino.h: em qual app o texto vai ser colado (nomes, apps web, estilo por app)
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// The app a dictation goes to: exe name ids, friendly names, web apps in a
// browser (from the tab title) and the per-app style rules

struct AppContext {
    // Normalized id ("outlook", "slack", "code", "gmail"…): what rules match.
    std::wstring id;
    // For the UI and the LLM ("Outlook", "VS Code").
    std::wstring name;
    // For a web app found in a browser tab: the browser's id.
    std::wstring browser;
};

// "C:\...\OUTLOOK.EXE" / "Slack.exe" / "Outlook" → "outlook".
std::wstring NormalizeAppId(std::wstring_view exeOrName) {
    static constexpr std::pair<PCWSTR, PCWSTR> kAliases[] = {
        {L"olk", L"outlook"},
        {L"hxoutlook", L"outlook"},
        {L"ms-teams", L"teams"},
        {L"msteams", L"teams"},
        {L"microsoft teams", L"teams"},
        {L"whatsapp.root", L"whatsapp"},
        {L"whatsappdesktop", L"whatsapp"},
        {L"telegram desktop", L"telegram"},
        {L"discordptb", L"discord"},
        {L"discordcanary", L"discord"},
        {L"winword", L"word"},
        {L"code - insiders", L"code"},
        {L"vscode", L"code"},
        {L"vs code", L"code"},
        {L"visual studio code", L"code"},
        {L"google chrome", L"chrome"},
        {L"microsoft edge", L"msedge"},
        {L"edge", L"msedge"},
        {L"mozilla firefox", L"firefox"},
        {L"brave browser", L"brave"},
        {L"chatgpt desktop", L"chatgpt"},
        {L"claude desktop", L"claude"},
    };
    std::wstring base = Trim(exeOrName);
    const size_t slash = base.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        base = base.substr(slash + 1);
    }
    base = Lower(Trim(base));
    if (base.ends_with(L".exe")) {
        base = Trim(base.substr(0, base.size() - 4));
    }
    for (const auto& [from, to] : kAliases) {
        if (base == from) {
            return to;
        }
    }
    return base;
}

std::wstring FriendlyAppName(std::wstring_view id) {
    struct Known {
        PCWSTR id;
        PCWSTR en;
        PCWSTR pt;
    };
    static constexpr Known kKnown[] = {
        {L"outlook", L"Outlook", nullptr},
        {L"thunderbird", L"Thunderbird", nullptr},
        {L"gmail", L"Gmail", nullptr},
        {L"slack", L"Slack", nullptr},
        {L"discord", L"Discord", nullptr},
        {L"whatsapp", L"WhatsApp", nullptr},
        {L"telegram", L"Telegram", nullptr},
        {L"teams", L"Microsoft Teams", nullptr},
        {L"signal", L"Signal", nullptr},
        {L"code", L"VS Code", nullptr},
        {L"cursor", L"Cursor", nullptr},
        {L"windsurf", L"Windsurf", nullptr},
        {L"zed", L"Zed", nullptr},
        {L"claude", L"Claude", nullptr},
        {L"chatgpt", L"ChatGPT", nullptr},
        {L"gemini", L"Gemini", nullptr},
        {L"chrome", L"Chrome", nullptr},
        {L"msedge", L"Edge", nullptr},
        {L"firefox", L"Firefox", nullptr},
        {L"brave", L"Brave", nullptr},
        {L"opera", L"Opera", nullptr},
        {L"vivaldi", L"Vivaldi", nullptr},
        {L"arc", L"Arc", nullptr},
        {L"word", L"Word", nullptr},
        {L"excel", L"Excel", nullptr},
        {L"powerpnt", L"PowerPoint", nullptr},
        {L"onenote", L"OneNote", nullptr},
        {L"notion", L"Notion", nullptr},
        {L"obsidian", L"Obsidian", nullptr},
        {L"linkedin", L"LinkedIn", nullptr},
        {L"notepad", L"Notepad", L"Bloco de Notas"},
        {L"notepad++", L"Notepad++", nullptr},
        {L"windowsterminal", L"Terminal", nullptr},
        {L"explorer", L"File Explorer", L"Explorador de Arquivos"},
    };
    for (const Known& known : kKnown) {
        if (id == known.id) {
            return known.pt ? T(known.en, known.pt) : known.en;
        }
    }
    return CapitalizeFirst(std::wstring(id));
}

bool IsBrowserApp(std::wstring_view id) {
    static constexpr PCWSTR kBrowsers[] = {
        L"chrome", L"msedge", L"firefox", L"brave",     L"opera",
        L"vivaldi", L"arc",   L"chromium", L"zen",      L"librewolf"};
    return std::any_of(std::begin(kBrowsers), std::end(kBrowsers),
                       [&](PCWSTR b) { return id == b; });
}

// A known web app open in the browser's active tab, from a whole title
// segment. Conservative on purpose: "How to use Slack - Google Search" is
// not Slack.
std::wstring WebAppFromTitle(std::wstring_view title) {
    struct WebApp {
        PCWSTR id;
        std::initializer_list<PCWSTR> names;
    };
    static const WebApp kWebApps[] = {
        {L"gmail", {L"gmail"}},
        {L"outlook", {L"outlook", L"outlook web"}},
        {L"whatsapp", {L"whatsapp", L"whatsapp web"}},
        {L"slack", {L"slack"}},
        {L"discord", {L"discord"}},
        {L"chatgpt", {L"chatgpt"}},
        {L"claude", {L"claude"}},
        {L"gemini", {L"gemini", L"google gemini"}},
        {L"teams", {L"microsoft teams", L"teams"}},
        {L"telegram", {L"telegram", L"telegram web"}},
        {L"notion", {L"notion"}},
        {L"linkedin", {L"linkedin"}},
    };
    std::wstring unified(title);
    for (PCWSTR separator :
         {L" - ", L" | ", L" \u2013 ", L" \u2014 ", L" \u00B7 "}) {
        const size_t length = wcslen(separator);
        for (size_t at; (at = unified.find(separator)) != std::wstring::npos;) {
            unified.replace(at, length, L"\x01");
        }
    }
    std::vector<std::wstring> segments;
    size_t start = 0;
    while (start <= unified.size()) {
        size_t end = unified.find(L'\x01', start);
        if (end == std::wstring::npos) {
            end = unified.size();
        }
        std::wstring s = Trim(std::wstring_view(unified).substr(start, end - start));
        start = end + 1;
        // Unread counters: "(3) WhatsApp", "WhatsApp (3)".
        auto counter = [](wchar_t c) {
            return c == L'(' || c == L')' || c == L'+' || (c >= L'0' && c <= L'9');
        };
        size_t a = 0;
        size_t b = s.size();
        while (a < b && counter(s[a])) {
            a++;
        }
        while (b > a && counter(s[b - 1])) {
            b--;
        }
        s = Trim(std::wstring_view(s).substr(a, b - a));
        for (size_t at; (at = s.find(L'\u200B')) != std::wstring::npos;) {
            s.erase(at, 1);
        }
        s = Lower(s);
        if (!s.empty()) {
            segments.push_back(std::move(s));
        }
    }
    if (segments.empty()) {
        return {};
    }
    // The first segment, or one of the last three (the browser and a
    // profile come last).
    std::vector<const std::wstring*> candidates{&segments[0]};
    for (size_t i = 0; i < 3 && i < segments.size(); i++) {
        candidates.push_back(&segments[segments.size() - 1 - i]);
    }
    for (const std::wstring* segment : candidates) {
        for (const WebApp& app : kWebApps) {
            for (PCWSTR name : app.names) {
                if (*segment == name) {
                    return app.id;
                }
            }
        }
    }
    return {};
}

std::optional<AppContext> DetectApp(std::wstring_view exe,
                                    std::wstring_view title) {
    const std::wstring id = NormalizeAppId(exe);
    if (id.empty()) {
        return std::nullopt;
    }
    if (IsBrowserApp(id)) {
        const std::wstring web = WebAppFromTitle(title);
        if (!web.empty()) {
            return AppContext{web, FriendlyAppName(web), id};
        }
    }
    return AppContext{id, FriendlyAppName(id), L""};
}

