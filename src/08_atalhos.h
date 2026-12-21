// 08_atalhos.h: atalhos de teclado
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Shortcuts

// "Ctrl+Shift+Space" → MOD_* flags and a virtual key. Needs Ctrl, Alt or
// Win, except for function keys (a plain or shifted letter would no longer
// type anywhere).
bool ParseHotkey(std::wstring_view text, UINT* modifiers, UINT* vk) {
    *modifiers = 0;
    *vk = 0;
    struct Named {
        PCWSTR name;
        UINT vk;
    };
    static constexpr Named kKeys[] = {
        {L"space", VK_SPACE},     {L"enter", VK_RETURN},
        {L"return", VK_RETURN},   {L"tab", VK_TAB},
        {L"insert", VK_INSERT},   {L"ins", VK_INSERT},
        {L"delete", VK_DELETE},   {L"del", VK_DELETE},
        {L"home", VK_HOME},       {L"end", VK_END},
        {L"pageup", VK_PRIOR},    {L"pgup", VK_PRIOR},
        {L"pagedown", VK_NEXT},   {L"pgdn", VK_NEXT},
        {L"up", VK_UP},           {L"down", VK_DOWN},
        {L"left", VK_LEFT},       {L"right", VK_RIGHT},
        {L"pause", VK_PAUSE},     {L"scrolllock", VK_SCROLL},
        {L"backspace", VK_BACK},
    };
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'+', start);
        if (end == std::wstring_view::npos) {
            end = text.size();
        }
        const std::wstring part =
            Lower(Trim(text.substr(start, end - start)));
        start = end + 1;
        if (part.empty()) {
            return false;
        }
        if (part == L"ctrl" || part == L"control") {
            *modifiers |= MOD_CONTROL;
            continue;
        }
        if (part == L"shift") {
            *modifiers |= MOD_SHIFT;
            continue;
        }
        if (part == L"alt") {
            *modifiers |= MOD_ALT;
            continue;
        }
        if (part == L"win" || part == L"windows") {
            *modifiers |= MOD_WIN;
            continue;
        }
        if (*vk) {
            return false;  // two keys
        }
        if (part.size() == 1 && ((part[0] >= L'a' && part[0] <= L'z') ||
                                 (part[0] >= L'0' && part[0] <= L'9'))) {
            *vk = towupper(part[0]);
            continue;
        }
        if (part.size() >= 2 && part[0] == L'f') {
            const int n = _wtoi(part.c_str() + 1);
            if (n >= 1 && n <= 24 && std::to_wstring(n) == part.substr(1)) {
                *vk = VK_F1 + n - 1;
                continue;
            }
        }
        if (part.starts_with(L"numpad") && part.size() == 7 &&
            part[6] >= L'0' && part[6] <= L'9') {
            *vk = VK_NUMPAD0 + (part[6] - L'0');
            continue;
        }
        auto named = std::find_if(std::begin(kKeys), std::end(kKeys),
                                  [&](const Named& k) { return part == k.name; });
        if (named == std::end(kKeys)) {
            return false;
        }
        *vk = named->vk;
    }
    if (!*vk) {
        return false;
    }
    const bool functionKey = *vk >= VK_F1 && *vk <= VK_F24;
    return (*modifiers & ~MOD_SHIFT) || functionKey;
}

