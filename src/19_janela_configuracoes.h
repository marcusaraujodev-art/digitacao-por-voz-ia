// 19_janela_configuracoes.h: a janela de configurações (todas as páginas e o assistente inicial)
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Settings window (UI thread): FlowVoice's settings (Home with the history,
// Styles, Providers, Speech, Shortcuts, General, About), drawn with
// Direct2D. Text fields are native edit controls over the drawing.

const WCHAR kSettingsClass[] = L"AIVoiceTypingSettings_" APP_ID;

constexpr UINT_PTR kSettingsTimer = 1;
// The history's "copied" tick goes back to the copy icon.
constexpr UINT_PTR kCopiedTimer = 2;
// A provider's model or address field, saved a moment after the typing.
constexpr UINT_PTR kFieldTimer = 3;
constexpr float kRailW = 224;
// The wizard's steps, and its fixed top and bottom.
constexpr int kWizardSteps = 6;
constexpr float kWizardHeadH = 84;
constexpr float kWizardFootH = 72;
constexpr float kPad = 40;
constexpr float kContentMaxW = 720;

struct SettingsPalette {
    D2D1_COLOR_F bg, surface, surface2, line, lineStrong, text, text2, text3,
        accent, accentText, onAccent, accentSoft, accentLine, danger, rail,
        railActive, hover, warn;
    // Success (the accent's text, green with a warm accent).
    D2D1_COLOR_F ok;
};

SettingsPalette SettingsDark() {
    return {Rgba(0x0B0B0C),       Rgba(0x141416),       Rgba(0x1C1C1F),
            Rgba(0xFFFFFF, 0.08f), Rgba(0xFFFFFF, 0.15f), Rgba(0xEDEDEA),
            Rgba(0xA3A39E),        Rgba(0x6D6D69),       Rgba(0xD7FF3F),
            Rgba(0xD7FF3F),        Rgba(0x0B0B0C),       Rgba(0xD7FF3F, 0.10f),
            Rgba(0xD7FF3F, 0.35f), Rgba(0xFF7A70),       Rgba(0x08080A),
            Rgba(0x19191C),        Rgba(0xFFFFFF, 0.05f), Rgba(0xFFC46B)};
}

SettingsPalette SettingsLight() {
    return {Rgba(0xF4F3EF),       Rgba(0xFBFAF7),       Rgba(0xEBEAE5),
            Rgba(0x111111, 0.09f), Rgba(0x111111, 0.17f), Rgba(0x111111),
            Rgba(0x5A5A55),        Rgba(0x8D8D87),       Rgba(0xD7FF3F),
            Rgba(0x4D6A00),        Rgba(0x0B0B0C),       Rgba(0x8DBE00, 0.14f),
            Rgba(0x5A7D00, 0.45f), Rgba(0xC73A2F),       Rgba(0xECEBE6),
            Rgba(0xFBFAF7),        Rgba(0x111111, 0.045f), Rgba(0x9A5B00)};
}

COLORREF ToColorRef(D2D1_COLOR_F c) {
    return RGB((BYTE)(c.r * 255), (BYTE)(c.g * 255), (BYTE)(c.b * 255));
}

// A see-through `c` laid over `under`, for DWM (it takes opaque colors only:
// the dark theme's faint lines would come out solid white).
COLORREF ToColorRefOver(D2D1_COLOR_F c, D2D1_COLOR_F under) {
    const float a = std::clamp(c.a, 0.0f, 1.0f);
    return ToColorRef(D2D1::ColorF(c.r * a + under.r * (1 - a), c.g * a + under.g * (1 - a),
                                   c.b * a + under.b * (1 - a)));
}

// The rail's pages, then the first-run wizard (without the rail).
enum class Page { Home, Styles, Providers, Speech, Shortcuts, General, About, Wizard };

enum class W {
    Text,
    Wrapped,
    Button,
    Toggle,
    Segment,
    Select,
    Edit,
    Card,
    Keycap,
    Chip,
    Badge,
    Hotkey,
    Divider,
    Swatch,
    // The FlowVoice mark (About).
    Mark,
    // A link with its address on the right (About).
    LinkRow,
    // Providers: a card's top (it opens the card), a mark in the header,
    // a row of a fallback order.
    ProviderHead,
    Logo,
    OrderRow,
    // The wizard: a step's name on top, the progress track, a choice's
    // radio, a provider to pick, the bar's look over a wallpaper, an
    // option's picture, the test's success.
    StepLabel,
    WizardTrack,
    Radio,
    ProviderChip,
    CapsulePreview,
    Illustration,
    Seal,
    // The color picker: saturation and brightness, and the hue.
    ColorSquare,
    HueStrip,
};

enum Act {
    ActNone,
    ActStyleUse,
    ActStyleEdit,
    ActStyleDelete,
    ActStyleNew,
    ActStyleSave,
    ActStyleCancel,
    ActStrength,
    ActTranslateTo,
    ActFillers,
    ActAskAi,
    ActWorkDictionary,
    ActProgramNames,
    ActOpenReplacements,
    ActImportSheet,
    ActRemoveCodes,
    ActRemoveReplacements,
    ActDictAdd,
    ActDictRemove,
    ActRulesToggle,
    ActRuleStyle,
    ActRuleRemove,
    ActRuleAdd,
    ActRuleSuggest,
    ActRuleNewStyle,
    ActKeySave,
    ActKeyRemove,
    ActKeyTestText,
    ActKeyTestVoice,
    ActProviderOpen,
    ActProviderHowto,
    ActOrderUp,
    ActOrderDown,
    ActWizardGo,
    ActWizardNext,
    ActWizardBack,
    ActWizardFinish,
    ActWizardPath,
    ActWizardProvider,
    ActWizardTry,
    ActWizardRedo,
    ActOpenUrl,
    ActLanguage,
    ActMic,
    ActMicFilter,
    ActPreview,
    ActHotkey,
    ActMode,
    ActTheme,
    ActPosition,
    ActAutoPaste,
    ActHistoryToggle,
    ActSaveHistory,
    ActOpenHistoryFolder,
    ActMeeting,
    ActMeetingNotice,
    ActMeetingSummary,
    ActOpenMeetingsFolder,
    ActHistoryCopy,
    ActHistoryDelete,
    ActHistoryClear,
    ActHistoryOpen,
    ActHistoryRetry,
    ActGoto,
    ActSounds,
    ActAccent,
    ActAccentCustom,
    ActWidth,
    ActGlass,
    ActGlassLight,
    ActWindowGlass,
    ActRedoStyle,
    ActRedoLang,
    ActFeedback,
    ActFeedbackLog,
    ActFeedbackLogShow,
    ActUiLanguage,
};

struct Widget {
    W kind = W::Text;
    D2D1_RECT_F r{};
    std::wstring text;
    std::wstring icon;
    int act = ActNone;
    int arg = 0;
    std::string sarg;
    bool on = false;
    bool primary = false;
    bool ghost = false;
    bool enabled = true;
    // Drawn in place, not scrolled (the wizard's top and bottom).
    bool fixed = false;
    // Button: the icon after the text.
    bool trailing = false;
    std::vector<std::wstring> options;
    // Select: each option's flag (a language code, "" = none).
    std::vector<std::string> flags;
    int selected = 0;
    float size = 14;
    DWRITE_FONT_WEIGHT weight = DWRITE_FONT_WEIGHT_NORMAL;
    bool mono = false;
    // 0 text, 1 text2, 2 text3, 3 accent text, 4 danger, 5 warn, 6 success.
    int tone = 0;
    // Edit: which field.
    std::string edit;
    ComPtr<IDWriteTextLayout> layout;
};

// A native edit control kept across rebuilds of the page (same key).
struct EditField {
    std::string key;
    HWND hwnd = nullptr;
    bool multiline = false;
    bool used = false;
    // Where it was put last, and whether it was shown.
    RECT placed{};
    bool shown = false;
};

// The interface languages for the settings' list: automatic, then each one
// with its flag, named as the lists name languages.
Widget UiLanguageSelect(const Config& c) {
    Widget select;
    select.kind = W::Select;
    select.act = ActUiLanguage;
    select.options.push_back(T(L"Automatic (Windows)", L"Automático (Windows)"));
    select.flags.push_back("");
    for (size_t i = 0; i < std::size(kUiLanguages); i++) {
        select.options.push_back(LanguageListName(kUiLanguages[i]));
        select.flags.push_back(kUiLanguages[i]);
        if (c.uiLanguage == kUiLanguages[i]) {
            select.selected = (int)i + 1;
        }
    }
    return select;
}

// The speech languages the settings offer: automatic, then every one
// Whisper knows, by name.
std::vector<std::string> SpeechLanguageChoices() {
    std::vector<std::string> codes{"auto"};
    for (std::string& code : LanguageList(false)) {
        codes.push_back(std::move(code));
    }
    return codes;
}

// The capture devices' names (for the microphone list).
std::vector<std::wstring> MicrophoneNames() {
    static const PROPERTYKEY kFriendlyName = {
        {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
    std::vector<std::wstring> names;
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDeviceCollection> devices;
    UINT count = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator),
                                (void**)enumerator.GetAddressOf())) ||
        FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                              devices.GetAddressOf())) ||
        FAILED(devices->GetCount(&count))) {
        return names;
    }
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        ComPtr<IPropertyStore> properties;
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(devices->Item(i, device.GetAddressOf())) &&
            SUCCEEDED(device->OpenPropertyStore(STGM_READ, properties.GetAddressOf())) &&
            SUCCEEDED(properties->GetValue(kFriendlyName, &value)) && value.vt == VT_LPWSTR) {
            names.push_back(value.pwszVal);
        }
        PropVariantClear(&value);
    }
    return names;
}

// A shortcut setting: 1 dictate, 2 translate, 3 Command, 4 paste again.
std::string& HotkeyField(Config& c, int which) {
    switch (which) {
        case 2: return c.translateHotkey;
        case 3: return c.commandHotkey;
        case 4: return c.pasteLastHotkey;
    }
    return c.dictateHotkey;
}

const std::string& HotkeyField(const Config& c, int which) {
    return HotkeyField(const_cast<Config&>(c), which);
}

// "Ctrl+Shift+Space" as keycaps.
std::vector<std::wstring> HotkeyParts(const std::wstring& hotkey) {
    std::vector<std::wstring> parts;
    size_t start = 0;
    while (start <= hotkey.size() && !hotkey.empty()) {
        size_t end = hotkey.find(L'+', start);
        if (end == std::wstring::npos) {
            end = hotkey.size();
        }
        std::wstring part = Trim(std::wstring_view(hotkey).substr(start, end - start));
        if (!part.empty()) {
            parts.push_back(part);
        }
        start = end + 1;
    }
    return parts;
}

// The name ParseHotkey reads for a key, or "" (not usable).
std::wstring HotkeyKeyName(UINT vk) {
    if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) {
        return std::wstring(1, (wchar_t)vk);
    }
    if (vk >= VK_F1 && vk <= VK_F24) {
        return L"F" + std::to_wstring(vk - VK_F1 + 1);
    }
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) {
        return L"Numpad" + std::to_wstring(vk - VK_NUMPAD0);
    }
    switch (vk) {
        case VK_SPACE: return L"Space";
        case VK_RETURN: return L"Enter";
        case VK_TAB: return L"Tab";
        case VK_INSERT: return L"Insert";
        case VK_DELETE: return L"Delete";
        case VK_HOME: return L"Home";
        case VK_END: return L"End";
        case VK_PRIOR: return L"PageUp";
        case VK_NEXT: return L"PageDown";
        case VK_UP: return L"Up";
        case VK_DOWN: return L"Down";
        case VK_LEFT: return L"Left";
        case VK_RIGHT: return L"Right";
        case VK_PAUSE: return L"Pause";
        case VK_SCROLL: return L"ScrollLock";
    }
    return {};
}

LRESULT CALLBACK SettingsEditProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                  UINT_PTR, DWORD_PTR) {
    // Enter in a one-line field = its button (save, add).
    if ((msg == WM_KEYDOWN || msg == WM_CHAR) && wp == VK_RETURN &&
        !(GetWindowLongPtr(hwnd, GWL_STYLE) & ES_MULTILINE)) {
        if (msg == WM_KEYDOWN) {
            PostMessage(GetParent(hwnd), WM_APP_EDIT_ENTER, (WPARAM)hwnd, 0);
        }
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, SettingsEditProc, 0);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

class SettingsWindow {
   public:
    void Open(Page page);
    void Close();
    void Release();
    HWND Hwnd() const { return m_hwnd; }
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

   private:
    LRESULT Handle(UINT msg, WPARAM wp, LPARAM lp);
    void Rebuild();
    void BuildHome(float x, float w, float& y);
    void BuildStyles(float x, float w, float& y);
    void ImportSheet();
    void BuildProviders(float x, float w, float& y);
    void BuildSpeech(float x, float w, float& y);
    void BuildShortcuts(float x, float w, float& y);
    void BuildGeneral(float x, float w, float& y);
    void BuildAbout(float x, float w, float& y);
    // Builders.
    // `maxLines` > 0: cut there with "…". `content`: the user's own text,
    // read in its own direction.
    float AddText(float x, float y, float w, const std::wstring& text, float size,
                  DWRITE_FONT_WEIGHT weight = DWRITE_FONT_WEIGHT_NORMAL, int tone = 0,
                  bool mono = false, int maxLines = 0, bool content = false);
    void AddTitle(float x, float w, float& y, const std::wstring& title,
                  const std::wstring& subtitle);
    void AddSection(float x, float w, float& y, const std::wstring& label);
    // A settings row: label and hint on the left, the control on the right.
    void AddRow(float x, float w, float& y, const std::wstring& label,
                const std::wstring& hint, Widget control, float controlW);
    Widget& AddButton(float x, float y, const std::wstring& text, int act, int arg = 0,
                      bool primary = false, PCWSTR icon = nullptr, bool ghost = false);
    void AddEdit(float x, float y, float w, float h, const std::string& key,
                 const std::wstring& placeholder, bool password = false,
                 bool multiline = false, const std::wstring& initial = L"");
    std::wstring EditText(const std::string& key);
    void SetEditText(const std::string& key, const std::wstring& text);
    void PlaceEdits();
    // Drawing.
    void Paint();
    void DrawRail();
    void DrawWidget(const Widget& w, bool hover);
    void DrawSelectPopup();
    IDWriteTextFormat* Format(float size, DWRITE_FONT_WEIGHT weight, bool mono,
                              bool wrap = false, bool icon = false);
    float TextWidth(const std::wstring& text, IDWriteTextFormat* format);
    D2D1_COLOR_F Tone(int tone) const;
    // Input.
    int HitWidget(float x, float y) const;
    int HitNav(float x, float y) const;
    int HitPopup(float x, float y) const;
    void OnClick(float x, float y);
    void Run(const Widget& w, int option = -1);
    void StartTest(const std::string& provider, bool voice, const std::string& key = {});
    void SaveFields();
    void BuildWizard(float x, float w, float& y);
    // The wizard has no rail, a fixed top and bottom.
    float RailW() const { return m_page == Page::Wizard ? 0 : kRailW; }
    float ViewTop() const { return m_page == Page::Wizard ? kWizardHeadH : 0; }
    float ViewBottomMargin() const { return m_page == Page::Wizard ? kWizardFootH : 0; }
    void FinishCapture(const std::wstring& hotkey, bool save);
    void LoadTheme();
    void UpdateFonts();
    float Dpi() const { return m_dpi / 96.0f; }

    HWND m_hwnd = nullptr;
    UINT m_dpi = 96;
    Page m_page = Page::Home;
    // The microphones, read once each time a page opens (not again at each
    // rebuild, while the window is resized say).
    std::vector<std::wstring> m_mics;
    ULONGLONG m_micsRead = 0;
    ULONGLONG m_pageStart = 0;
    SettingsPalette m_palette = SettingsDark();
    bool m_dark = true;
    // Windows' acrylic behind the window (the page drawn see-through).
    bool m_glass = false;
    std::vector<Widget> m_widgets;
    std::vector<EditField> m_edits;
    HFONT m_editFont = nullptr;
    HBRUSH m_editBrush = nullptr;
    // The window's small and big icons.
    HICON m_icons[2] = {};
    int m_hover = -1;
    int m_hoverNav = -1;
    bool m_tracking = false;
    float m_scroll = 0;
    float m_scrollTarget = 0;
    float m_contentH = 0;
    // An open list (select): the widget and the popup's place.
    int m_popup = -1;
    D2D1_RECT_F m_popupRect{};
    float m_popupScroll = 0;
    int m_popupHover = -1;
    // Which shortcut is being recorded (0 = none, else HotkeyField's).
    int m_capture = 0;
    std::wstring m_captureHint;
    // Styles page: the custom style being edited ("" = none, "new").
    std::string m_editingStyle;
    // The style picked for a new per-app rule.
    int m_ruleStyle = 0;
    // Home: the history item that's open, and the one just copied.
    UINT64 m_historyOpen = 0;
    UINT64 m_copiedId = 0;
    std::wstring m_search;
    // About: the log goes with a problem report (on by default), and its
    // preview is open.
    bool m_withLog = true;
    bool m_showLog = false;
    // Providers: the cards open (Groq at first when none is set up), the
    // ones showing how to get the key, the one a header mark scrolls to,
    // and model or address fields not saved yet.
    std::vector<std::string> m_providersOpen;
    std::vector<std::string> m_howtoOpen;
    bool m_providersInit = false;
    std::string m_revealProvider;
    bool m_fieldsDirty = false;
    // What just opened and comes in: a provider card, or "howto/" and its
    // steps.
    std::string m_detailProvider;
    // The wizard: its step (1-6), the way it moved, the path (another
    // provider than Groq) and which, and the test's success.
    int m_wizardStep = 1;
    int m_wizardDir = 1;
    bool m_wizardOther = false;
    std::string m_wizardProvider = "gemini";
    bool m_celebrated = false;
    ULONGLONG m_celebratedAt = 0;
    // Animations: a toggle or a choice that just changed slides from where
    // it was (its widget found again by act, arg and sarg after the
    // rebuild); the open list and an opened history item come in.
    struct Slide {
        int act;
        int arg;
        std::string sarg;
        float from;
        ULONGLONG start;
    };
    std::vector<Slide> m_slides;
    ULONGLONG m_popupStart = 0;
    ULONGLONG m_detailStart = 0;
    float m_detailTop = 0;
    float m_detailBottom = 0;
    float SlideAt(const Widget& w, float to) const;
    void StartSlide(const Widget& w, float from);
    void DrawLogo(std::string_view id, D2D1_RECT_F rect) {
        m_flags.DrawLogo(m_target.Get(), id, rect);
    }
    // The animations' frame timer, started only when it isn't running:
    // setting it again restarts its wait, and a mouse wheel sends messages
    // faster than that (the scroll then moved only between them).
    void Animate() {
        if (!m_animating) {
            m_animating = SetTimer(m_hwnd, kSettingsTimer, 15, nullptr) != 0;
        }
    }
    bool m_animating = false;
    // The color picker's color while it's dragged (saved on release), and
    // which part is dragged (0 none, 1 the square, 2 the hue).
    float m_pickH = 75;
    float m_pickS = 0.75f;
    float m_pickV = 1;
    int m_pickDrag = 0;
    void StartRedo(UINT64 id, const std::string& styleId, const std::string& target);
    void PickAt(float x, float y);
    ComPtr<ID2D1Factory> m_factory;
    ComPtr<IDWriteFactory> m_dwrite;
    ComPtr<ID2D1HwndRenderTarget> m_target;
    FlagPainter m_flags;
    ComPtr<ID2D1SolidColorBrush> m_brush;
    std::wstring m_textFamily;
    std::wstring m_monoFamily;
    std::wstring m_iconFamily;
    struct CachedFormat {
        float size;
        DWRITE_FONT_WEIGHT weight;
        bool mono, wrap, icon;
        ComPtr<IDWriteTextFormat> format;
    };
    std::vector<CachedFormat> m_formats;
};

// The UI thread's settings window.
SettingsWindow* g_settingsUi;

void SettingsWindow::Open(Page page) {
    // Until the wizard is done (or closed), it's what opens. It starts over
    // from the look, on the path the keys saved suggest.
    if (!CurrentConfig().onboarded) {
        page = Page::Wizard;
    }
    if (page == Page::Wizard && (m_page != Page::Wizard || !m_hwnd)) {
        const Config c = CurrentConfig();
        m_wizardStep = 1;
        m_wizardDir = 1;
        m_celebrated = false;
        m_wizardOther = false;
        for (const std::string& id : c.llmOrder) {
            if (id != "custom" && !LoadApiKey(id).empty()) {
                m_wizardOther = id != "groq";
                if (m_wizardOther) {
                    m_wizardProvider = id;
                }
                break;
            }
        }
    }
    if (m_hwnd) {
        if (page != m_page) {
            m_page = page;
            m_scroll = m_scrollTarget = 0;
            m_pageStart = GetTickCount64();
            // (The page fades in.)
            Animate();
            Rebuild();
        }
        if (IsIconic(m_hwnd)) {
            ShowWindow(m_hwnd, SW_RESTORE);
        }
        SetForegroundWindow(m_hwnd);
        return;
    }
    if (!m_factory &&
        (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, m_factory.GetAddressOf())) ||
         FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                    (IUnknown**)m_dwrite.GetAddressOf())))) {
        Log(L"Direct2D not available");
        return;
    }
    ComPtr<IDWriteFontCollection> fonts;
    m_dwrite->GetSystemFontCollection(fonts.GetAddressOf(), FALSE);
    auto pick = [&](std::initializer_list<PCWSTR> families) {
        for (PCWSTR family : families) {
            UINT32 index;
            BOOL exists = FALSE;
            if (fonts && SUCCEEDED(fonts->FindFamilyName(family, &index, &exists)) && exists) {
                return std::wstring(family);
            }
        }
        return std::wstring(L"Segoe UI");
    };
    m_textFamily = pick({L"Segoe UI Variable Text", L"Segoe UI"});
    m_monoFamily = pick({L"Cascadia Mono", L"Cascadia Code", L"Consolas"});
    m_iconFamily = pick({L"Segoe Fluent Icons", L"Segoe MDL2 Assets"});
    m_page = page;
    m_scroll = m_scrollTarget = 0;
    m_pageStart = GetTickCount64();
    POINT cursor;
    GetCursorPos(&cursor);
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    GetMonitorInfo(monitor, &info);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    const RECT& work = info.rcWork;
    // (Within the screen's work area, on a small or very scaled screen too.)
    const int w = std::min<int>(MulDiv(1040, dpiX, 96), work.right - work.left);
    const int h = std::min<int>(MulDiv(720, dpiX, 96), work.bottom - work.top);
    m_hwnd = CreateWindowEx(
        0, kSettingsClass,
        T(L"AI Voice Typing", L"Digitação por Voz com IA"),
        WS_OVERLAPPEDWINDOW, (work.left + work.right - w) / 2,
        (work.top + work.bottom - h) / 2, w, h, nullptr, nullptr, g_module, this);
    if (!m_hwnd) {
        Log(L"Settings window not created: %u", GetLastError());
        return;
    }
    g_settingsWnd = m_hwnd;
    m_dpi = GetDpiForWindow(m_hwnd);
    // FlowVoice's mark in the title bar and on the taskbar.
    m_icons[0] = MakeMarkIcon(GetSystemMetricsForDpi(SM_CXSMICON, m_dpi));
    m_icons[1] = MakeMarkIcon(GetSystemMetricsForDpi(SM_CXICON, m_dpi));
    SendMessage(m_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)m_icons[0]);
    SendMessage(m_hwnd, WM_SETICON, ICON_BIG, (LPARAM)m_icons[1]);
    LoadTheme();
    UpdateFonts();
    Rebuild();
    ShowWindow(m_hwnd, SW_SHOW);
    SetForegroundWindow(m_hwnd);
    Animate();
}

void SettingsWindow::Close() {
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
    }
}

// The Direct2D objects kept between openings.
void SettingsWindow::Release() {
    m_formats.clear();
    m_dwrite.Reset();
    m_factory.Reset();
}

void SettingsWindow::LoadTheme() {
    const Config c = CurrentConfig();
    m_dark = c.theme == "dark" || (c.theme == "system" && !SystemUsesLightTheme());
    m_palette = m_dark ? SettingsDark() : SettingsLight();
    if (const std::optional<D2D1_COLOR_F> accent = CustomAccent()) {
        const D2D1_COLOR_F text = m_dark ? *accent : ReadableOnLight(*accent);
        m_palette.accent = *accent;
        m_palette.accentText = text;
        m_palette.onAccent = OnAccent(*accent);
        m_palette.accentSoft = WithAlpha(text, m_dark ? 0.10f : 0.14f);
        m_palette.accentLine = WithAlpha(text, m_dark ? 0.35f : 0.45f);
    }
    m_palette.ok = IsWarmAccent(ParseAccent(c.accent).value_or(0))
                       ? (m_dark ? Rgba(0x62D98F) : Rgba(0x1C7A43))
                       : m_palette.accentText;
    if (m_hwnd) {
        const BOOL dark = m_dark;
        DwmSetWindowAttribute(m_hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark,
                              sizeof(dark));
        // The glass also on this window: Windows 11's acrylic behind it
        // (the page is drawn see-through over it, the cards stay solid).
        const bool wantGlass = c.windowGlass && c.overlayGlass != "solid" && GlassAvailable();
        const DWORD backdrop = wantGlass ? 3 /* DWMSBT_TRANSIENTWINDOW */ : 1 /* DWMSBT_NONE */;
        const bool wasGlass = m_glass;
        m_glass = SUCCEEDED(DwmSetWindowAttribute(m_hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */,
                                                  &backdrop, sizeof(backdrop))) &&
                  wantGlass;
        // The fields are made again for it (layered or not, see AddEdit).
        if (m_glass != wasGlass) {
            if (m_fieldsDirty) {
                SaveFields();
            }
            for (const EditField& field : m_edits) {
                DestroyWindow(field.hwnd);
            }
            m_edits.clear();
        }
        const MARGINS margins = {m_glass ? -1 : 0, m_glass ? -1 : 0, m_glass ? -1 : 0,
                                 m_glass ? -1 : 0};
        DwmExtendFrameIntoClientArea(m_hwnd, &margins);
        // The title bar as part of the window (FlowVoice's has none of
        // Windows' accent color): the rail's color, or the acrylic itself
        // with the glass; a quiet title and edge.
        const COLORREF caption =
            m_glass ? 0xFFFFFFFE /* DWMWA_COLOR_NONE */ : ToColorRef(m_palette.rail);
        const COLORREF title = ToColorRefOver(m_palette.text2, m_palette.rail);
        const COLORREF border = m_glass ? 0xFFFFFFFF /* DWMWA_COLOR_DEFAULT */
                                        : ToColorRefOver(m_palette.line, m_palette.rail);
        DwmSetWindowAttribute(m_hwnd, 35 /* DWMWA_CAPTION_COLOR */, &caption,
                              sizeof(caption));
        DwmSetWindowAttribute(m_hwnd, 36 /* DWMWA_TEXT_COLOR */, &title, sizeof(title));
        DwmSetWindowAttribute(m_hwnd, 34 /* DWMWA_BORDER_COLOR */, &border, sizeof(border));
        InvalidateRect(m_hwnd, nullptr, FALSE);
    }
    if (m_editBrush) {
        DeleteObject(m_editBrush);
    }
    m_editBrush = CreateSolidBrush(ToColorRef(m_palette.surface2));
}

void SettingsWindow::UpdateFonts() {
    if (m_editFont) {
        DeleteObject(m_editFont);
    }
    m_editFont = CreateFont(-MulDiv(14, m_dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                            CLEARTYPE_QUALITY, DEFAULT_PITCH, m_textFamily.c_str());
    for (EditField& field : m_edits) {
        SendMessage(field.hwnd, WM_SETFONT, (WPARAM)m_editFont, TRUE);
    }
}

IDWriteTextFormat* SettingsWindow::Format(float size, DWRITE_FONT_WEIGHT weight, bool mono,
                                          bool wrap, bool icon) {
    for (const CachedFormat& c : m_formats) {
        if (c.size == size && c.weight == weight && c.mono == mono && c.wrap == wrap &&
            c.icon == icon) {
            return c.format.Get();
        }
    }
    ComPtr<IDWriteTextFormat> format;
    const std::wstring& family = icon ? m_iconFamily : mono ? m_monoFamily : m_textFamily;
    // (The language picks the fallback fonts: Japanese and Chinese glyphs
    // differ.)
    if (FAILED(m_dwrite->CreateTextFormat(family.c_str(), nullptr, weight,
                                          DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                          size, UiLocaleName(), format.GetAddressOf()))) {
        return nullptr;
    }
    if (icon) {
        format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    } else if (!wrap) {
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(m_dwrite->CreateEllipsisTrimmingSign(format.Get(),
                                                           ellipsis.GetAddressOf()))) {
            format->SetTrimming(&trimming, ellipsis.Get());
        }
    }
    m_formats.push_back({size, weight, mono, wrap, icon, format});
    return format.Get();
}

float SettingsWindow::TextWidth(const std::wstring& text, IDWriteTextFormat* format) {
    ComPtr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS metrics{};
    if (!format || FAILED(m_dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), format,
                                                     4000, 200, layout.GetAddressOf())) ||
        FAILED(layout->GetMetrics(&metrics))) {
        return 0;
    }
    return std::ceil(metrics.widthIncludingTrailingWhitespace);
}

D2D1_COLOR_F SettingsWindow::Tone(int tone) const {
    switch (tone) {
        case 1: return m_palette.text2;
        case 2: return m_palette.text3;
        case 3: return m_palette.accentText;
        case 4: return m_palette.danger;
        case 5: return m_palette.warn;
        case 6: return m_palette.ok;
    }
    return m_palette.text;
}

float SettingsWindow::AddText(float x, float y, float w, const std::wstring& text, float size,
                              DWRITE_FONT_WEIGHT weight, int tone, bool mono, int maxLines,
                              bool content) {
    Widget t;
    t.kind = W::Wrapped;
    t.text = text;
    t.size = size;
    t.weight = weight;
    t.tone = tone;
    t.mono = mono;
    float h = size * 1.45f;
    if (IDWriteTextFormat* format = Format(size, weight, mono, true)) {
        m_dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), format, w, 4000,
                                   t.layout.GetAddressOf());
        if (t.layout && content) {
            t.layout->SetReadingDirection(ContentDirection(text));
        }
        DWRITE_TEXT_METRICS metrics{};
        if (t.layout && SUCCEEDED(t.layout->GetMetrics(&metrics))) {
            h = std::ceil(metrics.height);
            if (maxLines > 0 && metrics.lineCount > (UINT32)maxLines) {
                h = std::ceil(metrics.height / metrics.lineCount * maxLines);
                t.layout->SetMaxHeight(h);
                DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_WORD, 0, 0};
                ComPtr<IDWriteInlineObject> ellipsis;
                if (SUCCEEDED(m_dwrite->CreateEllipsisTrimmingSign(t.layout.Get(),
                                                                   ellipsis.GetAddressOf()))) {
                    t.layout->SetTrimming(&trimming, ellipsis.Get());
                }
            }
        }
    }
    t.r = D2D1::RectF(x, y, x + w, y + h);
    m_widgets.push_back(std::move(t));
    return h;
}

void SettingsWindow::AddTitle(float x, float w, float& y, const std::wstring& title,
                              const std::wstring& subtitle) {
    y += AddText(x, y, w, title, 26, DWRITE_FONT_WEIGHT_SEMI_BOLD) + 6;
    if (!subtitle.empty()) {
        y += AddText(x, y, std::min(w, 600.0f), subtitle, 13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
    }
    y += 22;
}

void SettingsWindow::AddSection(float x, float w, float& y, const std::wstring& label) {
    y += 14;
    std::wstring upper = label;
    CharUpperBuffW(upper.data(), (DWORD)upper.size());
    y += AddText(x, y, w, upper, 10.5f, DWRITE_FONT_WEIGHT_MEDIUM, 2, true) + 8;
}

void SettingsWindow::AddRow(float x, float w, float& y, const std::wstring& label,
                            const std::wstring& hint, Widget control, float controlW) {
    const float top = y;
    const float textW = w - controlW - 32;
    float h = AddText(x + 16, y + 12, textW, label, 14, DWRITE_FONT_WEIGHT_MEDIUM);
    if (!hint.empty()) {
        h += 2 + AddText(x + 16, y + 14 + h, textW, hint, 12.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
    }
    const float rowH = std::max(h + 24, 56.0f);
    // A short label sits in the middle of the row.
    const float center = (rowH - (h + 24)) / 2;
    for (size_t i = m_widgets.size() - (hint.empty() ? 1 : 2); i < m_widgets.size(); i++) {
        m_widgets[i].r.top += center;
        m_widgets[i].r.bottom += center;
    }
    Widget card;
    card.kind = W::Card;
    card.r = D2D1::RectF(x, top, x + w, top + rowH);
    m_widgets.insert(m_widgets.end() - (hint.empty() ? 1 : 2), card);
    const float controlH = control.kind == W::Toggle ? 22 : 32;
    control.r = D2D1::RectF(x + w - 16 - controlW, top + (rowH - controlH) / 2, x + w - 16,
                            top + (rowH + controlH) / 2);
    if (control.kind == W::Edit) {
        AddEdit(control.r.left, control.r.top, controlW, controlH, control.edit, control.text);
    } else {
        m_widgets.push_back(std::move(control));
    }
    y += rowH + 8;
}

Widget& SettingsWindow::AddButton(float x, float y, const std::wstring& text, int act, int arg,
                                  bool primary, PCWSTR icon, bool ghost) {
    Widget b;
    b.kind = W::Button;
    b.text = text;
    b.act = act;
    b.arg = arg;
    b.primary = primary;
    b.ghost = ghost;
    if (icon) {
        b.icon = icon;
    }
    const float w = TextWidth(text, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 28 +
                    (icon ? 22 : 0);
    b.r = D2D1::RectF(x, y, x + w, y + 32);
    m_widgets.push_back(std::move(b));
    return m_widgets.back();
}

void SettingsWindow::AddEdit(float x, float y, float w, float h, const std::string& key,
                             const std::wstring& placeholder, bool password, bool multiline,
                             const std::wstring& initial) {
    Widget box;
    box.kind = W::Edit;
    box.r = D2D1::RectF(x, y, x + w, y + h);
    box.edit = key;
    m_widgets.push_back(box);
    for (EditField& field : m_edits) {
        if (field.key == key) {
            field.used = true;
            return;
        }
    }
    DWORD style = WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL;
    if (password) {
        style |= ES_PASSWORD;
    }
    if (multiline) {
        style = WS_CHILD | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL;
    }
    // With the acrylic behind the window, layered at full opacity: what GDI
    // draws would otherwise come out see-through and smeared. (Only then:
    // layered child windows make the whole window slower to show.)
    HWND edit = CreateWindowEx(m_glass ? WS_EX_LAYERED : 0, L"EDIT", initial.c_str(), style, 0,
                               0, 10, 10, m_hwnd, nullptr, g_module, nullptr);
    if (!edit) {
        return;
    }
    if (m_glass) {
        SetLayeredWindowAttributes(edit, 0, 255, LWA_ALPHA);
    }
    SendMessage(edit, WM_SETFONT, (WPARAM)m_editFont, FALSE);
    SendMessage(edit, EM_SETCUEBANNER, TRUE, (LPARAM)placeholder.c_str());
    SendMessage(edit, EM_SETLIMITTEXT, multiline ? 3000 : 400, 0);
    SetWindowSubclass(edit, SettingsEditProc, 0, 0);
    m_edits.push_back({key, edit, multiline, true});
}

std::wstring SettingsWindow::EditText(const std::string& key) {
    for (const EditField& field : m_edits) {
        if (field.key == key) {
            const int length = GetWindowTextLength(field.hwnd);
            std::wstring text(length, L'\0');
            GetWindowText(field.hwnd, text.data(), length + 1);
            return text;
        }
    }
    return {};
}

void SettingsWindow::SetEditText(const std::string& key, const std::wstring& text) {
    for (const EditField& field : m_edits) {
        if (field.key == key) {
            SetWindowText(field.hwnd, text.c_str());
        }
    }
}

// The edit controls follow the drawing (scroll, page fade); hidden when
// out of view or under the open list.
void SettingsWindow::PlaceEdits() {
    RECT client;
    GetClientRect(m_hwnd, &client);
    const float scale = Dpi();
    for (EditField& field : m_edits) {
        const Widget* box = nullptr;
        for (const Widget& w : m_widgets) {
            if (w.kind == W::Edit && w.edit == field.key) {
                box = &w;
            }
        }
        if (!box) {
            ShowWindow(field.hwnd, SW_HIDE);
            field.shown = false;
            continue;
        }
        const float padX = 10;
        const float padY = field.multiline ? 8 : (box->r.bottom - box->r.top - 20) / 2;
        const int left = (int)std::lround((RailW() + box->r.left + padX) * scale);
        const int top = (int)std::lround((box->r.top - m_scroll + padY) * scale);
        const int right = (int)std::lround((RailW() + box->r.right - padX) * scale);
        const int bottom = (int)std::lround((box->r.bottom - m_scroll - padY) * scale);
        // (Shown once the page has risen into place.)
        const bool visible = top >= ViewTop() * scale &&
                             bottom <= client.bottom - ViewBottomMargin() * scale && m_popup < 0 &&
                             GetTickCount64() - m_pageStart > 300;
        // Moved only when it changed: a field moved every frame costs a
        // repaint of it and of what was under it.
        const RECT placed{left, top, right, bottom};
        if (EqualRect(&placed, &field.placed) && visible == field.shown) {
            continue;
        }
        field.placed = placed;
        field.shown = visible;
        SetWindowPos(field.hwnd, nullptr, left, top, right - left, bottom - top,
                     SWP_NOZORDER | SWP_NOACTIVATE | (visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
}

void SettingsWindow::Rebuild() {
    if (!m_hwnd) {
        return;
    }
    // (Before another page takes the fields away.)
    if (m_fieldsDirty) {
        SaveFields();
    }
    // An open list stays on its own select (a new history item, say, moves
    // the widgets around).
    std::optional<Widget> popup;
    if (m_popup >= 0 && m_popup < (int)m_widgets.size()) {
        popup = m_widgets[m_popup];
    }
    m_widgets.clear();
    for (EditField& field : m_edits) {
        field.used = false;
    }
    RECT client;
    GetClientRect(m_hwnd, &client);
    const float viewW = client.right / Dpi() - RailW();
    const float w = std::min(kContentMaxW, viewW - 2 * kPad);
    const float x = std::max(kPad, (viewW - w) / 2);
    float y = 36;
    switch (m_page) {
        case Page::Home: BuildHome(x, w, y); break;
        case Page::Styles: BuildStyles(x, w, y); break;
        case Page::Providers: BuildProviders(x, w, y); break;
        case Page::Speech: BuildSpeech(x, w, y); break;
        case Page::Shortcuts: BuildShortcuts(x, w, y); break;
        case Page::General: BuildGeneral(x, w, y); break;
        case Page::About: BuildAbout(x, w, y); break;
        case Page::Wizard: BuildWizard(x, w, y); break;
    }
    m_contentH = y + 40;
    // Fields of the previous page (or a closed editor) go.
    std::erase_if(m_edits, [](const EditField& field) {
        if (!field.used) {
            DestroyWindow(field.hwnd);
        }
        return !field.used;
    });
    const float maxScroll = std::max(0.0f, m_contentH - client.bottom / Dpi());
    m_scrollTarget = std::clamp(m_scrollTarget, 0.0f, maxScroll);
    m_scroll = std::clamp(m_scroll, 0.0f, maxScroll);
    m_popup = -1;
    for (size_t i = 0; popup && i < m_widgets.size(); i++) {
        const Widget& w = m_widgets[i];
        if (w.kind == popup->kind && w.act == popup->act && w.arg == popup->arg &&
            w.sarg == popup->sarg) {
            m_popup = (int)i;
            break;
        }
    }
    m_hover = -1;
    PlaceEdits();
    InvalidateRect(m_hwnd, nullptr, FALSE);
}

void SettingsWindow::BuildHome(float x, float w, float& y) {
    const Config c = CurrentConfig();
    const std::vector<ProviderUse> voices = UsableProviders(c, true);
    const std::vector<ProviderUse> writers = UsableProviders(c, false);
    y += AddText(x, y, w, T(L"READY TO DICTATE IN ANY APP", L"PRONTO PARA DITAR EM QUALQUER APP"),
                 10.5f, DWRITE_FONT_WEIGHT_MEDIUM, 2, true) + 14;
    // The shortcut as keycaps.
    float kx = x;
    const std::vector<std::wstring> parts = HotkeyParts(Utf8ToWide(c.dictateHotkey));
    for (size_t i = 0; i < parts.size(); i++) {
        Widget cap;
        cap.kind = W::Keycap;
        cap.text = parts[i];
        const float cw = std::max(44.0f, TextWidth(parts[i], Format(14, DWRITE_FONT_WEIGHT_MEDIUM, true)) + 26);
        cap.r = D2D1::RectF(kx, y, kx + cw, y + 40);
        m_widgets.push_back(cap);
        kx += cw + 8;
    }
    if (parts.empty()) {
        AddText(x, y + 10, w, T(L"No dictation shortcut: set one in Shortcuts.",
                                L"Sem atalho do ditado: defina um em Atalhos."), 14,
                DWRITE_FONT_WEIGHT_NORMAL, 5);
    }
    y += 40 + 22;
    y += AddText(x, y, w,
                 c.holdMode ? T(L"Hold the shortcut, speak and let go.",
                                L"Segure o atalho, fale e solte.")
                            : T(L"Press the shortcut, speak and press it again.",
                                L"Pressione o atalho, fale e pressione de novo."),
                 26, DWRITE_FONT_WEIGHT_SEMI_BOLD) + 8;
    y += AddText(x, y, std::min(w, 560.0f),
                 T(L"The text appears where the cursor is, cleaned up in your style. Esc "
                   L"cancels.",
                   L"O texto aparece onde está o cursor, limpo no seu estilo. Esc cancela."),
                 14, DWRITE_FONT_WEIGHT_NORMAL, 1) + 16;
    if (!c.translateHotkey.empty()) {
        y += AddText(x, y, w,
                     T(L"Translate: ", L"Traduzir: ") + Utf8ToWide(c.translateHotkey) +
                         L"  →  " + LanguageName(c.translateTo),
                     13, DWRITE_FONT_WEIGHT_NORMAL, 1, true) + 18;
    }
    // Voice, AI, style.
    Widget line;
    line.kind = W::Card;
    line.r = D2D1::RectF(x, y, x + w, y + 52);
    m_widgets.push_back(line);
    const std::wstring facts[3][2] = {
        {T(L"VOICE", L"VOZ"), voices.empty() ? T(L"none", L"nenhuma") : ProviderLabel(voices[0])},
        {T(L"AI", L"IA"), writers.empty() ? T(L"none", L"nenhuma") : ProviderLabel(writers[0])},
        {T(L"STYLE", L"ESTILO"), ResolveStyle(c, c.style).name},
    };
    const float colW = w / 3;
    for (int i = 0; i < 3; i++) {
        AddText(x + 16 + colW * i, y + 9, colW - 24, facts[i][0], 10, DWRITE_FONT_WEIGHT_MEDIUM,
                2, true);
        AddText(x + 16 + colW * i, y + 25, colW - 24, facts[i][1], 13, DWRITE_FONT_WEIGHT_MEDIUM,
                (i == 0 && voices.empty()) || (i == 1 && writers.empty()) ? 4 : 0);
    }
    y += 52 + 12;
    if (voices.empty()) {
        Widget warn;
        warn.kind = W::Card;
        warn.on = true;
        warn.r = D2D1::RectF(x, y, x + w, y + 64);
        m_widgets.push_back(warn);
        AddText(x + 16, y + 12, w - 180,
                T(L"No speech provider yet. Add a free key (Groq is the fastest) to transcribe "
                  L"and rewrite.",
                  L"Nenhum provedor de voz ainda. Adicione uma chave grátis (a Groq é a mais "
                  L"rápida) para transcrever e reescrever."),
                13.5f);
        AddButton(x + w - 16 - 120, y + 16, T(L"Set up", L"Configurar"), ActGoto,
                  (int)Page::Providers, true);
        y += 64 + 12;
    }
    // Today's numbers.
    const std::vector<HistoryItem> history = HistorySnapshot();
    SYSTEMTIME now;
    GetLocalTime(&now);
    int today = 0;
    unsigned words = 0;
    float spoken = 0;
    for (const HistoryItem& item : history) {
        if (!item.failed && item.time.wYear == now.wYear && item.time.wMonth == now.wMonth &&
            item.time.wDay == now.wDay) {
            today++;
            words += item.words;
            spoken += item.seconds;
        }
    }
    // Typing at ~40 words a minute, minus the time spent speaking.
    const int saved = std::max(0, (int)std::lround(words / 40.0f - spoken / 60.0f));
    const std::wstring stats[3][2] = {
        {T(L"TODAY", L"HOJE"), Printf(T(L"%d dictations", L"%d ditados"), today)},
        {T(L"WORDS", L"PALAVRAS"), std::to_wstring(words)},
        {T(L"TIME SAVED", L"TEMPO ECONOMIZADO"), Printf(T(L"~%d min", L"~%d min"), saved)},
    };
    for (int i = 0; i < 3; i++) {
        AddText(x + colW * i, y, colW - 12, stats[i][0], 10, DWRITE_FONT_WEIGHT_MEDIUM, 2, true);
        AddText(x + colW * i, y + 16, colW - 12, stats[i][1], 22, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    }
    y += 16 + 36 + 18;
    // The history (this session only).
    AddSection(x, w, y, T(L"History", L"Histórico") +
                            (history.empty() ? std::wstring() : L" · " + std::to_wstring(history.size())));
    if (!c.historyEnabled) {
        y += AddText(x, y, w, T(L"The history is off. Turn it on in General to see your "
                                L"dictations here.",
                                L"O histórico está desligado. Ative em Geral para ver seus "
                                L"ditados aqui."),
                     13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) + 8;
        return;
    }
    if (!history.empty()) {
        AddEdit(x, y, w - 110, 34, "search", T(L"Search the history", L"Buscar no histórico"),
                false, false, m_search);
        AddButton(x + w - 100, y + 1, T(L"Clear", L"Limpar"), ActHistoryClear, 0, false, L"",
                  true);
        y += 34 + 12;
    }
    const std::wstring term = Lower(Trim(m_search));
    int shown = 0;
    for (auto it = history.rbegin(); it != history.rend(); ++it) {
        const HistoryItem& item = *it;
        if (!term.empty() && Lower(item.text).find(term) == std::wstring::npos &&
            Lower(item.raw).find(term) == std::wstring::npos &&
            Lower(item.source).find(term) == std::wstring::npos) {
            continue;
        }
        shown++;
        // (A failed one has no text to redo: it doesn't open.)
        const bool open = !item.failed && m_historyOpen == item.id;
        const float top = y;
        // The whole card opens and closes it (FlowVoice's).
        Widget card;
        card.kind = W::Card;
        card.act = item.failed ? ActNone : ActHistoryOpen;
        card.sarg = std::to_string(item.id);
        card.on = open;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        // When, what was applied, where.
        std::wstring meta = RelativeTime(item.time) + L"  ·  ";
        if (item.command) {
            meta += T(L"Command", L"Comando");
        } else if (!item.target.empty()) {
            meta += Printf(T(L"Translated to %s", L"Traduzido para %s"),
                           LanguageName(item.target).c_str());
        } else {
            meta += StyleLabel(c, item.styleId);
        }
        if (!item.appName.empty()) {
            meta += L"  ·  " + item.appName;
        }
        if (!item.pasted && !item.failed) {
            meta += T(L"  ·  only copied", L"  ·  só copiado");
        }
        AddText(x + 16, y + 12, w - 120, meta, 12, DWRITE_FONT_WEIGHT_NORMAL, 2, true);
        // Copy and delete (a failed one: only delete).
        float bx = x + w - 12;
        for (int b = 0; b < (item.failed ? 1 : 2); b++) {
            Widget& button = AddButton(0, y + 6, L"", b ? ActHistoryCopy : ActHistoryDelete, 0,
                                       false, b ? L"" : L"", true);
            button.r = D2D1::RectF(bx - 32, y + 6, bx, y + 38);
            button.sarg = std::to_string(item.id);
            if (b && m_copiedId == item.id) {
                button.icon = L"";
            }
            bx -= 36;
        }
        y += 40;
        if (item.failed) {
            // Why, and the kept recording processed again (the result only
            // copied: the user is here, not in the app).
            y += AddText(x + 16, y, w - 32, item.error, 13.5f, DWRITE_FONT_WEIGHT_NORMAL, 4) + 10;
            const int kept = FailedState(item.id);
            if (kept) {
                Widget& retry = AddButton(x + 16, y,
                                          kept == 2 ? T(L"Trying again…", L"Tentando de novo…")
                                                    : T(L"Try again", L"Tentar de novo"),
                                          ActHistoryRetry, 0, true, kIconRefresh);
                retry.sarg = std::to_string(item.id);
                y += 32 + 14;
            } else {
                y += AddText(x + 16, y, w - 32,
                             T(L"The recording is no longer kept.",
                               L"A gravação não está mais guardada."),
                             13, DWRITE_FONT_WEIGHT_NORMAL, 2) + 14;
            }
            m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
            y += 8;
            continue;
        }
        // Two lines while closed, all of it open.
        y += AddText(x + 16, y, w - 32, item.text, 14, DWRITE_FONT_WEIGHT_NORMAL, 0, false,
                     open ? 0 : 2, true) + 14;
        if (open) {
            m_detailTop = y;
            auto field = [&](const std::wstring& label, const std::wstring& text) {
                y += AddText(x + 16, y, w - 32, label, 10.5f, DWRITE_FONT_WEIGHT_MEDIUM, 2, true) + 4;
                y += AddText(x + 16, y, w - 32, text, 13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1, false,
                             0, true) + 12;
            };
            if (item.command && !item.source.empty()) {
                field(T(L"SELECTED TEXT", L"TEXTO SELECIONADO"), item.source);
            }
            if (!item.raw.empty() && item.raw != item.text) {
                field(item.command ? T(L"INSTRUCTION", L"INSTRUÇÃO")
                                   : T(L"ORIGINAL TRANSCRIPT", L"TRANSCRIÇÃO ORIGINAL"),
                      item.raw);
            }
            // The facts, in a row.
            WCHAR clock[16];
            swprintf_s(clock, L"%02u:%02u", item.time.wHour, item.time.wMinute);
            WCHAR seconds[16];
            swprintf_s(seconds, L"%.1f s", item.seconds);
            const std::wstring facts[][2] = {
                {T(L"VOICE", L"VOZ"), item.voice.empty() ? L"-" : item.voice},
                {T(L"AI", L"IA"), item.provider.empty() ? T(L"no AI", L"sem IA") : item.provider},
                {T(L"DURATION", L"DURAÇÃO"), seconds},
                {T(L"TIME", L"HORA"), clock},
            };
            const float factW = (w - 32) / 4;
            float factH = 0;
            for (int i = 0; i < 4; i++) {
                AddText(x + 16 + factW * i, y, factW - 8, facts[i][0], 10, DWRITE_FONT_WEIGHT_MEDIUM,
                        2, true);
                factH = std::max(factH, 16 + AddText(x + 16 + factW * i, y + 16, factW - 8,
                                                     facts[i][1], 12.5f, DWRITE_FONT_WEIGHT_NORMAL,
                                                     0, true));
            }
            y += factH + 14;
            // Redo it from the original, in another style or language: a
            // choice redoes it at once.
            y += AddText(x + 16, y, w - 32, T(L"REDO FROM THE ORIGINAL", L"REFAZER DO ORIGINAL"),
                         10.5f, DWRITE_FONT_WEIGHT_MEDIUM, 2, true) + 8;
            std::vector<std::pair<std::wstring, std::string>> choices;
            if (item.command) {
                choices.push_back({T(L"Another version", L"Outra versão"), "command"});
            }
            for (const StyleView& style : AllStyles(c)) {
                choices.push_back({style.name, style.id});
            }
            float rx = x + 16;
            for (const auto& [label, styleId] : choices) {
                const float bw =
                    TextWidth(label, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 28;
                if (rx > x + 16 && rx + bw > x + w - 16) {
                    rx = x + 16;
                    y += 40;
                }
                Widget& chip = AddButton(rx, y, label, ActRedoStyle, 0, item.styleId == styleId);
                chip.sarg = std::to_string(item.id) + "|" + styleId;
                rx = chip.r.right + 6;
            }
            y += 40;
            Widget language;
            language.kind = W::Select;
            language.act = ActRedoLang;
            language.sarg = std::to_string(item.id);
            language.options.push_back(T(L"No translation", L"Sem tradução"));
            language.flags.push_back("");
            const std::vector<std::string> targets = LanguageList(true);
            for (size_t i = 0; i < targets.size(); i++) {
                language.options.push_back(LanguageListName(targets[i]));
                language.flags.push_back(targets[i]);
                if (item.target == targets[i]) {
                    language.selected = (int)i + 1;
                }
            }
            language.r = D2D1::RectF(x + 16, y, x + 16 + 260, y + 32);
            m_widgets.push_back(std::move(language));
            y += 32 + 10;
            AcquireSRWLockShared(&g_redoLock);
            const bool mine = g_redoId == item.id;
            const std::wstring status = !mine          ? std::wstring()
                                        : g_redoRunning ? T(L"Redoing…", L"Refazendo…")
                                                        : g_redoText;
            const bool failed = mine && !g_redoRunning && !g_redoOk;
            ReleaseSRWLockShared(&g_redoLock);
            if (!status.empty()) {
                y += AddText(x + 16, y, w - 32, status, 13, DWRITE_FONT_WEIGHT_MEDIUM,
                             failed ? 4 : 6) + 6;
            }
            y += 8;
            m_detailBottom = y;
        }
        m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
        y += 8;
    }
    if (history.empty()) {
        y += AddText(x, y, w, T(L"Nothing dictated yet", L"Nada ditado ainda"), 16,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD) + 6;
        y += AddText(x, y, std::min(w, 560.0f),
                     T(L"Click any text field, press the shortcut, speak and press it again. "
                       L"This session's dictations show up here (kept only in memory).",
                       L"Clique em qualquer campo de texto, pressione o atalho, fale e "
                       L"pressione de novo. Os ditados desta sessão aparecem aqui (só na "
                       L"memória)."),
                     13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
    } else if (!shown) {
        y += AddText(x, y, w, T(L"Nothing found.", L"Nada encontrado."), 13.5f,
                     DWRITE_FONT_WEIGHT_NORMAL, 1);
    }
}

// "Importar planilha...": escolhe o arquivo, reconhece o tipo (códigos,
// substituições ou estilos) e aplica. O resultado aparece numa mensagem.
void SettingsWindow::ImportSheet() {
    ComPtr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&dialog)))) {
        return;
    }
    const COMDLG_FILTERSPEC filters[] = {
        {T(L"CSV spreadsheet or text", L"Planilha CSV ou texto"), L"*.csv;*.txt"},
        {T(L"All files", L"Todos os arquivos"), L"*.*"},
    };
    dialog->SetFileTypes(ARRAYSIZE(filters), filters);
    dialog->SetTitle(T(L"Import spreadsheet", L"Importar planilha"));
    ComPtr<IShellItem> item;
    PWSTR chosen = nullptr;
    if (dialog->Show(m_hwnd) != S_OK || FAILED(dialog->GetResult(&item)) ||
        FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &chosen))) {
        return;
    }
    const std::wstring path = chosen;
    CoTaskMemFree(chosen);
    std::wstring error;
    const Sheet sheet = ReadSheet(path, &error);
    std::wstring message;
    bool ok = sheet.kind != SheetKind::None;
    if (sheet.kind == SheetKind::Codes || sheet.kind == SheetKind::Replacements) {
        ok = SaveSheet(sheet, &error);
        if (ok) {
            message = std::to_wstring(sheet.rows.size()) +
                      (sheet.kind == SheetKind::Codes
                           ? T(L" codes imported.", L" códigos importados.")
                           : T(L" replacements imported.", L" substituições importadas."));
            // Quem importa quer usar: as listas ficam ligadas.
            if (!CurrentConfig().workDictionary) {
                UpdateConfig([](Config& c) { c.workDictionary = true; });
            }
        }
    } else if (sheet.kind == SheetKind::Styles) {
        size_t added = 0;
        size_t updated = 0;
        size_t full = 0;
        UpdateConfig([&](Config& c) {
            for (const ImportedStyle& s : sheet.styles) {
                const std::string name = WideToUtf8(s.name);
                const std::string description = WideToUtf8(s.description);
                const std::string prompt = WideToUtf8(s.prompt);
                // Um estilo com o mesmo nome é atualizado, não duplicado.
                auto same = std::find_if(c.customStyles.begin(), c.customStyles.end(),
                                         [&](const CustomStyle& x) { return x.name == name; });
                if (same != c.customStyles.end()) {
                    same->description = description;
                    same->prompt = prompt;
                    same->codeNames = s.codeNames;
                    updated++;
                } else if (c.customStyles.size() < kCustomStylesMax) {
                    c.customStyles.push_back(
                        {NewCustomStyleId(c), name, description, prompt, s.codeNames});
                    added++;
                } else {
                    full++;
                }
            }
        });
        message = std::to_wstring(added) + T(L" styles added", L" estilos adicionados") +
                  (updated ? L", " + std::to_wstring(updated) +
                                 T(L" updated", L" atualizados")
                           : L"") +
                  L". " +
                  T(L"Choose it in Styles to use it.", L"Escolha em Estilos para usar.");
        if (full) {
            message += L"\n" + std::to_wstring(full) +
                       T(L" left out: the limit of custom styles was reached.",
                         L" ficaram de fora: o limite de estilos personalizados foi atingido.");
        }
    }
    MessageBox(m_hwnd, (ok ? message : error).c_str(),
               T(L"Import spreadsheet", L"Importar planilha"),
               MB_OK | (ok ? MB_ICONINFORMATION : MB_ICONWARNING));
}

void SettingsWindow::BuildStyles(float x, float w, float& y) {
    const Config c = CurrentConfig();
    AddTitle(x, w, y, T(L"Styles", L"Estilos"),
             T(L"How your speech is rewritten. You can switch styles on the card after it "
               L"pastes.",
               L"Como o texto é reescrito. Dá para trocar de estilo no próprio card depois de "
               L"colar."));
    for (const StyleView& style : AllStyles(c)) {
        const bool active = c.style == style.id;
        if (m_editingStyle == style.id) {
            continue;
        }
        const float top = y;
        Widget card;
        card.kind = W::Card;
        card.on = active;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        IDWriteTextFormat* nameFont = Format(15, DWRITE_FONT_WEIGHT_SEMI_BOLD, false);
        const float nameW = TextWidth(style.name, nameFont);
        Widget name;
        name.kind = W::Text;
        name.text = style.name;
        name.size = 15;
        name.weight = DWRITE_FONT_WEIGHT_SEMI_BOLD;
        name.r = D2D1::RectF(x + 16, y + 14, x + 16 + nameW, y + 34);
        m_widgets.push_back(name);
        Widget badge;
        badge.kind = W::Badge;
        badge.text = style.kind == StyleKind::Llm ? T(L"AI", L"IA") : T(L"no AI", L"sem IA");
        badge.on = style.kind == StyleKind::Llm;
        const float bw = TextWidth(badge.text, Format(11, DWRITE_FONT_WEIGHT_MEDIUM, true)) + 14;
        badge.r = D2D1::RectF(x + 26 + nameW, y + 15, x + 26 + nameW + bw, y + 33);
        m_widgets.push_back(badge);
        if (!style.builtin) {
            Widget tag = badge;
            tag.text = T(L"custom", L"personalizado");
            tag.on = false;
            const float tw = TextWidth(tag.text, Format(11, DWRITE_FONT_WEIGHT_MEDIUM, true)) + 14;
            tag.r = D2D1::RectF(badge.r.right + 6, y + 15, badge.r.right + 6 + tw, y + 33);
            m_widgets.push_back(tag);
        }
        float h = 40;
        if (!style.description.empty()) {
            h += AddText(x + 16, y + 40, w - 200, style.description, 13, DWRITE_FONT_WEIGHT_NORMAL, 1);
        }
        float bx = x + w - 16;
        if (active) {
            Widget pill;
            pill.kind = W::Badge;
            pill.on = true;
            pill.text = T(L"Active", L"Ativo");
            pill.r = D2D1::RectF(bx - 70, y + 14, bx, y + 40);
            m_widgets.push_back(pill);
            bx -= 78;
        } else {
            Widget& use = AddButton(0, y + 12, T(L"Use", L"Usar"), ActStyleUse);
            const float uw = use.r.right - use.r.left;
            use.r.left = bx - uw;
            use.r.right = bx;
            use.sarg = style.id;
            bx -= uw + 6;
        }
        if (!style.builtin) {
            for (int b = 0; b < 2; b++) {
                Widget& button = AddButton(0, y + 12, L"", b ? ActStyleDelete : ActStyleEdit, 0,
                                           false, b ? L"" : L"", true);
                button.r.left = bx - 32;
                button.r.right = bx;
                button.sarg = style.id;
                bx -= 36;
            }
        }
        if (style.id == "prompt") {
            // The Prompt style's intensity.
            Widget segment;
            segment.kind = W::Segment;
            segment.act = ActStrength;
            segment.options = {T(L"Light", L"Fraca"), T(L"Medium", L"Média"),
                               T(L"Strong", L"Forte")};
            segment.selected = c.promptStrength == "light" ? 0 : c.promptStrength == "strong" ? 2 : 1;
            segment.r = D2D1::RectF(x + 16, y + h + 8, x + 16 + 270, y + h + 40);
            m_widgets.push_back(segment);
            h += 48;
        }
        y += h + 14;
        m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
        y += 10;
    }
    // A custom style: new, or the one being edited.
    if (!m_editingStyle.empty()) {
        const float top = y;
        Widget card;
        card.kind = W::Card;
        card.on = true;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        y += 14;
        y += AddText(x + 16, y, w - 32, m_editingStyle == "new" ? T(L"New style", L"Novo estilo")
                                                                : T(L"Edit style", L"Editar estilo"),
                     15, DWRITE_FONT_WEIGHT_SEMI_BOLD) + 10;
        AddEdit(x + 16, y, w - 32, 34, "style-name", T(L"Name", L"Nome"));
        y += 42;
        AddEdit(x + 16, y, w - 32, 34, "style-description",
                T(L"Description (optional)", L"Descrição (opcional)"));
        y += 42;
        y += AddText(x + 16, y, w - 32,
                     T(L"Instruction for the AI. Describe how the text should turn out; the "
                       L"transcript is sent with it.",
                       L"Instrução para a IA. Descreva como o texto deve ficar; a transcrição "
                       L"é enviada junto."),
                     12.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) + 6;
        AddEdit(x + 16, y, w - 32, 120, "style-prompt", L"", false, true);
        y += 128;
        AddButton(x + 16, y, T(L"Save", L"Salvar"), ActStyleSave, 0, true);
        AddButton(x + 110, y, T(L"Cancel", L"Cancelar"), ActStyleCancel);
        y += 32 + 16;
        m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
        y += 10;
    } else if (c.customStyles.size() < kCustomStylesMax) {
        AddButton(x, y, T(L"New style", L"Novo estilo"), ActStyleNew, 0, false, L"");
        y += 32 + 12;
    }
    // Translation.
    AddSection(x, w, y, T(L"Translation", L"Tradução"));
    Widget target;
    target.kind = W::Select;
    target.act = ActTranslateTo;
    const std::vector<std::string> targets = LanguageList(true);
    for (size_t i = 0; i < targets.size(); i++) {
        target.options.push_back(LanguageListName(targets[i]));
        target.flags.push_back(targets[i]);
        if (c.translateTo == targets[i]) {
            target.selected = (int)i;
        }
    }
    AddRow(x, w, y, T(L"Default target language", L"Idioma de destino padrão"),
           T(L"Used by the translation shortcut. The result card can pick another one.",
             L"Usado pelo atalho de tradução. Também dá para escolher outro no card do "
             L"resultado."),
           target, 220);
    // Clean-up.
    AddSection(x, w, y, T(L"Clean-up", L"Limpeza"));
    Widget fillers;
    fillers.kind = W::Toggle;
    fillers.act = ActFillers;
    fillers.on = c.removeFillers;
    AddRow(x, w, y, T(L"Remove fillers (uh, um…)", L"Remover vícios de linguagem (né, tipo, hã…)"),
           T(L"Takes them out before the AI (fewer tokens) and in the styles without AI.",
             L"Tira as muletas antes de enviar para a IA (economiza tokens) e também nos "
             L"estilos sem IA."),
           fillers, 44);
    // Dictionary.
    AddSection(x, w, y, T(L"Dictionary", L"Dicionário"));
    y += AddText(x, y, w, T(L"Names, brands and technical terms written your way (used only by "
                            L"the AI).",
                            L"Nomes, marcas e termos técnicos escritos do seu jeito (usados só "
                            L"pela IA)."),
                 13, DWRITE_FONT_WEIGHT_NORMAL, 1) + 4;
    // Substituições: "ouvido = correto" vira troca feita pelo próprio app.
    y += AddText(x, y, w,
                 T(L"To swap a word for another, write \"heard = correct\" (e.g. uatsap = "
                   L"WhatsApp): the app swaps it itself, also in the styles without AI. A list "
                   L"for a whole team: Imported lists, below.",
                   L"Para trocar uma palavra por outra, escreva \"ouvido = correto\" (ex.: "
                   L"uatsap = WhatsApp): o próprio app troca, também nos estilos sem IA. Lista "
                   L"para uma equipe toda: Listas importadas, abaixo."),
                 12.5f, DWRITE_FONT_WEIGHT_NORMAL, 2) + 10;
    float cx = x;
    for (size_t i = 0; i < c.dictionary.size(); i++) {
        Widget chip;
        chip.kind = W::Chip;
        chip.text = Utf8ToWide(c.dictionary[i]);
        chip.act = ActDictRemove;
        chip.arg = (int)i;
        const float cw = TextWidth(chip.text, Format(13, DWRITE_FONT_WEIGHT_NORMAL, false)) + 46;
        if (cx > x && cx + cw > x + w) {
            cx = x;
            y += 36;
        }
        chip.r = D2D1::RectF(cx, y, cx + cw, y + 30);
        m_widgets.push_back(chip);
        cx += cw + 8;
    }
    if (!c.dictionary.empty()) {
        y += 40;
    }
    AddEdit(x, y, w - 120, 34, "dict", T(L"Add a term…", L"Adicionar termo…"));
    AddButton(x + w - 110, y + 1, T(L"Add", L"Adicionar"), ActDictAdd, 0, false, L"");
    y += 34 + 8;
    // Listas importadas: catálogo de códigos e substituições, de planilhas. O
    // app não traz nenhuma: cada pessoa ou equipe importa as suas.
    AddSection(x, w, y, T(L"Imported lists", L"Listas importadas"));
    {
        const std::shared_ptr<const WordLists> lists = CurrentLists();
        const bool hasCodes = !lists->programs.empty();
        const bool hasReplacements = !lists->replacements.empty() || !lists->aliases.empty();
        y += AddText(x, y, w,
                     T(L"Import spreadsheets saved as CSV: a code catalog (code;name, like a "
                       L"system's programs), replacements (heard;correct) or styles "
                       L"(Style;Description;Instruction;Code names). The app recognizes which "
                       L"one it is.",
                       L"Importe planilhas salvas como CSV: catálogo de códigos (código;nome, "
                       L"como os programas de um sistema), substituições (ouvido;correto) ou "
                       L"estilos (Estilo;Descrição;Instrução;Nome dos códigos). O app reconhece "
                       L"qual é."),
                     12.5f, DWRITE_FONT_WEIGHT_NORMAL, 2) + 10;
        AddButton(x, y, T(L"Import spreadsheet...", L"Importar planilha..."), ActImportSheet, 0,
                  true);
        y += 32 + 14;
        if (hasCodes || hasReplacements) {
            std::wstring status;
            if (hasCodes) {
                status += std::to_wstring(lists->programs.size()) + T(L" codes", L" códigos");
            }
            if (hasReplacements) {
                status += (status.empty() ? L"" : L", ") +
                          std::to_wstring(lists->replacements.size() + lists->aliases.size()) +
                          T(L" replacements", L" substituições");
            }
            Widget work;
            work.kind = W::Toggle;
            work.act = ActWorkDictionary;
            work.on = c.workDictionary;
            AddRow(x, w, y, T(L"Use the imported lists", L"Usar as listas importadas"),
                   status + T(L". Turn off to dictate without them (the code \"ab 123\" "
                              L"becomes AB0123 only with them on).",
                              L". Desligue para ditar sem elas (o código \"ab 123\" só vira "
                              L"AB0123 com elas ligadas)."),
                   work, 44);
        }
        if (c.workDictionary && hasCodes) {
            Widget names;
            names.kind = W::Toggle;
            names.act = ActProgramNames;
            names.on = g_programNames;
            AddRow(x, w, y, T(L"Write the code's name", L"Escrever o nome do código"),
                   T(L"\"AB0123 - Name\" in every dictation (imported styles can ask for it "
                     L"on their own).",
                     L"\"AB0123 - Nome\" em todo ditado (estilos importados podem pedir "
                     L"sozinhos)."),
                   names, 44);
        }
        float bx = x;
        auto button = [&](PCWSTR en, PCWSTR pt, int act) {
            const Widget& b = AddButton(bx, y, T(en, pt), act);
            bx = b.r.right + 8;
        };
        if (hasCodes && lists->programsPath == ImportedListPath(kProgramsFile)) {
            button(L"Remove codes", L"Remover códigos", ActRemoveCodes);
        }
        if (hasReplacements) {
            button(L"Open replacements", L"Abrir substituições", ActOpenReplacements);
            if (lists->replacementsPath == ImportedListPath(kReplacementsFile)) {
                button(L"Remove replacements", L"Remover substituições", ActRemoveReplacements);
            }
        }
        if (bx > x) {
            y += 32 + 12;
        }
    }
    // Com IA ou sem IA: escolhido na cápsula enquanto fala.
    AddSection(x, w, y, T(L"With or without AI", L"Com IA ou sem IA"));
    Widget askAi;
    askAi.kind = W::Toggle;
    askAi.act = ActAskAi;
    askAi.on = c.askAi;
    AddRow(x, w, y, T(L"Choose while dictating", L"Escolher ao ditar"),
           T(L"The capsule shows \"With AI\" and \"Without AI\" while you speak (Tab "
             L"switches). Without AI, the text doesn't go to the AI that rewrites it; the audio "
             L"still goes to the transcription provider.",
             L"A cápsula mostra \"Com IA\" e \"Sem IA\" enquanto você fala (Tab alterna). "
             L"Sem IA, o texto não vai para a IA que reescreve; o áudio ainda vai para o "
             L"provedor de transcrição."),
           askAi, 44);
    // Per-app styles.
    AddSection(x, w, y, T(L"Styles per app", L"Estilos por aplicativo"));
    Widget rules;
    rules.kind = W::Toggle;
    rules.act = ActRulesToggle;
    rules.on = c.appStylesEnabled;
    AddRow(x, w, y, T(L"Use a style per app", L"Usar um estilo por aplicativo"),
           T(L"Dictating into one of these apps uses its style instead of the active one.",
             L"Ditando num destes apps, o estilo dele é usado no lugar do ativo."),
           rules, 44);
    const std::vector<StyleView> styles = AllStyles(c);
    std::vector<std::wstring> styleNames;
    for (const StyleView& s : styles) {
        styleNames.push_back(s.name);
    }
    for (size_t i = 0; i < c.appStyles.size(); i++) {
        Widget card;
        card.kind = W::Card;
        card.r = D2D1::RectF(x, y, x + w, y + 52);
        m_widgets.push_back(card);
        AddText(x + 16, y + 16, w - 330, FriendlyAppName(Utf8ToWide(c.appStyles[i].app)), 14,
                DWRITE_FONT_WEIGHT_MEDIUM);
        Widget select;
        select.kind = W::Select;
        select.act = ActRuleStyle;
        select.arg = (int)i;
        select.options = styleNames;
        for (size_t s = 0; s < styles.size(); s++) {
            if (styles[s].id == c.appStyles[i].style) {
                select.selected = (int)s;
            }
        }
        select.r = D2D1::RectF(x + w - 16 - 40 - 220, y + 10, x + w - 16 - 40, y + 42);
        m_widgets.push_back(select);
        Widget& remove = AddButton(0, y + 10, L"", ActRuleRemove, (int)i, false, L"", true);
        remove.r = D2D1::RectF(x + w - 16 - 32, y + 10, x + w - 16, y + 42);
        y += 52 + 8;
    }
    AddEdit(x, y, w - 120 - 230, 34, "rule-app",
            T(L"App (for example outlook or slack)", L"App (por exemplo outlook ou slack)"));
    Widget newStyle;
    newStyle.kind = W::Select;
    newStyle.act = ActRuleNewStyle;
    newStyle.options = styleNames;
    newStyle.selected = std::min<int>(m_ruleStyle, (int)styleNames.size() - 1);
    newStyle.r = D2D1::RectF(x + w - 110 - 230, y + 1, x + w - 120, y + 33);
    m_widgets.push_back(newStyle);
    AddButton(x + w - 110, y + 1, T(L"Add", L"Adicionar"), ActRuleAdd, 0, false, L"");
    y += 34 + 10;
    // The apps dictated into lately, one click away.
    std::vector<std::wstring> recent;
    for (const HistoryItem& item : HistorySnapshot()) {
        const std::wstring id = item.appId;
        if (!id.empty() && std::find(recent.begin(), recent.end(), id) == recent.end() &&
            std::none_of(c.appStyles.begin(), c.appStyles.end(),
                         [&](const AppRule& r) { return Utf8ToWide(r.app) == id; })) {
            recent.push_back(id);
        }
    }
    float rx = x;
    for (size_t i = 0; i < recent.size() && i < 8; i++) {
        Widget chip;
        chip.kind = W::Chip;
        chip.on = true;
        chip.text = L"+ " + FriendlyAppName(recent[i]);
        chip.act = ActRuleSuggest;
        chip.sarg = WideToUtf8(recent[i]);
        const float cw = TextWidth(chip.text, Format(13, DWRITE_FONT_WEIGHT_NORMAL, false)) + 24;
        chip.r = D2D1::RectF(rx, y, rx + cw, y + 30);
        m_widgets.push_back(chip);
        rx += cw + 8;
    }
    if (!recent.empty()) {
        y += 40;
    }
}

// FlowVoice's words for each provider: what it is, its badges (2 filled,
// 1 accent, 0 plain), how to get the key and a note.
struct ProviderTexts {
    std::wstring description;
    std::vector<std::pair<std::wstring, int>> badges;
    std::vector<std::wstring> steps;
    std::wstring note;
};

ProviderTexts TextsOf(std::string_view id) {
    if (id == "groq") {
        return {T(L"Very fast transcription and text. The free tier covers ~8h of audio per day.",
                  L"Transcrição e texto muito rápidos. O plano grátis cobre ~8h de áudio por dia."),
                {{T(L"Recommended", L"Recomendado"), 2}, {T(L"Free", L"Grátis"), 1}},
                {T(L"Open the Groq console and sign in with Google or GitHub.",
                   L"Abra o console da Groq e entre com Google ou GitHub."),
                 T(L"Click “Create API Key” and give it any name.",
                   L"Clique em “Create API Key” e dê um nome qualquer."),
                 T(L"Copy the key (it starts with gsk_). It is shown only once!",
                   L"Copie a chave (começa com gsk_). Ela só aparece uma vez!"),
                 T(L"Paste it here and save: it's tested at once.",
                   L"Cole aqui e salve: ela é testada na hora.")},
                {}};
    }
    if (id == "gemini") {
        return {T(L"Google's AI with a generous free tier. Also transcribes audio.",
                  L"IA do Google com plano grátis generoso. Também transcreve áudio."),
                {{T(L"Free", L"Grátis"), 1}},
                {T(L"Open Google AI Studio and sign in with your Google account.",
                   L"Abra o Google AI Studio e entre com sua conta Google."),
                 T(L"Click “Create API key”.", L"Clique em “Create API key”."),
                 T(L"Pick an existing project or create a new one.",
                   L"Escolha um projeto existente ou crie um novo."),
                 T(L"Copy the key (starts with AIza) and paste it here.",
                   L"Copie a chave (começa com AIza) e cole aqui.")},
                T(L"On the free tier Google may use the data you send to improve its products.",
                  L"No plano grátis o Google pode usar os dados enviados para melhorar os produtos "
                  L"dele.")};
    }
    if (id == "openrouter") {
        return {T(L"Access to dozens of models; the ones ending in :free cost nothing.",
                  L"Acesso a dezenas de modelos; os que terminam em :free não custam nada."),
                {{T(L"Free models", L"Modelos grátis"), 1}},
                {T(L"Open OpenRouter and sign in (Google, GitHub or email).",
                   L"Abra o OpenRouter e entre (Google, GitHub ou e-mail)."),
                 T(L"Click “Create Key” and name it. The credit limit is optional.",
                   L"Clique em “Create Key” e dê um nome. O limite de crédito é opcional."),
                 T(L"Copy the key (starts with sk-or-) and paste it here.",
                   L"Copie a chave (começa com sk-or-) e cole aqui.")},
                T(L":free models are limited to 50 requests per day without credits on the "
                  L"account.",
                  L"Modelos :free têm limite de 50 pedidos por dia sem créditos na conta.")};
    }
    if (id == "mistral") {
        return {T(L"European AI with a free tier, no card required. Voxtral transcribes really "
                  L"well.",
                  L"IA europeia com plano gratuito sem cartão. Voxtral transcreve muito bem."),
                {{T(L"Free, no card", L"Grátis, sem cartão"), 1}},
                {T(L"Open the Mistral console and create your account.",
                   L"Abra o console da Mistral e crie sua conta."),
                 T(L"Choose the free plan (Experiment): no card needed.",
                   L"Escolha o plano gratuito (Experiment): não pede cartão."),
                 T(L"Go to “API Keys” and click “Create new key”.",
                   L"Vá em “API Keys” e clique em “Create new key”."),
                 T(L"Copy the key and paste it here.", L"Copie a chave e cole aqui.")},
                {}};
    }
    if (id == "openai") {
        return {T(L"OpenAI models. Paid: you need to add credit to the account.",
                  L"Modelos da OpenAI. Pago: é preciso adicionar crédito na conta."),
                {{T(L"Paid", L"Pago"), 0}},
                {T(L"Open the OpenAI platform and sign in.", L"Abra a plataforma da OpenAI e entre."),
                 T(L"Add credit under Billing (the key won't work without it).",
                   L"Adicione crédito em Billing (sem crédito a chave não funciona)."),
                 T(L"Under API keys, click “Create new secret key”.",
                   L"Em API keys, clique em “Create new secret key”."),
                 T(L"Copy the key (starts with sk-) and paste it here.",
                   L"Copie a chave (começa com sk-) e cole aqui.")},
                {}};
    }
    return {T(L"Any server with an OpenAI-style API over https (vLLM, Together, DeepSeek…), for "
              L"the text.",
              L"Qualquer servidor com API no formato da OpenAI por https (vLLM, Together, "
              L"DeepSeek…), para o texto."),
            {},
            {T(L"Enter the API base URL (it starts with https:// and ends with /v1).",
               L"Informe o endereço base da API (começa com https:// e termina em /v1)."),
             T(L"Enter the exact model name.", L"Informe o nome exato do modelo."),
             T(L"Paste the key, if the server requires one.", L"Cole a chave, se o servidor exigir.")},
            {}};
}

// The fields saved as they're typed: providers' models and address, the
// wizard's name.
bool IsTypedField(std::string_view key) {
    return key.starts_with("model-") || key.starts_with("stt-") || key.starts_with("base-") ||
           key == "wizard-name";
}

void SettingsWindow::BuildProviders(float x, float w, float& y) {
    const Config c = CurrentConfig();
    AddTitle(x, w, y, T(L"Providers", L"Provedores"),
             T(L"Paste a key and you're done. All of them have a free tier except OpenAI. Add "
               L"more than one: if one fails, the next one is used.",
               L"Cole uma chave e pronto. Todos têm plano gratuito, menos a OpenAI. Cadastre mais "
               L"de um: se um falhar, o próximo é usado."));
    // Each provider's keys (decrypted once for the page).
    std::vector<std::pair<std::string, std::vector<std::string>>> keys;
    for (const char* id : kProviderIds) {
        keys.push_back({id, SplitKeys(LoadApiKey(id))});
    }
    auto keysOf = [&](std::string_view id) -> const std::vector<std::string>& {
        for (const auto& [name, list] : keys) {
            if (name == id) {
                return list;
            }
        }
        return keys.front().second;
    };
    // Ready for the text or the voice: a key, or (OpenAI-compatible) an
    // https address and a model.
    auto ready = [&](const std::string& id, bool speech) {
        if (id == "custom") {
            const Config::ProviderModels m = ModelsOf(c, id);
            return !speech && m.baseUrl.starts_with("https://") &&
                   !Trim(Utf8ToWide(m.model)).empty();
        }
        return !keysOf(id).empty();
    };
    if (!m_providersInit) {
        m_providersInit = true;
        if (std::none_of(std::begin(kProviderIds), std::end(kProviderIds),
                         [&](const char* id) { return ready(id, false); })) {
            m_providersOpen = {"groq"};
        }
    }
    // The section, with the marks of the ones working now on its right
    // (FlowVoice's header): a click goes to its card.
    const float sectionTop = y;
    AddSection(x, w, y, T(L"Text and voice", L"Texto e voz"));
    std::vector<std::string> active;
    for (const auto& [order, speech] : {std::pair{&c.llmOrder, false}, std::pair{&c.sttOrder, true}}) {
        for (const std::string& id : *order) {
            if (ready(id, speech) && std::find(active.begin(), active.end(), id) == active.end()) {
                active.push_back(id);
            }
        }
    }
    // (The first one on top.)
    for (size_t i = active.size(); i-- > 0;) {
        Widget logo;
        logo.kind = W::Logo;
        logo.act = ActProviderOpen;
        logo.arg = 1;
        logo.sarg = active[i];
        const float lx = x + w - 24 - (active.size() - 1 - i) * 18;
        logo.r = D2D1::RectF(lx, sectionTop + 6, lx + 24, sectionTop + 30);
        m_widgets.push_back(std::move(logo));
    }
    y += 6;
    AcquireSRWLockShared(&g_keyTestLock);
    const std::string testedProvider = g_keyTestProvider;
    const std::wstring testResult = g_keyTestRunning ? T(L"Testing…", L"Testando…") : g_keyTestText;
    const bool testOk = g_keyTestOk;
    ReleaseSRWLockShared(&g_keyTestLock);
    for (const char* idText : kProviderIds) {
        const std::string id = idText;
        const ProviderSpec* spec = FindProvider(id);
        const ProviderTexts texts = TextsOf(id);
        const std::vector<std::string>& saved = keysOf(id);
        const bool configured = ready(id, false);
        const bool open =
            std::find(m_providersOpen.begin(), m_providersOpen.end(), id) != m_providersOpen.end();
        const bool speech = spec && spec->sttModel[0];
        const float top = y;
        Widget card;
        card.kind = W::Card;
        card.on = configured;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        // The top: mark, name, badges, status; it opens and closes the card.
        Widget head;
        head.kind = W::ProviderHead;
        head.act = ActProviderOpen;
        head.sarg = id;
        head.on = configured && !saved.empty();
        head.selected = open;
        head.r = D2D1::RectF(x, y, x + w, y + 60);
        m_widgets.push_back(head);
        if (m_revealProvider == id) {
            m_scrollTarget = std::max(0.0f, top - 120);
            m_revealProvider.clear();
        }
        Widget name;
        name.kind = W::Text;
        name.text = ProviderName(id);
        name.size = 15.5f;
        name.weight = DWRITE_FONT_WEIGHT_SEMI_BOLD;
        const float nameW = TextWidth(name.text, Format(15.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, false));
        name.r = D2D1::RectF(x + 58, y + 18, x + 58 + nameW + 2, y + 42);
        m_widgets.push_back(name);
        float bx = name.r.right + 8;
        for (const auto& [label, tone] : texts.badges) {
            Widget badge;
            badge.kind = W::Badge;
            badge.on = tone > 0;
            badge.primary = tone == 2;
            badge.text = label;
            const float bw = TextWidth(label, Format(11, DWRITE_FONT_WEIGHT_MEDIUM, true)) + 14;
            badge.r = D2D1::RectF(bx, y + 21, bx + bw, y + 39);
            m_widgets.push_back(badge);
            bx += bw + 6;
        }
        Widget status;
        status.kind = W::Text;
        if (saved.size() > 1) {
            WCHAR count[48];
            swprintf_s(count, T(L"%d keys", L"%d chaves"), (int)saved.size());
            status.text = count;
        } else {
            status.text = configured ? T(L"Configured", L"Configurada")
                                     : T(L"Not configured", L"Não configurada");
        }
        status.tone = configured ? 6 : 2;
        status.size = 12;
        status.mono = true;
        const float statusW = TextWidth(status.text, Format(12, DWRITE_FONT_WEIGHT_NORMAL, true)) + 2;
        status.r = D2D1::RectF(x + w - 52 - statusW, y + 18, x + w - 52, y + 42);
        m_widgets.push_back(status);
        y += 60;
        if (open) {
            if (m_detailProvider == id) {
                m_detailTop = y;
            }
            y += AddText(x + 16, y, w - 32, texts.description, 13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) +
                 16;
            auto label = [&](float lx, float lw, const std::wstring& text) {
                std::wstring upper = text;
                CharUpperBuffW(upper.data(), (DWORD)upper.size());
                AddText(lx, y, lw, upper, 10.5f, DWRITE_FONT_WEIGHT_MEDIUM, 2, true);
            };
            const Config::ProviderModels models = ModelsOf(c, id);
            if (id == "custom") {
                label(x + 16, w - 32, T(L"Base URL", L"Endereço (base URL)"));
                y += 20;
                AddEdit(x + 16, y, w - 32, 34, "base-custom", L"https://api.example.com/v1", false,
                        false, Utf8ToWide(models.baseUrl));
                y += 34 + 14;
            }
            // The keys saved (masked), each one removable, and a field to add more.
            label(x + 16, w - 32, T(L"API key", L"Chave de API"));
            y += 20;
            for (size_t i = 0; i < saved.size(); i++) {
                const std::wstring masked = MaskKey(saved[i]);
                AddText(x + 18, y + 7, w - 80, masked, 13, DWRITE_FONT_WEIGHT_NORMAL, 0, true);
                const float maskW = TextWidth(masked, Format(13, DWRITE_FONT_WEIGHT_NORMAL, true));
                Widget& remove = AddButton(0, y, L"", ActKeyRemove, 0, false, kIconClose, true);
                remove.r = D2D1::RectF(x + 26 + maskW, y + 1, x + 54 + maskW, y + 29);
                remove.sarg = id + "|" + std::to_string(i);
                y += 32;
            }
            AddEdit(x + 16, y, w - 32 - 110, 34, "key-" + id,
                    saved.empty() ? T(L"Paste the key here", L"Cole a chave aqui")
                                  : T(L"Paste another key to add it", L"Cole outra chave para adicionar"),
                    true);
            AddButton(x + w - 16 - 100, y + 1, T(L"Save", L"Salvar"), ActKeySave, 0, true).sarg = id;
            y += 34 + 6;
            y += AddText(x + 16, y, w - 32,
                         T(L"Have more than one? Separate them with commas: they take turns when one "
                           L"hits its limit.",
                           L"Tem mais de uma? Separe por vírgula: elas se revezam quando uma bate no "
                           L"limite."),
                         12, DWRITE_FONT_WEIGHT_NORMAL, 2) +
                 16;
            // The models (the provider's own when left as they are).
            const float colW = speech ? (w - 32 - 12) / 2 : w - 32;
            label(x + 16, colW, T(L"Text model", L"Modelo de texto"));
            if (speech) {
                label(x + 16 + colW + 12, colW, T(L"Voice model", L"Modelo de voz"));
            }
            y += 20;
            AddEdit(x + 16, y, colW, 34, "model-" + id,
                    spec && spec->model[0] ? Utf8ToWide(spec->model)
                                           : std::wstring(T(L"Model name", L"Nome do modelo")),
                    false, false, Utf8ToWide(models.model));
            if (speech) {
                AddEdit(x + 16 + colW + 12, y, colW, 34, "stt-" + id, Utf8ToWide(spec->sttModel),
                        false, false, Utf8ToWide(models.sttModel));
            }
            y += 34 + 14;
            if (configured) {
                Widget& text = AddButton(x + 16, y, T(L"Test text", L"Testar texto"), ActKeyTestText,
                                         0, false, kIconPlay);
                text.sarg = id;
                if (speech) {
                    AddButton(text.r.right + 8, y, T(L"Test voice", L"Testar voz"), ActKeyTestVoice,
                              0, false, kIconPlay)
                        .sarg = id;
                }
                y += 32 + 10;
                if (testedProvider == id && !testResult.empty()) {
                    y += AddText(x + 16, y, w - 32, testResult, 13, DWRITE_FONT_WEIGHT_MEDIUM,
                                 testOk ? 6 : 4) +
                         10;
                }
            }
            if (!texts.note.empty()) {
                y += AddText(x + 16, y, w - 32, texts.note, 12.5f, DWRITE_FONT_WEIGHT_NORMAL, 2) +
                     12;
            }
            // How to get the key: numbered steps and the site.
            const bool howto =
                std::find(m_howtoOpen.begin(), m_howtoOpen.end(), id) != m_howtoOpen.end();
            Widget& toggle = AddButton(
                x + 8, y,
                id == "custom" ? T(L"How to set it up", L"Como configurar")
                               : T(L"How to get the key", L"Como conseguir a chave"),
                ActProviderHowto, 0, false, howto ? kIconChevronDown : kIconChevronRight, true);
            toggle.sarg = id;
            y += 32 + 6;
            if (howto) {
                if (m_detailProvider == "howto/" + id) {
                    m_detailTop = y;
                }
                for (size_t i = 0; i < texts.steps.size(); i++) {
                    Widget number;
                    number.kind = W::Badge;
                    number.text = std::to_wstring(i + 1);
                    number.r = D2D1::RectF(x + 18, y + 1, x + 38, y + 19);
                    m_widgets.push_back(number);
                    y += AddText(x + 48, y, w - 64, texts.steps[i], 13.5f, DWRITE_FONT_WEIGHT_NORMAL,
                                 0) +
                         10;
                }
                if (spec && spec->keyUrl[0]) {
                    y += 2;
                    Widget& site = AddButton(x + 18, y, T(L"Open website", L"Abrir site"), ActOpenUrl,
                                             0, true, kIconOpen);
                    site.sarg = spec->keyUrl;
                    std::wstring host = Utf8ToWide(spec->keyUrl);
                    host = host.substr(host.find(L"//") + 2);
                    AddText(site.r.right + 10, y + 8, w - (site.r.right - x) - 26, host, 12,
                            DWRITE_FONT_WEIGHT_NORMAL, 2, true);
                    y += 32 + 6;
                }
                if (m_detailProvider == "howto/" + id) {
                    m_detailBottom = y;
                }
            }
            y += 8;
            if (m_detailProvider == id) {
                m_detailBottom = y;
            }
        }
        m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
        y += 8;
    }
    // The order they're tried in, side by side when there's room.
    AddSection(x, w, y, T(L"Fallback order", L"Ordem de tentativa"));
    y += AddText(x, y, std::min(w, 600.0f),
                 T(L"If the first one fails (no key, rate limit, outage), the next one on the list "
                   L"is used.",
                   L"Se o primeiro falhar (sem chave, limite, fora do ar), o próximo da lista é "
                   L"usado."),
                 13, DWRITE_FONT_WEIGHT_NORMAL, 1) +
         12;
    const bool sideBySide = w >= 560;
    const float colW = sideBySide ? (w - 16) / 2 : w;
    float bottom = y;
    for (int list = 0; list < 2; list++) {
        const bool speech = list == 1;
        const float cx = sideBySide ? x + list * (colW + 16) : x;
        float cy = sideBySide ? y : bottom;
        cy += AddText(cx, cy, colW, speech ? T(L"Voice (cloud)", L"Voz (nuvem)") : T(L"Text (AI)", L"Texto (IA)"),
                      13, DWRITE_FONT_WEIGHT_SEMI_BOLD) +
              8;
        const std::vector<std::string>& order = speech ? c.sttOrder : c.llmOrder;
        for (size_t i = 0; i < order.size(); i++) {
            Widget row;
            row.kind = W::OrderRow;
            row.sarg = std::string(speech ? "stt|" : "llm|") + order[i];
            row.selected = (int)i;
            row.on = ready(order[i], speech);
            row.text = ProviderName(order[i]);
            row.r = D2D1::RectF(cx, cy, cx + colW, cy + 40);
            m_widgets.push_back(std::move(row));
            for (int down = 0; down < 2; down++) {
                if (down ? i + 1 == order.size() : i == 0) {
                    continue;
                }
                Widget& arrow = AddButton(0, cy, L"", down ? ActOrderDown : ActOrderUp, (int)i,
                                          false, down ? kIconChevronDown : kIconChevronUp, true);
                const float right = cx + colW - 6 - (down ? 0 : 32);
                arrow.r = D2D1::RectF(right - 30, cy + 5, right, cy + 35);
                arrow.sarg = speech ? "stt" : "llm";
            }
            cy += 44;
        }
        bottom = std::max(bottom, cy);
    }
    y = bottom;
}

// The first-run wizard (FlowVoice's, for the cloud): look, path,
// connection, shortcut and style, behavior, a test. The progress on top and
// the buttons at the bottom stay in place while the step scrolls.
void SettingsWindow::BuildWizard(float x, float w, float& y) {
    const Config c = CurrentConfig();
    RECT client;
    GetClientRect(m_hwnd, &client);
    const float viewW = client.right / Dpi();
    const float viewH = client.bottom / Dpi();
    const std::wstring name = Utf8ToWide(c.userName);
    const std::string provider = m_wizardOther ? m_wizardProvider : "groq";
    const std::vector<std::string> saved = SplitKeys(LoadApiKey(provider));
    const int step = m_wizardStep;
    auto upperLabel = [&](float lx, float ly, float lw, const std::wstring& text) {
        std::wstring upper = text;
        CharUpperBuffW(upper.data(), (DWORD)upper.size());
        AddText(lx, ly, lw, upper, 10.5f, DWRITE_FONT_WEIGHT_MEDIUM, 2, true);
    };
    auto title = [&](const std::wstring& text, const std::wstring& lead) {
        y += AddText(x, y, w, text, 26, DWRITE_FONT_WEIGHT_SEMI_BOLD) + 6;
        y += AddText(x, y, std::min(w, 620.0f), lead, 14.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) + 24;
    };
    // The steps, done ones checked (a click goes back to them), and the
    // track filling up to this one.
    const std::wstring steps[kWizardSteps] = {
        T(L"Look", L"Aparência"),   T(L"Path", L"Caminho"),
        T(L"Connect", L"Conexão"),  T(L"Shortcut", L"Atalho"),
        T(L"Behavior", L"Comportamento"), T(L"Test", L"Teste")};
    const float trackX = std::max(32.0f, (viewW - 880) / 2);
    const float trackW = viewW - 2 * trackX;
    for (int i = 0; i < kWizardSteps; i++) {
        Widget label;
        label.kind = W::StepLabel;
        label.fixed = true;
        label.act = ActWizardGo;
        label.arg = i + 1;
        label.enabled = i + 1 < step;
        label.on = i + 1 < step || (m_celebrated && i + 1 == kWizardSteps);
        label.selected = i + 1 == step;
        label.text = steps[i];
        label.r = D2D1::RectF(trackX + trackW * i / kWizardSteps, 18,
                              trackX + trackW * (i + 1) / kWizardSteps, 44);
        m_widgets.push_back(std::move(label));
    }
    Widget track;
    track.kind = W::WizardTrack;
    track.fixed = true;
    track.sarg = "track";
    track.selected = step;
    track.r = D2D1::RectF(trackX, 54, trackX + trackW, 58);
    m_widgets.push_back(std::move(track));

    y = kWizardHeadH + 28;
    switch (step) {
        case 1: {
            // Welcome, and the look: name, language, accent, the bar with a
            // preview.
            const bool columns = w >= 640;
            const float lw = columns ? w * 0.42f : w;
            const float rx = columns ? x + lw + 36 : x;
            const float rw = columns ? w - lw - 36 : w;
            Widget mark;
            mark.kind = W::Mark;
            mark.r = D2D1::RectF(x, y, x + 88, y + 88);
            m_widgets.push_back(mark);
            float ly = y + 88 + 22;
            ly += AddText(x, ly, lw, T(L"Speak, and it's written.", L"Fale, e está escrito."), 28,
                          DWRITE_FONT_WEIGHT_SEMI_BOLD) +
                  10;
            ly += AddText(x, ly, lw,
                          T(L"Dictate into any app: email, chat, documents. The text comes out "
                            L"clean, punctuated and pasted where your cursor is.",
                            L"Dite em qualquer app: e-mail, chat, documento. O texto sai limpo, "
                            L"pontuado e colado onde está o cursor."),
                          14.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
            float ry = columns ? y : ly + 28;
            upperLabel(rx, ry, rw, T(L"What should we call you? (optional)",
                                     L"Como podemos te chamar? (opcional)"));
            ry += 20;
            AddEdit(rx, ry, rw, 36, "wizard-name", T(L"Your name", L"Seu nome"), false, false,
                    name);
            ry += 36 + 18;
            upperLabel(rx, ry, rw, T(L"Language", L"Idioma"));
            ry += 20;
            Widget language = UiLanguageSelect(c);
            language.r = D2D1::RectF(rx, ry, rx + std::min(rw, 260.0f), ry + 34);
            m_widgets.push_back(std::move(language));
            ry += 34 + 18;
            upperLabel(rx, ry, rw, T(L"Accent color", L"Cor de destaque"));
            ry += 22;
            float sx = rx;
            for (const char* preset : kAccents) {
                if (sx + 30 > rx + rw) {
                    sx = rx;
                    ry += 36;
                }
                Widget swatch;
                swatch.kind = W::Swatch;
                swatch.act = ActAccent;
                swatch.text = Utf8ToWide(preset);
                swatch.on = _stricmp(c.accent.c_str(), preset) == 0;
                swatch.r = D2D1::RectF(sx, ry, sx + 30, ry + 30);
                m_widgets.push_back(std::move(swatch));
                sx += 36;
            }
            ry += 30 + 18;
            upperLabel(rx, ry, rw, T(L"Bar look", L"Aparência da cápsula"));
            ry += 20;
            Widget glass;
            glass.kind = W::Segment;
            glass.act = ActGlass;
            glass.options = {T(L"Solid", L"Sólida"), T(L"Glass", L"Vidro"),
                             T(L"Translucent", L"Translúcido")};
            glass.selected = c.overlayGlass == "glass" ? 1 : c.overlayGlass == "translucent" ? 2 : 0;
            glass.r = D2D1::RectF(rx, ry, rx + std::min(rw, 300.0f), ry + 32);
            m_widgets.push_back(std::move(glass));
            ry += 32 + 10;
            // The bar over a colorful "wallpaper", in the chosen look.
            Widget preview;
            preview.kind = W::CapsulePreview;
            preview.text = T(L"Morning, everyone. Today I want to talk…",
                             L"Bom dia, pessoal. Hoje eu quero falar…");
            preview.sarg = c.overlayGlass;
            preview.r = D2D1::RectF(rx, ry, rx + rw, ry + 92);
            m_widgets.push_back(std::move(preview));
            ry += 92 + 12;
            if (c.overlayGlass != "solid") {
                Widget window;
                window.kind = W::Toggle;
                window.act = ActWindowGlass;
                window.on = c.windowGlass;
                window.r = D2D1::RectF(rx, ry, rx + 40, ry + 22);
                m_widgets.push_back(std::move(window));
                AddText(rx + 52, ry + 1, rw - 52, T(L"Also on this window", L"Usar também nesta janela"),
                        13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
                ry += 30;
            }
            y = std::max(ly, ry);
            break;
        }
        case 2: {
            title(name.empty() ? std::wstring(T(L"How do you want to transcribe?",
                                                L"Como você quer transcrever?"))
                               : Printf(T(L"%s, how do you want to transcribe?",
                                          L"%s, como você quer transcrever?"),
                                        name.c_str()),
                  T(L"You can change this any time.", L"Dá para mudar depois a qualquer momento."));
            for (int i = 0; i < 2; i++) {
                const bool other = i == 1;
                const float top = y;
                Widget card;
                card.kind = W::Card;
                card.act = ActWizardPath;
                card.arg = i;
                card.on = m_wizardOther == other;
                m_widgets.push_back(card);
                const size_t cardIndex = m_widgets.size() - 1;
                AddText(x + 18, y + 20, 24, other ? L"02" : L"01", 12, DWRITE_FONT_WEIGHT_NORMAL, 2,
                        true);
                Widget logo;
                logo.kind = W::Logo;
                logo.sarg = other ? "key" : "groq";
                logo.r = D2D1::RectF(x + 52, y + 18, x + 90, y + 56);
                m_widgets.push_back(std::move(logo));
                const float tx = x + 108;
                const float tw = w - 108 - 60;
                const std::wstring heading = other ? T(L"I already have another key",
                                                       L"Já tenho outra chave")
                                                   : T(L"Free in the cloud with Groq",
                                                       L"Grátis na nuvem com Groq");
                AddText(tx, y + 16, tw, heading, 15.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD);
                if (!other) {
                    const float hw = TextWidth(heading, Format(15.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, false));
                    Widget badge;
                    badge.kind = W::Badge;
                    badge.on = true;
                    badge.primary = true;
                    badge.text = T(L"Recommended", L"Recomendado");
                    const float bw = TextWidth(badge.text, Format(11, DWRITE_FONT_WEIGHT_MEDIUM, true)) + 14;
                    badge.r = D2D1::RectF(tx + hw + 10, y + 19, tx + hw + 10 + bw, y + 37);
                    m_widgets.push_back(std::move(badge));
                }
                float ty = y + 44;
                ty += AddText(tx, ty, tw,
                              other ? T(L"Gemini, OpenRouter, Mistral or OpenAI.",
                                        L"Gemini, OpenRouter, Mistral ou OpenAI.")
                                    : T(L"The most accurate and fastest. Creating the key takes a "
                                        L"minute.",
                                        L"O mais preciso e rápido. Criar a chave leva um minuto."),
                              13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) +
                      6;
                ty += AddText(tx, ty, tw,
                              other ? T(L"use the key you already have", L"use a chave que já tem")
                                    : T(L"~1 min · free", L"~1 min · grátis"),
                              12, DWRITE_FONT_WEIGHT_NORMAL, 2, true);
                const float bottom = std::max(ty, y + 56) + 18;
                Widget radio;
                radio.kind = W::Radio;
                radio.act = ActWizardPath;
                radio.arg = i;
                radio.on = m_wizardOther == other;
                const float middle = (top + bottom) / 2;
                radio.r = D2D1::RectF(x + w - 42, middle - 11, x + w - 20, middle + 11);
                m_widgets.push_back(std::move(radio));
                m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, bottom);
                y = bottom + 12;
            }
            break;
        }
        case 3: {
            // The key: the provider's steps, its site, the field and a test.
            Widget logo;
            logo.kind = W::Logo;
            logo.sarg = provider;
            logo.r = D2D1::RectF(x, y + 2, x + 30, y + 32);
            m_widgets.push_back(std::move(logo));
            WCHAR heading[160];
            swprintf_s(heading, T(L"Paste your %s key", L"Cole sua chave %s"),
                       ProviderName(provider).c_str());
            y += AddText(x + 42, y, w - 42, heading, 26, DWRITE_FONT_WEIGHT_SEMI_BOLD) + 6;
            y += AddText(x, y, std::min(w, 620.0f),
                         T(L"Follow the steps. The key is stored only on this computer.",
                           L"Siga os passos. A chave fica guardada só neste computador."),
                         14.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) +
                 18;
            if (m_wizardOther) {
                float cx = x;
                for (const char* id : {"gemini", "openrouter", "mistral", "openai"}) {
                    Widget chip;
                    chip.kind = W::ProviderChip;
                    chip.act = ActWizardProvider;
                    chip.sarg = id;
                    chip.on = provider == id;
                    chip.text = ProviderName(id);
                    const float cw = TextWidth(chip.text, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 50;
                    chip.r = D2D1::RectF(cx, y, cx + cw, y + 36);
                    m_widgets.push_back(std::move(chip));
                    cx += cw + 8;
                }
                y += 36 + 20;
            }
            const ProviderTexts texts = TextsOf(provider);
            for (size_t i = 0; i < texts.steps.size(); i++) {
                Widget number;
                number.kind = W::Badge;
                number.text = std::to_wstring(i + 1);
                number.r = D2D1::RectF(x + 2, y + 1, x + 22, y + 19);
                m_widgets.push_back(std::move(number));
                y += AddText(x + 32, y, w - 32, texts.steps[i], 13.5f, DWRITE_FONT_WEIGHT_NORMAL, 0) +
                     10;
            }
            if (const ProviderSpec* spec = FindProvider(provider); spec && spec->keyUrl[0]) {
                Widget& site = AddButton(x, y + 2, T(L"Open website", L"Abrir site"), ActOpenUrl, 0,
                                         false, kIconOpen);
                site.sarg = spec->keyUrl;
                y += 32 + 20;
            }
            upperLabel(x, y, w, T(L"API key", L"Chave de API"));
            y += 20;
            for (size_t i = 0; i < saved.size(); i++) {
                const std::wstring masked = MaskKey(saved[i]);
                AddText(x + 2, y + 7, w - 60, masked, 13, DWRITE_FONT_WEIGHT_NORMAL, 0, true);
                const float maskW = TextWidth(masked, Format(13, DWRITE_FONT_WEIGHT_NORMAL, true));
                Widget& remove = AddButton(0, y, L"", ActKeyRemove, 0, false, kIconClose, true);
                remove.r = D2D1::RectF(x + 10 + maskW, y + 1, x + 38 + maskW, y + 29);
                remove.sarg = provider + "|" + std::to_string(i);
                y += 32;
            }
            const std::wstring save = T(L"Save and test", L"Salvar e testar");
            const float saveW = TextWidth(save, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 28;
            AddEdit(x, y, w - saveW - 10, 36, "key-" + provider,
                    saved.empty() ? T(L"Paste the key here", L"Cole a chave aqui")
                                  : T(L"Paste another key to add it", L"Cole outra chave para adicionar"),
                    true);
            AddButton(x + w - saveW, y + 2, save, ActKeySave, 0, true).sarg = provider;
            y += 36 + 6;
            y += AddText(x, y, w,
                         T(L"Have more than one? Separate them with commas: they take turns when one "
                           L"hits its limit.",
                           L"Tem mais de uma? Separe por vírgula: elas se revezam quando uma bate no "
                           L"limite."),
                         12, DWRITE_FONT_WEIGHT_NORMAL, 2) +
                 14;
            AcquireSRWLockShared(&g_keyTestLock);
            const bool mine = g_keyTestProvider == provider;
            const bool running = g_keyTestRunning;
            const bool ok = g_keyTestOk;
            const unsigned ms = g_keyTestMs;
            const std::wstring detail = g_keyTestText;
            ReleaseSRWLockShared(&g_keyTestLock);
            if (mine && (running || !detail.empty())) {
                WCHAR result[200];
                swprintf_s(result, T(L"It works! Answered in %u ms.", L"Funcionou! Respondeu em %u ms."),
                           ms);
                y += AddText(x, y, w,
                             running ? std::wstring(T(L"Testing…", L"Testando…"))
                             : ok    ? std::wstring(result)
                                     : T(L"That didn't work. Check the key and try again.",
                                         L"Não funcionou. Confira a chave e tente de novo.") +
                                           std::wstring(L"\n") + detail,
                             13.5f, DWRITE_FONT_WEIGHT_MEDIUM, running ? 1 : ok ? 6 : 4) +
                     10;
            }
            break;
        }
        case 4: {
            title(T(L"Your shortcut and your style", L"Seu atalho e seu estilo"),
                  T(L"Press the shortcut in any app to start speaking, and again to paste.",
                    L"Pressione o atalho em qualquer app para começar a falar, e de novo para "
                    L"colar."));
            Widget hotkey;
            hotkey.kind = W::Hotkey;
            hotkey.act = ActHotkey;
            hotkey.arg = 1;
            hotkey.on = m_capture == 1;
            hotkey.text = hotkey.on ? (m_captureHint.empty() ? T(L"Press the keys…", L"Pressione a combinação…")
                                                              : m_captureHint)
                                    : Utf8ToWide(c.dictateHotkey);
            hotkey.r = D2D1::RectF(x, y, x + 320, y + 48);
            m_widgets.push_back(std::move(hotkey));
            y += 48 + 26;
            upperLabel(x, y, w, T(L"Writing style", L"Estilo de escrita"));
            y += 22;
            float sx = x;
            for (const StyleView& style : AllStyles(c)) {
                const float bw = TextWidth(style.name, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 28;
                if (sx > x && sx + bw > x + w) {
                    sx = x;
                    y += 40;
                }
                Widget& chip = AddButton(sx, y, style.name, ActStyleUse, 0, c.style == style.id);
                chip.sarg = style.id;
                sx = chip.r.right + 6;
            }
            y += 40;
            y += AddText(x, y, w, ResolveStyle(c, c.style).description, 13.5f,
                         DWRITE_FONT_WEIGHT_NORMAL, 1) +
                 22;
            // The live text, through the first voice provider.
            const float top = y;
            Widget card;
            card.kind = W::Card;
            card.on = c.livePreview;
            m_widgets.push_back(card);
            const size_t cardIndex = m_widgets.size() - 1;
            float h = AddText(x + 16, y + 14, w - 100, T(L"See the text while you speak",
                                                         L"Ver o texto enquanto você fala"),
                              14.5f, DWRITE_FONT_WEIGHT_MEDIUM);
            h += 2 + AddText(x + 16, y + 16 + h, w - 100,
                             T(L"The text shows up in the bar while you are still speaking.",
                               L"O texto aparece na barrinha enquanto você ainda está falando."),
                             13, DWRITE_FONT_WEIGHT_NORMAL, 1);
            if (c.livePreview) {
                const std::wstring voice = FirstProviderName(c, true);
                WCHAR where[160];
                swprintf_s(where, T(L"Runs in the cloud with %s · nothing to download",
                                    L"Roda na nuvem com %s · nada para baixar"),
                           (voice.empty() ? ProviderName(provider) : voice).c_str());
                h += 6 + AddText(x + 16, y + 18 + h, w - 100, where, 12.5f, DWRITE_FONT_WEIGHT_MEDIUM, 6);
            }
            const float bottom = top + h + 30;
            Widget live;
            live.kind = W::Toggle;
            live.act = ActPreview;
            live.on = c.livePreview;
            live.r = D2D1::RectF(x + w - 56, (top + bottom) / 2 - 11, x + w - 16, (top + bottom) / 2 + 11);
            m_widgets.push_back(std::move(live));
            m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, bottom);
            y = bottom + 8;
            break;
        }
        case 5: {
            title(T(L"How it behaves", L"Como ele se comporta"),
                  T(L"The everyday basics. You can change all of it later in General and "
                    L"Shortcuts.",
                    L"O básico para o dia a dia. Dá para mudar tudo depois em Geral e Atalhos."));
            // Each option with a small picture that changes with it (the
            // picture has its control's act, so it slides with it).
            struct Option {
                int act;
                std::wstring heading;
                std::wstring body;
                std::vector<std::wstring> choices;
                bool value;
            };
            const Option options[] = {
                {ActPosition, T(L"Bar position", L"Posição do overlay"),
                 T(L"Where the recording bar shows up on screen.",
                   L"Onde a barra de gravação aparece na tela."),
                 {T(L"Bottom", L"Embaixo"), T(L"Top", L"Em cima")}, c.overlayTop},
                {ActMode, T(L"How the shortcut works", L"Como o atalho funciona"),
                 c.holdMode ? T(L"Hold the keys while speaking and let go to stop (push-to-talk).",
                                L"Segure as teclas enquanto fala e solte para parar (push-to-talk).")
                            : T(L"Press once to start recording and again to stop.",
                                L"Pressione uma vez para começar a gravar e outra vez para parar."),
                 {T(L"Press to toggle", L"Pressione para alternar"),
                  T(L"Hold to talk", L"Segure para falar")},
                 c.holdMode},
                {ActAutoPaste, T(L"Paste automatically", L"Colar automaticamente"),
                 T(L"The text goes straight to where the cursor is. When off, it only goes to the "
                   L"clipboard (Ctrl+V).",
                   L"O texto entra sozinho onde está o cursor. Desligado, vai só para a área de "
                   L"transferência (Ctrl+V)."),
                 {}, c.autoPaste},
                {ActSounds, T(L"Start and stop sounds", L"Sons de início e fim de gravação"),
                 T(L"A short click when recording starts and ends.",
                   L"Um clique curto ao começar e ao terminar."),
                 {}, c.sounds},
            };
            for (const Option& option : options) {
                const bool segment = !option.choices.empty();
                const float controlW = segment ? 300 : 44;
                const float top = y;
                Widget card;
                card.kind = W::Card;
                m_widgets.push_back(card);
                const size_t cardIndex = m_widgets.size() - 1;
                Widget picture;
                picture.kind = W::Illustration;
                picture.act = option.act;
                picture.enabled = false;
                picture.on = option.value;
                picture.selected = option.value ? 1 : 0;
                picture.r = D2D1::RectF(x + 14, y + 14, x + 14 + 96, y + 14 + 64);
                m_widgets.push_back(std::move(picture));
                const float tx = x + 128;
                const float tw = w - 128 - controlW - 32;
                float h = AddText(tx, y + 16, tw, option.heading, 14.5f, DWRITE_FONT_WEIGHT_MEDIUM);
                h += 4 + AddText(tx, y + 20 + h, tw, option.body, 12.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
                const float bottom = top + std::max(92.0f, h + 36);
                Widget control;
                control.kind = segment ? W::Segment : W::Toggle;
                control.act = option.act;
                control.on = option.value;
                control.selected = option.value ? 1 : 0;
                control.options = option.choices;
                const float ch = segment ? 32 : 22;
                const float middle = (top + bottom) / 2;
                control.r = D2D1::RectF(x + w - 16 - controlW, middle - ch / 2, x + w - 16, middle + ch / 2);
                m_widgets.push_back(std::move(control));
                m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, bottom);
                y = bottom + 8;
            }
            break;
        }
        default: {
            WCHAR lead[240];
            swprintf_s(lead,
                       T(L"Click the box below, press %s, say a sentence and press it again.",
                         L"Clique na caixa abaixo, pressione %s, fale uma frase e pressione de novo."),
                       Utf8ToWide(c.dictateHotkey).c_str());
            title(T(L"Give it a try", L"Faça um teste"), lead);
            float kx = x;
            for (const std::wstring& part : HotkeyParts(Utf8ToWide(c.dictateHotkey))) {
                Widget cap;
                cap.kind = W::Keycap;
                cap.text = part;
                const float cw =
                    std::max(44.0f, TextWidth(part, Format(14, DWRITE_FONT_WEIGHT_MEDIUM, true)) + 26);
                cap.r = D2D1::RectF(kx, y, kx + cw, y + 40);
                m_widgets.push_back(std::move(cap));
                kx += cw + 8;
            }
            y += 40 + 22;
            AddEdit(x, y, w, 112, "wizard-test",
                    T(L"Your text will show up here…", L"Seu texto vai aparecer aqui…"), false, true);
            y += 112 + 16;
            if (!m_celebrated) {
                AddText(x, y + 8, w - 240, T(L"Waiting for you to speak…", L"Esperando você falar…"),
                        13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
                const std::wstring tryText = T(L"Test without the shortcut", L"Testar sem atalho");
                const float tw = TextWidth(tryText, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 50;
                Widget& test = AddButton(0, y, tryText, ActWizardTry, 0, false, kIconPlay, true);
                test.r = D2D1::RectF(x + w - tw, y, x + w, y + 32);
                y += 40;
            } else {
                Widget seal;
                seal.kind = W::Seal;
                seal.r = D2D1::RectF(x, y, x + 48, y + 48);
                m_widgets.push_back(std::move(seal));
                WCHAR named[120];
                swprintf_s(named, T(L"All set, %s!", L"Tudo pronto, %s!"), name.c_str());
                AddText(x + 64, y + 2, w - 64,
                        name.empty() ? std::wstring(T(L"Perfect. You're dictating.",
                                                      L"Perfeito. Você já está ditando."))
                                     : std::wstring(named),
                        16, DWRITE_FONT_WEIGHT_SEMI_BOLD);
                AddText(x + 64, y + 28, w - 64,
                        T(L"Use the shortcut in any app. You can tweak everything later.",
                          L"Use o atalho em qualquer app. Dá para ajustar tudo depois."),
                        13, DWRITE_FONT_WEIGHT_NORMAL, 1);
                y += 60;
            }
            break;
        }
    }
    y += kWizardFootH;

    // The bottom: where it is, and back / skip / next.
    const float footY = viewH - kWizardFootH;
    Widget line;
    line.kind = W::Divider;
    line.fixed = true;
    line.r = D2D1::RectF(0, footY, viewW, footY + 1);
    m_widgets.push_back(std::move(line));
    WCHAR count[16];
    swprintf_s(count, L"%02d / %02d", step, kWizardSteps);
    Widget counter;
    counter.kind = W::Text;
    counter.fixed = true;
    counter.text = count;
    counter.size = 12;
    counter.mono = true;
    counter.tone = 2;
    counter.r = D2D1::RectF(trackX, footY + 24, trackX + 120, footY + 48);
    m_widgets.push_back(std::move(counter));
    std::vector<size_t> buttons;
    auto button = [&](const std::wstring& text, int act, bool primary, PCWSTR icon, bool ghost,
                      bool trailing, bool enabled = true) {
        Widget& b = AddButton(0, 0, text, act, 0, primary, icon, ghost);
        b.fixed = true;
        b.trailing = trailing;
        b.enabled = enabled;
        buttons.push_back(m_widgets.size() - 1);
    };
    if (step > 1) {
        button(T(L"Back", L"Voltar"), ActWizardBack, false, kIconBack, true, false);
    }
    const bool keyed = !saved.empty();
    if (step == 3 && !keyed) {
        button(T(L"Skip for now", L"Pular por enquanto"), ActWizardNext, false, nullptr, true, false);
    }
    if (step == 1) {
        button(T(L"Get started", L"Começar"), ActWizardNext, true, kIconForward, false, true);
    } else if (step < kWizardSteps) {
        button(T(L"Next", L"Próximo"), ActWizardNext, true, kIconForward, false, true,
               step != 3 || keyed);
    } else if (m_celebrated) {
        button(T(L"Finish", L"Concluir"), ActWizardFinish, true, kIconCheck, false, true);
    } else {
        button(T(L"Skip test", L"Pular teste"), ActWizardFinish, false, kIconForward, false, true);
    }
    float bx = viewW - trackX;
    for (size_t i = buttons.size(); i-- > 0;) {
        Widget& b = m_widgets[buttons[i]];
        const float bw = b.r.right - b.r.left;
        b.r = D2D1::RectF(bx - bw, footY + 20, bx, footY + 52);
        bx -= bw + 8;
    }
}

void SettingsWindow::BuildSpeech(float x, float w, float& y) {
    const Config c = CurrentConfig();
    AddTitle(x, w, y, T(L"Speech", L"Transcrição"),
             T(L"Where your voice becomes text.", L"Onde a sua voz vira texto."));
    Widget language;
    language.kind = W::Select;
    language.act = ActLanguage;
    const std::vector<std::string> spoken = SpeechLanguageChoices();
    for (size_t i = 0; i < spoken.size(); i++) {
        language.options.push_back(spoken[i] == "auto"
                                       ? std::wstring(T(L"Detect automatically",
                                                        L"Detectar automaticamente"))
                                       : LanguageListName(spoken[i]));
        language.flags.push_back(spoken[i] == "auto" ? "" : spoken[i]);
        if (c.speechLanguage == spoken[i]) {
            language.selected = (int)i;
        }
    }
    AddRow(x, w, y, T(L"Language you speak", L"Idioma que você fala"),
           T(L"Setting it improves accuracy. Use automatic if you switch languages.",
             L"Fixar o idioma melhora a precisão. Use automático se você alterna entre "
             L"línguas."),
           language, 240);
    Widget mic;
    mic.kind = W::Select;
    mic.act = ActMic;
    // "Padrão do sistema" com o nome do aparelho, para saber qual está gravando.
    static std::wstring defaultMic;
    if (m_micsRead != m_pageStart) {
        m_mics = MicrophoneNames();
        defaultMic = DefaultMicrophoneName();
        m_micsRead = m_pageStart;
    }
    mic.options.push_back(defaultMic.empty()
                              ? std::wstring(T(L"System default", L"Padrão do sistema"))
                              : T(L"System default", L"Padrão do sistema") + std::wstring(L" (") +
                                    defaultMic + L")");
    for (const std::wstring& name : m_mics) {
        mic.options.push_back(name);
        if (!c.microphone.empty() && Utf8ToWide(c.microphone) == name) {
            mic.selected = (int)mic.options.size() - 1;
        }
    }
    if (!c.microphone.empty() && !mic.selected) {
        // Chosen before and not connected now: kept, shown as such.
        mic.options.push_back(Utf8ToWide(c.microphone) + T(L" (not connected)", L" (desconectado)"));
        mic.selected = (int)mic.options.size() - 1;
    }
    AddRow(x, w, y, T(L"Microphone", L"Microfone"), L"", mic, 300);
    // Filtro de vozes ao redor (GateBackground).
    Widget filter;
    filter.kind = W::Select;
    filter.act = ActMicFilter;
    filter.options = {T(L"Off", L"Desligado"),
                      T(L"Medium (office with people)", L"Médio (sala com pessoas)"),
                      T(L"Strong (noisy room)", L"Forte (sala barulhenta)")};
    filter.selected = c.micFilter == "medium" ? 1 : c.micFilter == "strong" ? 2 : 0;
    AddRow(x, w, y, T(L"Filter voices around you", L"Filtrar vozes ao redor"),
           T(L"Ignores what is much quieter than your own voice, such as colleagues talking "
             L"nearby. If the end of your words gets cut, use a lower level or speak closer to "
             L"the microphone.",
             L"Ignora o que chega bem mais baixo que a sua voz, como colegas conversando perto. "
             L"Se o fim das suas palavras for cortado, use um nível menor ou fale mais perto do "
             L"microfone."),
           filter, 300);
    Widget live;
    live.kind = W::Toggle;
    live.act = ActPreview;
    live.on = c.livePreview;
    AddRow(x, w, y, T(L"Live text while speaking", L"Texto ao vivo enquanto fala"),
           T(L"Shows what you say as you speak, through the first voice provider. It uses its "
             L"free limits faster.",
             L"Mostra o que você fala enquanto fala, pelo primeiro provedor de voz. Gasta os "
             L"limites grátis dele mais rápido."),
           live, 44);
}

void SettingsWindow::BuildShortcuts(float x, float w, float& y) {
    const Config c = CurrentConfig();
    AddTitle(x, w, y, T(L"Shortcuts", L"Atalhos"),
             T(L"They work in any app.", L"Funcionam em qualquer app."));
    const std::wstring labels[4] = {T(L"Dictate", L"Ditar"),
                                    T(L"Dictate and translate", L"Ditar e traduzir"),
                                    T(L"Command on the selection", L"Comando na seleção"),
                                    T(L"Paste again", L"Colar de novo")};
    std::wstring hints[4] = {
        T(L"Transcribes and pastes where the cursor is, in the active style.",
          L"Transcreve e cola onde está o cursor, no estilo ativo."),
        Printf(T(L"You speak, it pastes in %s.", L"Você fala, ele cola em %s."),
               LanguageName(c.translateTo).c_str()),
        T(L"Select text in any app, press it and say what to do: “more formal”, “translate "
          L"to Spanish”, “summarize as bullets”.",
          L"Selecione um texto em qualquer app, aperte e diga o que fazer: “mais formal”, "
          L"“traduz pro inglês”, “resume em tópicos”."),
        T(L"Pastes the last dictation into the app in focus now. Without a shortcut it stays "
          L"in the notification area icon's menu.",
          L"Cola o último ditado no app em foco agora. Sem atalho, fica só no menu do ícone "
          L"da área de notificação.")};
    // The Ctrl+Alt defaults are left off where AltGr types with that key.
    if (c.commandHotkey.empty() && AltGrTypesWith('K')) {
        hints[2] += T(L" Ctrl+Alt+K was left off: Ctrl+Alt is AltGr, and on your keyboard "
                      L"AltGr+K types a character. Choose another one.",
                      L" Ctrl+Alt+K ficou desligado: Ctrl+Alt é o AltGr, e no seu teclado "
                      L"AltGr+K digita um caractere. Escolha outro.");
    }
    for (int i = 0; i < 4; i++) {
        if (i == 2) {
            AddSection(x, w, y, T(L"Editing and pasting", L"Edição e colagem"));
        }
        Widget field;
        field.kind = W::Hotkey;
        field.act = ActHotkey;
        field.arg = i + 1;
        field.on = m_capture == i + 1;
        field.text = field.on ? (m_captureHint.empty() ? T(L"Press the keys…", L"Pressione a combinação…")
                                                       : m_captureHint)
                              : Utf8ToWide(HotkeyField(c, i + 1));
        AddRow(x, w, y, labels[i], hints[i], field, 250);
    }
    if (m_capture) {
        y += AddText(x, y, w,
                     T(L"Use Ctrl, Alt or Win with a key, or an F key. Esc cancels, "
                       L"Backspace turns it off.",
                       L"Use Ctrl, Alt ou Win junto, ou uma tecla F. Esc cancela, "
                       L"Backspace desliga."),
                     12.5f, DWRITE_FONT_WEIGHT_NORMAL, 5) + 10;
    }
    Widget mode;
    mode.kind = W::Segment;
    mode.act = ActMode;
    mode.options = {T(L"Toggle", L"Alternar"), T(L"Hold", L"Segurar")};
    mode.selected = c.holdMode ? 1 : 0;
    AddRow(x, w, y, T(L"Mode", L"Modo"),
           c.holdMode ? T(L"Hold the keys while speaking and let go to stop (push-to-talk).",
                          L"Segure as teclas enquanto fala e solte para parar (push-to-talk).")
                      : T(L"Press once to start recording and again to stop.",
                          L"Pressione uma vez para começar a gravar e outra vez para parar."),
           mode, 220);
    y += AddText(x, y, w, T(L"Esc while recording cancels without pasting anything.",
                            L"Esc durante a gravação cancela sem colar nada."),
                 13, DWRITE_FONT_WEIGHT_NORMAL, 1);
}

void SettingsWindow::BuildGeneral(float x, float w, float& y) {
    const Config c = CurrentConfig();
    AddTitle(x, w, y, T(L"General", L"Geral"), L"");
    AddSection(x, w, y, T(L"Appearance", L"Aparência"));
    AddRow(x, w, y, T(L"Language", L"Idioma"),
           T(L"Of these settings and the bar. Automatic follows Windows.",
             L"Destas configurações e da barra. Automático segue o Windows."),
           UiLanguageSelect(c), 260);
    Widget theme;
    theme.kind = W::Segment;
    theme.act = ActTheme;
    theme.options = {T(L"System", L"Sistema"), T(L"Light", L"Claro"), T(L"Dark", L"Escuro")};
    theme.selected = c.theme == "light" ? 1 : c.theme == "dark" ? 2 : 0;
    AddRow(x, w, y, T(L"Theme", L"Tema"), L"", theme, 270);
    // The accent: the presets, and any color by its code.
    {
        const float top = y;
        Widget card;
        card.kind = W::Card;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        float h = AddText(x + 16, y + 12, w - 32, T(L"Accent color", L"Cor de destaque"), 14,
                          DWRITE_FONT_WEIGHT_MEDIUM);
        h += 2 + AddText(x + 16, y + 14 + h, w - 32,
                         T(L"Changes the highlight color of the settings and the bar.",
                           L"Muda a cor de destaque das configurações e do overlay."),
                         12.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
        y += 14 + h + 10;
        float sx = x + 14;
        for (const char* preset : kAccents) {
            Widget swatch;
            swatch.kind = W::Swatch;
            swatch.act = ActAccent;
            swatch.text = Utf8ToWide(preset);
            swatch.on = _stricmp(c.accent.c_str(), preset) == 0;
            swatch.r = D2D1::RectF(sx, y, sx + 30, y + 30);
            m_widgets.push_back(swatch);
            sx += 36;
        }
        AddEdit(x + w - 16 - 150, y - 1, 150, 32, "accent",
                T(L"Custom color (hex)", L"Cor personalizada (hex)"), false, false,
                Utf8ToWide(c.accent));
        y += 30 + 14;
        // Any color: saturation and brightness, and the hue (a grey keeps
        // the picker's hue).
        if (!m_pickDrag) {
            RgbToHsv(ParseAccent(c.accent).value_or(0xD7FF3F), &m_pickH, &m_pickS, &m_pickV);
        }
        Widget square;
        square.kind = W::ColorSquare;
        square.r = D2D1::RectF(x + 16, y, x + 16 + 240, y + 110);
        m_widgets.push_back(square);
        Widget hue;
        hue.kind = W::HueStrip;
        hue.r = D2D1::RectF(x + 16, y + 120, x + 16 + 240, y + 134);
        m_widgets.push_back(hue);
        y += 134 + 16;
        m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
        y += 8;
    }
    Widget position;
    position.kind = W::Segment;
    position.act = ActPosition;
    position.options = {T(L"Bottom", L"Embaixo"), T(L"Top", L"Em cima")};
    position.selected = c.overlayTop ? 1 : 0;
    AddRow(x, w, y, T(L"Bar position", L"Posição do overlay"), L"", position, 200);
    Widget width;
    width.kind = W::Segment;
    width.act = ActWidth;
    width.options = {T(L"Compact", L"Compacto"), T(L"Normal", L"Normal"), T(L"Wide", L"Largo")};
    width.selected = c.overlayWidth == "compact" ? 0 : c.overlayWidth == "wide" ? 2 : 1;
    AddRow(x, w, y, T(L"Result width", L"Largura do resultado"),
           T(L"Compact also makes the text a bit smaller.",
             L"Compacto também diminui um pouco o texto."),
           width, 290);
    Widget glass;
    glass.kind = W::Segment;
    glass.act = ActGlass;
    glass.options = {T(L"Solid", L"Sólida"), T(L"Glass", L"Vidro"),
                     T(L"Translucent", L"Translúcido")};
    glass.selected = c.overlayGlass == "glass" ? 1 : c.overlayGlass == "translucent" ? 2 : 0;
    AddRow(x, w, y, T(L"Bar look", L"Aparência da cápsula"),
           T(L"Glass: see-through and blurred, with a bright edge (Windows' own blur: needs its "
             L"transparency effects). Translucent: a lighter tint.",
             L"Vidro: transparente e desfocado, com borda de luz (desfoque do próprio Windows: "
             L"precisa dos efeitos de transparência dele). Translúcido: tinta mais leve."),
           glass, 300);
    if (c.overlayGlass != "solid") {
        Widget light;
        light.kind = W::Toggle;
        light.act = ActGlassLight;
        light.on = c.glassLight;
        AddRow(x, w, y, T(L"Light and shadow like macOS 27", L"Luz e sombra como no macOS 27"),
               T(L"The glass gets a sheen, a beveled edge, light along its bottom and a soft "
                 L"shadow around it.",
                 L"O vidro ganha brilho, borda chanfrada, luz na parte de baixo e uma sombra "
                 L"suave em volta."),
               light, 44);
        Widget window;
        window.kind = W::Toggle;
        window.act = ActWindowGlass;
        window.on = c.windowGlass;
        AddRow(x, w, y, T(L"Also on this window", L"Usar também nesta janela"),
               T(L"The settings window gets the same glass (Windows 11's acrylic behind it).",
                 L"A janela de configurações ganha o mesmo vidro (o acrílico do Windows 11 "
                 L"atrás dela)."),
               window, 44);
        if (!GlassAvailable()) {
            y += AddText(x, y, w,
                         T(L"Windows' transparency effects are off (or the energy saver is on): "
                           L"the bar stays solid until they're back.",
                           L"Os efeitos de transparência do Windows estão desligados (ou a "
                           L"economia de energia está ligada): a cápsula fica sólida até eles "
                           L"voltarem."),
                         12.5f, DWRITE_FONT_WEIGHT_NORMAL, 5) + 10;
        }
    }
    AddSection(x, w, y, T(L"Behavior", L"Comportamento"));
    Widget sounds;
    sounds.kind = W::Toggle;
    sounds.act = ActSounds;
    sounds.on = c.sounds;
    AddRow(x, w, y, T(L"Start and stop sounds", L"Sons de início e fim de gravação"),
           T(L"A short click when recording starts and ends.",
             L"Um clique curto ao começar e ao terminar."),
           sounds, 44);
    Widget paste;
    paste.kind = W::Toggle;
    paste.act = ActAutoPaste;
    paste.on = c.autoPaste;
    AddRow(x, w, y, T(L"Paste automatically", L"Colar automaticamente"),
           T(L"Off, the text only goes to the clipboard.",
             L"Desligado, o texto só vai para a área de transferência."),
           paste, 44);
    Widget history;
    history.kind = W::Toggle;
    history.act = ActHistoryToggle;
    history.on = c.historyEnabled;
    AddRow(x, w, y, T(L"Keep a history", L"Guardar histórico"),
           T(L"This session's dictations, only in memory: they go when the app closes.",
             L"Os ditados desta sessão, só na memória: somem quando o app fecha."),
           history, 44);
    // Histórico salvo em arquivo: desligado por padrão.
    Widget saved;
    saved.kind = W::Toggle;
    saved.act = ActSaveHistory;
    saved.on = c.saveHistory;
    AddRow(x, w, y, T(L"Save the history to a file", L"Salvar o histórico em arquivo"),
           T(L"Every dictation (final text and original transcript) goes to a text file per "
             L"month in %LOCALAPPDATA%\\AIVoiceTyping\\historico. Not encrypted: anyone using "
             L"your Windows account can read it.",
             L"Cada ditado (texto final e transcrição original) vai para um arquivo de texto "
             L"por mês em %LOCALAPPDATA%\\AIVoiceTyping\\historico. Sem criptografia: quem usa "
             L"a sua conta do Windows consegue ler."),
           saved, 44);
    if (c.saveHistory) {
        AddButton(x, y, T(L"Open history folder", L"Abrir pasta do histórico"),
                  ActOpenHistoryFolder);
        y += 32 + 12;
    }
    // Modo reunião (23_reuniao.h).
    AddSection(x, w, y, T(L"Meeting mode", L"Modo reunião"));
    Widget meeting;
    meeting.kind = W::Button;
    meeting.act = ActMeeting;
    meeting.text = MeetingRunning() ? T(L"End", L"Encerrar") : T(L"Start", L"Iniciar");
    AddRow(x, w, y, T(L"Transcribe a meeting", L"Transcrever uma reunião"),
           T(L"Teams, Meet, Zoom or any other: records your microphone (\"You\") and the "
             L"computer's sound (\"Participants\") and saves the transcript as it goes. Also in "
             L"the notification area icon. Use a headset: with speakers, the microphone also "
             L"picks up the participants.",
             L"Teams, Meet, Zoom ou outro: grava o seu microfone (\"Você\") e o som do "
             L"computador (\"Participantes\") e salva a transcrição enquanto acontece. Também "
             L"no ícone da bandeja. Use fone: com caixa de som, o microfone também capta os "
             L"participantes."),
           meeting, 110);
    Widget notice;
    notice.kind = W::Toggle;
    notice.act = ActMeetingNotice;
    notice.on = c.meetingNotice;
    AddRow(x, w, y, T(L"Notify the participants", L"Avisar os participantes"),
           T(L"When it starts, copies a notice that the meeting is being transcribed, to paste "
             L"in the meeting chat. Off, nothing is copied.",
             L"Ao começar, copia um aviso de que a reunião está sendo transcrita, para colar no "
             L"chat da reunião. Desligado, nada é copiado."),
           notice, 44);
    Widget summary;
    summary.kind = W::Select;
    summary.act = ActMeetingSummary;
    summary.options = {T(L"Ask at the end", L"Perguntar no fim"),
                       T(L"Always write the minutes", L"Sempre gerar a ata"),
                       T(L"Transcript only", L"Só a transcrição")};
    summary.selected = c.meetingSummary == "always" ? 1 : c.meetingSummary == "never" ? 2 : 0;
    AddRow(x, w, y, T(L"Minutes with AI", L"Ata com IA"),
           T(L"Summary, decisions and tasks, written by the text provider from the transcript. "
             L"The transcript itself uses no tokens; the minutes do (a long meeting is "
             L"summarized in parts).",
             L"Resumo, decisões e tarefas, escritos pelo provedor de texto a partir da "
             L"transcrição. A transcrição não gasta tokens; a ata gasta (reunião longa é "
             L"resumida em partes)."),
           summary, 300);
    AddButton(x, y, T(L"Open meetings folder", L"Abrir pasta das reuniões"),
              ActOpenMeetingsFolder);
    y += 32 + 12;
    Widget redo;
    redo.kind = W::Button;
    redo.act = ActWizardRedo;
    redo.text = T(L"Redo", L"Refazer");
    AddRow(x, w, y, T(L"Redo initial setup", L"Refazer configuração inicial"),
           T(L"Opens the setup wizard again with what you already have. Your keys and settings "
             L"stay.",
             L"Abre o assistente de novo já com o que está configurado. Suas chaves e ajustes "
             L"continuam."),
           redo, 110);
    // Windows hides new notification area icons under "^"; showing it next
    // to the clock is the user's choice, in Windows' settings.
    Widget tray;
    tray.kind = W::Button;
    tray.act = ActOpenUrl;
    tray.sarg = "ms-settings:taskbar";
    tray.text = T(L"Open", L"Abrir");
    AddRow(x, w, y, T(L"Icon always visible", L"Ícone sempre visível"),
           T(L"Windows may keep the icon under “^”. To show it next to the clock, turn on AI "
             L"Voice Typing in Taskbar > Other system tray icons.",
             L"O Windows pode deixar o ícone dentro do “^”. Para mostrar ao lado do relógio, "
             L"ligue Digitação por Voz com IA em Barra de tarefas > Outros ícones da bandeja do "
             L"sistema."),
           tray, 110);
}

// "Windows 11 24H2 (26100.4349)", for the About page and bug reports.
std::wstring WindowsVersionText() {
    constexpr PCWSTR kKey = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    WCHAR display[32] = L"";
    WCHAR build[16] = L"";
    DWORD revision = 0;
    DWORD size = sizeof(display);
    RegGetValue(HKEY_LOCAL_MACHINE, kKey, L"DisplayVersion", RRF_RT_REG_SZ, nullptr, display,
                &size);
    size = sizeof(build);
    RegGetValue(HKEY_LOCAL_MACHINE, kKey, L"CurrentBuild", RRF_RT_REG_SZ, nullptr, build, &size);
    size = sizeof(revision);
    RegGetValue(HKEY_LOCAL_MACHINE, kKey, L"UBR", RRF_RT_REG_DWORD, nullptr, &revision, &size);
    std::wstring text = _wtoi(build) >= 22000 ? L"Windows 11" : L"Windows 10";
    if (display[0]) {
        text += std::wstring(L" ") + display;
    }
    if (build[0]) {
        text += std::wstring(L" (") + build + L"." + std::to_wstring(revision) + L")";
    }
    return text;
}

std::wstring UrlEncode(std::wstring_view text) {
    std::wstring out;
    for (unsigned char c : WideToUtf8(text)) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(c);
        } else {
            WCHAR hex[4];
            swprintf_s(hex, L"%%%02X", c);
            out += hex;
        }
    }
    return out;
}

// As últimas linhas do log para um relatório (até `maxChars`): chaves de API,
// a pasta e o nome do usuário são retirados.
std::wstring LogExcerpt(size_t maxChars) {
    AcquireSRWLockShared(&g_logLock);
    const std::deque<std::wstring> lines = g_logLines;
    ReleaseSRWLockShared(&g_logLock);
    static const std::wregex kKeys(L"(gsk_|sk-|AIza|Bearer )[A-Za-z0-9_\\-]{6,}");
    WCHAR profile[MAX_PATH] = L"";
    GetEnvironmentVariable(L"USERPROFILE", profile, MAX_PATH);
    WCHAR user[256] = L"";
    GetEnvironmentVariable(L"USERNAME", user, 256);
    std::vector<std::wstring> kept;
    size_t size = 0;
    for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
        std::wstring line = std::regex_replace(*it, kKeys, L"[key removed]");
        for (const auto& [from, to] : {std::pair{std::wstring(profile), L"%USERPROFILE%"},
                                       std::pair{L"\\" + std::wstring(user) + L"\\",
                                                 L"\\%USERNAME%\\"}}) {
            if (from.size() > 3) {
                // (Busca a partir de cada troca: nunca entra em laço.)
                const std::wstring with = to;
                for (size_t at = 0; (at = line.find(from, at)) != std::wstring::npos;
                     at += with.size()) {
                    line.replace(at, from.size(), with);
                }
            }
        }
        size += line.size() + 1;
        if (size > maxChars) {
            break;
        }
        kept.push_back(std::move(line));
    }
    std::wstring text;
    for (auto it = kept.rbegin(); it != kept.rend(); ++it) {
        text += (text.empty() ? L"" : L"\n") + *it;
    }
    return text;
}

// "Reportar um problema": um arquivo (versões + log técnico, sem texto ditado
// e sem chaves) aberto no Bloco de Notas, para enviar a quem mantém o app.
void OpenProblemReport(bool withLog) {
    WCHAR folder[MAX_PATH];
    if (!platform::DataFolder(folder)) {
        return;
    }
    const std::wstring path = std::wstring(folder) + L"\\relatorio-problema.txt";
    std::wstring text = std::wstring(L"Relatório de problema - AI Voice Typing\r\n\r\nVersão: ") +
                        APP_VERSION + L"\r\nWindows: " + WindowsVersionText() +
                        L"\r\n\r\nO que aconteceu:\r\n\r\n\r\nO que era esperado:\r\n\r\n\r\n"
                        L"Passos para reproduzir:\r\n\r\n\r\n";
    if (withLog) {
        std::wstring log = LogExcerpt(60000);
        for (size_t at = 0; (at = log.find(L'\n', at)) != std::wstring::npos; at += 2) {
            log.insert(at, 1, L'\r');
        }
        text += L"Log técnico (últimas linhas; nada do que foi ditado, chaves removidas):\r\n" +
                log + L"\r\n";
    }
    const std::string utf8 = "\xEF\xBB\xBF" + WideToUtf8(text);
    HANDLE file = CreateFile(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                             FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        Log(L"Report not written: %u", GetLastError());
        return;
    }
    DWORD written;
    WriteFile(file, utf8.data(), (DWORD)utf8.size(), &written, nullptr);
    CloseHandle(file);
    ShellExecute(nullptr, L"open", L"notepad.exe", (L"\"" + path + L"\"").c_str(), nullptr,
                 SW_SHOWNORMAL);
}

// A página Sobre: o app, a versão, o relatório de problema e a privacidade.
void SettingsWindow::BuildAbout(float x, float w, float& y) {
    // O símbolo, o nome e o que ele faz.
    Widget mark;
    mark.kind = W::Mark;
    mark.r = D2D1::RectF(x, y, x + 72, y + 72);
    m_widgets.push_back(mark);
    const std::wstring version = APP_VERSION;
    AddText(x + 92, y + 8, w - 92,
            std::wstring(T(L"AI Voice Typing", L"Digitação por Voz com IA")) + L"  " +
                version.substr(0, version.rfind(L'.')),
            26, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    AddText(x + 92, y + 44, w - 92,
            T(L"AI voice dictation in any app.", L"Ditado por voz com IA em qualquer app."), 14,
            DWRITE_FONT_WEIGHT_NORMAL, 1);
    y += 72 + 22;
    y += AddText(x, y, std::min(w, 640.0f),
                 T(L"You speak, and finished text lands at your cursor, in the way you write.",
                   L"Você fala e o texto chega pronto no lugar do cursor, com o seu jeito de "
                   L"escrever."),
                 14, DWRITE_FONT_WEIGHT_NORMAL, 1) + 22;
    // Versão, Windows e licença.
    {
        const float top = y;
        Widget card;
        card.kind = W::Card;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        y += 16;
        const std::wstring facts[][2] = {
            {T(L"VERSION", L"VERSÃO"), APP_VERSION},
            {L"WINDOWS", WindowsVersionText()},
            {T(L"LICENSE", L"LICENÇA"),
             T(L"Open source components under the MIT license (LICENCA-TERCEIROS.txt)",
               L"Componentes de código aberto sob a licença MIT (LICENCA-TERCEIROS.txt)")},
        };
        for (const auto& [label, value] : facts) {
            AddText(x + 16, y, 90, label, 10, DWRITE_FONT_WEIGHT_MEDIUM, 2, true);
            y += AddText(x + 106, y - 2, w - 122, value, 13, DWRITE_FONT_WEIGHT_NORMAL, 0, true) +
                 6;
        }
        y += 10;
        m_widgets[cardIndex].r = D2D1::RectF(x, top, x + w, y);
        y += 12;
    }
    // Reportar um problema.
    {
        const float fbTop = y;
        Widget card;
        card.kind = W::Card;
        m_widgets.push_back(card);
        const size_t cardIndex = m_widgets.size() - 1;
        y += 16;
        y += AddText(x + 16, y, w - 32, T(L"Feedback", L"Feedback"), 16,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD) + 4;
        y += AddText(x + 16, y, w - 32,
                     T(L"Creates a report with the app and Windows versions and opens it in "
                       L"Notepad: describe the problem and send it to whoever maintains the app. "
                       L"Nothing you dictated goes in it.",
                       L"Gera um relatório com a versão do app e do Windows e abre no Bloco de "
                       L"Notas: descreva o problema e envie para quem mantém o app. Nada do que "
                       L"você ditou vai junto."),
                     13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) + 12;
        AddButton(x + 16, y, T(L"Report a problem", L"Reportar um problema"), ActFeedback, 0,
                  true, L"");
        y += 32 + 16;
        // O log técnico junto (ligado por padrão) e uma prévia do que vai.
        Widget withLog;
        withLog.kind = W::Toggle;
        withLog.act = ActFeedbackLog;
        withLog.on = m_withLog;
        withLog.r = D2D1::RectF(x + 16, y + 1, x + 56, y + 23);
        m_widgets.push_back(withLog);
        float h = AddText(x + 68, y, w - 84 - 150, T(L"Include the technical log",
                                                     L"Incluir o log técnico"),
                          14, DWRITE_FONT_WEIGHT_MEDIUM);
        h += 2 + AddText(x + 68, y + h + 2, w - 84 - 150,
                         T(L"The last lines of the app's log: times, versions, the apps you "
                           L"dictated into and provider errors. Never the dictated text; keys and "
                           L"your user name are removed. You can review it before sending.",
                           L"As últimas linhas do log do app: horários, versões, apps em que você "
                           L"ditou e erros dos provedores. Nunca o texto ditado; chaves e seu nome "
                           L"de usuário são removidos. Dá para revisar antes de enviar."),
                         12.5f, DWRITE_FONT_WEIGHT_NORMAL, 1);
        if (m_withLog) {
            const std::wstring label = m_showLog ? std::wstring(T(L"Hide", L"Esconder"))
                                                 : T(L"See what is included", L"Ver o que vai junto");
            const float lw = TextWidth(label, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false)) + 28;
            Widget& show = AddButton(0, y - 4, label, ActFeedbackLogShow, 0, false, nullptr, true);
            show.r = D2D1::RectF(x + w - 16 - lw, y - 4, x + w - 16, y + 28);
        }
        y += std::max(h, 24.0f) + 14;
        if (m_withLog && m_showLog) {
            const std::wstring log = LogExcerpt(1800);
            const float top = y;
            Widget box;
            box.kind = W::Card;
            m_widgets.push_back(box);
            const size_t boxIndex = m_widgets.size() - 1;
            y += 10 + AddText(x + 28, y + 10, w - 56,
                              log.empty() ? std::wstring(T(L"The log is empty.", L"O log está vazio."))
                                          : log,
                              11.5f, DWRITE_FONT_WEIGHT_NORMAL, 1, true) +
                 10;
            m_widgets[boxIndex].r = D2D1::RectF(x + 16, top, x + w - 16, y);
            y += 16;
        }
        m_widgets[cardIndex].r = D2D1::RectF(x, fbTop, x + w, y);
        y += 12;
    }
    AddSection(x, w, y, T(L"Privacy", L"Privacidade"));
    const std::wstring lines[] = {
        T(L"The audio goes only to the speech provider you set up, only with a key saved: "
          L"while you speak (live text, can be turned off) and when you stop. The transcript "
          L"then goes to the text provider for the style. With Command, the selected text "
          L"goes too.",
          L"O áudio vai só para o provedor de voz que você configurou e só com uma chave salva: "
          L"enquanto você fala (texto ao vivo, dá para desligar) e quando você para. A "
          L"transcrição então vai ao provedor de texto para o estilo. No Comando, o texto "
          L"selecionado vai junto."),
        T(L"Whatever you dictate (CNPJ, names, customer data) reaches those cloud providers: "
          L"check their data policy, or use a style without AI to send only the audio.",
          L"Tudo o que você dita (CNPJ, nomes, dados de clientes) chega a esses provedores na "
          L"nuvem: confira a política de dados deles, ou use um estilo sem IA para enviar só o "
          L"áudio."),
        T(L"What you dictate is saved to disk only if you turn on \"Save the history to a "
          L"file\" (General; off by default). Otherwise the history stays in memory and goes "
          L"when the app closes. The log (log.txt) never has the dictated text.",
          L"O que você dita só é gravado em disco se você ligar \"Salvar o histórico em "
          L"arquivo\" (Geral; vem desligado). Fora isso, o histórico fica na memória e some "
          L"quando o app fecha. O log (log.txt) nunca tem o texto ditado."),
        T(L"Meeting mode: the meeting's audio goes to the speech provider and the transcript is "
          L"saved to disk (reunioes folder). Only if you ask for the minutes does the transcript "
          L"go to the text provider.",
          L"Modo reunião: o áudio da reunião vai ao provedor de voz e a transcrição é gravada em "
          L"disco (pasta reunioes). Só se você pedir a ata a transcrição vai ao provedor de "
          L"texto."),
        T(L"The keys are stored encrypted for your Windows account.",
          L"As chaves ficam criptografadas para a sua conta do Windows."),
    };
    for (const std::wstring& line : lines) {
        y += AddText(x, y, w, L"•  " + line, 13.5f, DWRITE_FONT_WEIGHT_NORMAL, 1) + 6;
    }
}

void SettingsWindow::DrawWidget(const Widget& w, bool hover) {
    const SettingsPalette& p = m_palette;
    auto text = [&](const std::wstring& s, IDWriteTextFormat* format, D2D1_RECT_F r,
                    D2D1_COLOR_F color) {
        if (!format || s.empty()) {
            return;
        }
        m_brush->SetColor(color);
        m_target->DrawText(s.c_str(), (UINT32)s.size(), format, r, m_brush.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);
    };
    auto round = [&](D2D1_RECT_F r, float radius, D2D1_COLOR_F fill, D2D1_COLOR_F stroke) {
        if (fill.a > 0) {
            m_brush->SetColor(fill);
            m_target->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), m_brush.Get());
        }
        if (stroke.a > 0) {
            m_brush->SetColor(stroke);
            m_target->DrawRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                                              r.bottom - 0.5f),
                                  radius, radius),
                m_brush.Get(), 1);
        }
    };
    const D2D1_COLOR_F none = D2D1::ColorF(0, 0);
    switch (w.kind) {
        case W::Text:
            text(w.text, Format(w.size, w.weight, w.mono), w.r, Tone(w.tone));
            break;
        case W::Wrapped:
            if (w.layout) {
                m_brush->SetColor(Tone(w.tone));
                m_target->DrawTextLayout(D2D1::Point2F(w.r.left, w.r.top), w.layout.Get(),
                                         m_brush.Get());
            }
            break;
        case W::Card:
            // (A card that opens: a hint of the hover.)
            round(w.r, 12, hover && w.act != ActNone ? Mix(p.surface, p.text, 0.03f) : p.surface,
                  w.on ? p.accentLine : hover && w.act != ActNone ? p.lineStrong : p.line);
            break;
        case W::Swatch: {
            // An accent preset: a dot, ringed when chosen.
            const D2D1_POINT_2F center{(w.r.left + w.r.right) / 2, (w.r.top + w.r.bottom) / 2};
            const float radius = (w.r.right - w.r.left) / 2;
            if (w.on || hover) {
                m_brush->SetColor(w.on ? p.text : p.lineStrong);
                m_target->DrawEllipse(D2D1::Ellipse(center, radius - 1, radius - 1),
                                      m_brush.Get(), 2);
            }
            m_brush->SetColor(Rgba(ParseAccent(WideToUtf8(w.text)).value_or(0xD7FF3F)));
            m_target->FillEllipse(D2D1::Ellipse(center, radius - 5, radius - 5), m_brush.Get());
            break;
        }
        case W::ColorSquare:
        case W::HueStrip: {
            auto gradient = [&](std::initializer_list<D2D1_GRADIENT_STOP> stops,
                                D2D1_POINT_2F from, D2D1_POINT_2F to) {
                ComPtr<ID2D1GradientStopCollection> collection;
                ComPtr<ID2D1LinearGradientBrush> brush;
                if (SUCCEEDED(m_target->CreateGradientStopCollection(
                        stops.begin(), (UINT32)stops.size(), collection.GetAddressOf()))) {
                    m_target->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(from, to), collection.Get(),
                        brush.GetAddressOf());
                }
                if (brush) {
                    m_target->FillRoundedRectangle(D2D1::RoundedRect(w.r, 6, 6), brush.Get());
                }
            };
            const D2D1_COLOR_F white = D2D1::ColorF(1, 1, 1, 1);
            const D2D1_COLOR_F clear = D2D1::ColorF(1, 1, 1, 0);
            if (w.kind == W::ColorSquare) {
                m_brush->SetColor(Rgba(HsvToRgb(m_pickH, 1, 1)));
                m_target->FillRoundedRectangle(D2D1::RoundedRect(w.r, 6, 6), m_brush.Get());
                gradient({{0, white}, {1, clear}}, {w.r.left, 0}, {w.r.right, 0});
                gradient({{0, D2D1::ColorF(0, 0, 0, 0)}, {1, D2D1::ColorF(0, 0, 0, 1)}},
                         {0, w.r.top}, {0, w.r.bottom});
                const D2D1_POINT_2F at{w.r.left + m_pickS * (w.r.right - w.r.left),
                                       w.r.top + (1 - m_pickV) * (w.r.bottom - w.r.top)};
                m_brush->SetColor(Rgba(0x000000, 0.5f));
                m_target->DrawEllipse(D2D1::Ellipse(at, 7, 7), m_brush.Get(), 1);
                m_brush->SetColor(Rgba(0xFFFFFF));
                m_target->DrawEllipse(D2D1::Ellipse(at, 6, 6), m_brush.Get(), 2);
            } else {
                std::vector<D2D1_GRADIENT_STOP> stops;
                for (int i = 0; i <= 6; i++) {
                    stops.push_back({i / 6.0f, Rgba(HsvToRgb(i * 60.0f, 1, 1))});
                }
                ComPtr<ID2D1GradientStopCollection> collection;
                ComPtr<ID2D1LinearGradientBrush> brush;
                if (SUCCEEDED(m_target->CreateGradientStopCollection(
                        stops.data(), (UINT32)stops.size(), collection.GetAddressOf())) &&
                    SUCCEEDED(m_target->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties({w.r.left, 0}, {w.r.right, 0}),
                        collection.Get(), brush.GetAddressOf()))) {
                    m_target->FillRoundedRectangle(D2D1::RoundedRect(w.r, 7, 7), brush.Get());
                }
                const float hx = w.r.left + m_pickH / 360 * (w.r.right - w.r.left);
                m_brush->SetColor(Rgba(0xFFFFFF));
                m_target->DrawRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(hx - 3, w.r.top - 2, hx + 3, w.r.bottom + 2), 3,
                                      3),
                    m_brush.Get(), 2);
            }
            break;
        }
        case W::Mark: {
            const std::optional<D2D1_COLOR_F> accent = CustomAccent();
            DrawMark(m_target.Get(), {w.r.left, w.r.top}, w.r.right - w.r.left, false,
                     accent ? Mix(*accent, Rgba(0xFFFFFF), 0.3f) : Rgba(0xEBFF8F),
                     accent ? Mix(*accent, Rgba(0x000000), 0.15f) : Rgba(0xB9E01F));
            break;
        }
        case W::LinkRow: {
            round(w.r, 9, hover ? p.hover : none, none);
            text(L"", Format(12, DWRITE_FONT_WEIGHT_NORMAL, false, false, true),
                 D2D1::RectF(w.r.right - 28, w.r.top, w.r.right - 8, w.r.bottom),
                 hover ? p.text : p.text3);
            IDWriteTextFormat* labelFont = Format(13.5f, DWRITE_FONT_WEIGHT_MEDIUM, false);
            const float labelW = TextWidth(w.text, labelFont);
            text(w.text, labelFont, D2D1::RectF(w.r.left + 8, w.r.top, w.r.right - 30, w.r.bottom),
                 p.text);
            // The address, so it's clear where it goes.
            std::wstring host = Utf8ToWide(w.sarg);
            for (PCWSTR prefix : {L"https://", L"www."}) {
                if (host.starts_with(prefix)) {
                    host = host.substr(wcslen(prefix));
                }
            }
            host = host.substr(0, host.find(L'/'));
            if (IDWriteTextFormat* hostFont = Format(11.5f, DWRITE_FONT_WEIGHT_NORMAL, true)) {
                hostFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                text(host, hostFont,
                     D2D1::RectF(w.r.left + 16 + labelW, w.r.top, w.r.right - 32, w.r.bottom),
                     p.text3);
                hostFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            break;
        }
        case W::Divider:
            m_brush->SetColor(p.line);
            m_target->FillRectangle(w.r, m_brush.Get());
            break;
        case W::Button: {
            if (!w.enabled) {
                // (Not yet: the wizard's Next without a key.)
                round(w.r, 9, p.surface2, p.line);
                text(w.text, Format(13, DWRITE_FONT_WEIGHT_SEMI_BOLD, false),
                     D2D1::RectF(w.r.left + 14, w.r.top, w.r.right - 8, w.r.bottom), p.text3);
                break;
            }
            D2D1_COLOR_F fill = w.primary ? p.accent : w.ghost ? none : p.surface;
            if (hover) {
                fill = w.primary ? Mix(p.accent, Rgba(0xFFFFFF), 0.15f) : p.hover;
            }
            round(w.r, 9, fill, w.primary || w.ghost ? none : p.lineStrong);
            const D2D1_COLOR_F color = w.primary ? p.onAccent : p.text;
            float tx = w.r.left + 14;
            if (!w.icon.empty()) {
                const bool alone = w.text.empty();
                // (Trailing: after the text, like "Next →".)
                const float ix = w.trailing ? w.r.right - 32 : tx - 2;
                text(w.icon, Format(14, DWRITE_FONT_WEIGHT_NORMAL, false, false, true),
                     alone ? w.r : D2D1::RectF(ix, w.r.top, ix + 20, w.r.bottom),
                     w.primary ? color : p.text2);
                tx += w.trailing ? 0 : 22;
            }
            text(w.text, Format(13, w.primary ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_MEDIUM, false),
                 D2D1::RectF(tx, w.r.top, w.r.right - 8, w.r.bottom), color);
            break;
        }
        case W::Toggle: {
            const float h = w.r.bottom - w.r.top;
            const D2D1_RECT_F track = D2D1::RectF(w.r.right - 40, w.r.top, w.r.right, w.r.top + h);
            round(track, h / 2, w.on ? p.accent : p.surface2, w.on ? none : p.lineStrong);
            const float knob = h - 6;
            // (It slides when switched.)
            const float on = SlideAt(w, w.on ? 1.0f : 0.0f);
            const float kx = track.left + 3 + (track.right - 3 - knob - track.left - 3) * on;
            m_brush->SetColor(w.on ? p.onAccent : p.text2);
            m_target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx + knob / 2, track.top + h / 2),
                                                knob / 2, knob / 2),
                                  m_brush.Get());
            break;
        }
        case W::Segment: {
            round(w.r, 9, p.surface2, p.line);
            const float sw = (w.r.right - w.r.left - 6) / std::max<size_t>(1, w.options.size());
            // The chosen cell slides from the one chosen before.
            const float at = SlideAt(w, (float)w.selected);
            round(D2D1::RectF(w.r.left + 3 + sw * at, w.r.top + 3, w.r.left + 3 + sw * (at + 1),
                              w.r.bottom - 3),
                  7, m_dark ? p.surface : Rgba(0xFFFFFF), p.line);
            for (size_t i = 0; i < w.options.size(); i++) {
                const D2D1_RECT_F cell = D2D1::RectF(w.r.left + 3 + sw * i, w.r.top + 3,
                                                     w.r.left + 3 + sw * (i + 1), w.r.bottom - 3);
                IDWriteTextFormat* format = Format(13, (int)i == w.selected ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                                                           : DWRITE_FONT_WEIGHT_NORMAL,
                                                   false);
                if (format) {
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    text(w.options[i], format, cell, (int)i == w.selected ? p.text : p.text2);
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
            }
            break;
        }
        case W::Select: {
            round(w.r, 9, hover ? p.hover : p.surface2, p.lineStrong);
            if (w.selected >= 0 && w.selected < (int)w.options.size()) {
                float tx = w.r.left + 12;
                if (w.selected < (int)w.flags.size() && !w.flags[w.selected].empty()) {
                    const float middle = (w.r.top + w.r.bottom) / 2;
                    const D2D1_RECT_F flag = D2D1::RectF(tx, middle - 7, tx + 21, middle + 7);
                    m_flags.Draw(m_target.Get(), m_brush.Get(),
                                 Format(7, DWRITE_FONT_WEIGHT_BOLD, true), w.flags[w.selected],
                                 flag, p.text);
                    tx += 29;
                }
                text(w.options[w.selected], Format(13, DWRITE_FONT_WEIGHT_NORMAL, false),
                     D2D1::RectF(tx, w.r.top, w.r.right - 30, w.r.bottom), p.text);
            }
            text(L"", Format(11, DWRITE_FONT_WEIGHT_NORMAL, false, false, true),
                 D2D1::RectF(w.r.right - 28, w.r.top, w.r.right - 8, w.r.bottom), p.text2);
            break;
        }
        case W::Edit:
            round(w.r, 9, p.surface2, p.lineStrong);
            break;
        case W::Keycap: {
            round(D2D1::RectF(w.r.left, w.r.top + 3, w.r.right, w.r.bottom + 3), 9,
                  p.lineStrong, none);
            round(w.r, 9, p.surface2, p.lineStrong);
            IDWriteTextFormat* format = Format(14, DWRITE_FONT_WEIGHT_MEDIUM, true);
            if (format) {
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                text(w.text, format, w.r, p.text);
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            break;
        }
        case W::Chip: {
            round(w.r, 15, w.on ? (hover ? p.accentSoft : none) : p.surface2,
                  w.on ? p.accentLine : p.line);
            text(w.text, Format(13, DWRITE_FONT_WEIGHT_NORMAL, false),
                 D2D1::RectF(w.r.left + 12, w.r.top, w.r.right - (w.on ? 10 : 28), w.r.bottom),
                 w.on ? p.accentText : p.text);
            if (!w.on) {
                text(L"", Format(9, DWRITE_FONT_WEIGHT_NORMAL, false, false, true),
                     D2D1::RectF(w.r.right - 26, w.r.top, w.r.right - 8, w.r.bottom),
                     hover ? p.danger : p.text3);
            }
            break;
        }
        case W::Badge:
            // (Primary: filled, like FlowVoice's "Recommended".)
            round(w.r, 6, w.primary ? p.accent : w.on ? p.accentSoft : p.surface2,
                  w.primary ? none : w.on ? p.accentLine : p.line);
            if (IDWriteTextFormat* format = Format(11, DWRITE_FONT_WEIGHT_MEDIUM, true)) {
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                text(w.text, format, w.r,
                     w.primary ? p.onAccent : w.on ? p.accentText : p.text2);
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            break;
        case W::StepLabel: {
            // "01 Look": the number (a tick once done), then the name.
            const D2D1_COLOR_F ink = w.selected ? p.text : w.on ? p.text2 : p.text3;
            const D2D1_RECT_F dot = D2D1::RectF(w.r.left, w.r.top + 3, w.r.left + 20, w.r.top + 23);
            if (w.on) {
                round(dot, 10, p.accent, none);
                if (IDWriteTextFormat* format = Format(9, DWRITE_FONT_WEIGHT_BOLD, false, false, true)) {
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    text(kIconCheck, format, dot, p.onAccent);
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
            } else {
                WCHAR number[8];
                swprintf_s(number, L"%02d", w.arg);
                text(number, Format(11, DWRITE_FONT_WEIGHT_MEDIUM, true),
                     D2D1::RectF(dot.left, dot.top, dot.left + 22, dot.bottom),
                     w.selected ? p.accentText : p.text3);
            }
            text(w.text,
                 Format(12.5f, w.selected ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                        false),
                 D2D1::RectF(w.r.left + 28, w.r.top, w.r.right - 4, w.r.bottom),
                 hover ? p.text : ink);
            break;
        }
        case W::WizardTrack: {
            // The rail, the fill up to this step (it slides from the last
            // one), a tick per step and the head.
            round(w.r, 2, p.line, none);
            const float at = SlideAt(w, (float)w.selected) / kWizardSteps;
            const float right = w.r.left + (w.r.right - w.r.left) * at;
            round(D2D1::RectF(w.r.left, w.r.top, right, w.r.bottom), 2, p.accent, none);
            m_brush->SetColor(p.lineStrong);
            for (int i = 1; i < kWizardSteps; i++) {
                const float tx = w.r.left + (w.r.right - w.r.left) * i / kWizardSteps;
                if (tx > right + 2) {
                    m_target->FillRectangle(D2D1::RectF(tx - 0.5f, w.r.top - 2, tx + 0.5f, w.r.bottom + 2),
                                            m_brush.Get());
                }
            }
            const D2D1_POINT_2F head{right, (w.r.top + w.r.bottom) / 2};
            m_brush->SetColor(WithAlpha(p.accent, 0.25f));
            m_target->FillEllipse(D2D1::Ellipse(head, 8, 8), m_brush.Get());
            m_brush->SetColor(p.accent);
            m_target->FillEllipse(D2D1::Ellipse(head, 4.5f, 4.5f), m_brush.Get());
            break;
        }
        case W::Radio: {
            const D2D1_POINT_2F center{(w.r.left + w.r.right) / 2, (w.r.top + w.r.bottom) / 2};
            const float radius = (w.r.right - w.r.left) / 2;
            if (w.on) {
                m_brush->SetColor(p.accent);
                m_target->FillEllipse(D2D1::Ellipse(center, radius, radius), m_brush.Get());
                if (IDWriteTextFormat* format = Format(10, DWRITE_FONT_WEIGHT_BOLD, false, false, true)) {
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    text(kIconCheck, format, w.r, p.onAccent);
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
            } else {
                m_brush->SetColor(hover ? p.text2 : p.lineStrong);
                m_target->DrawEllipse(D2D1::Ellipse(center, radius - 1, radius - 1), m_brush.Get(), 1.5f);
            }
            break;
        }
        case W::ProviderChip:
            round(w.r, 10, w.on ? p.accentSoft : hover ? p.hover : p.surface,
                  w.on ? p.accentLine : p.lineStrong);
            DrawLogo(w.sarg, D2D1::RectF(w.r.left + 10, w.r.top + 8, w.r.left + 30, w.r.top + 28));
            text(w.text, Format(13, DWRITE_FONT_WEIGHT_MEDIUM, false),
                 D2D1::RectF(w.r.left + 38, w.r.top, w.r.right - 8, w.r.bottom),
                 w.on ? p.accentText : p.text);
            break;
        case W::CapsulePreview: {
            // A colorful "wallpaper" and the bar on it, in the chosen look
            // (here a tint and an edge; in the bar, Windows' own blur).
            round(w.r, 12, Rgba(0x1B2030), none);
            m_target->PushAxisAlignedClip(w.r, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            const float width = w.r.right - w.r.left;
            const UINT32 blobs[] = {0xFF5FA2, 0x4F8CFF, 0xFFC24F};
            for (int i = 0; i < 3; i++) {
                m_brush->SetColor(Rgba(blobs[i], 0.85f));
                m_target->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(w.r.left + width * (0.22f + 0.28f * i),
                                                w.r.top + (i == 1 ? 30.0f : 62.0f)),
                                  34, 26),
                    m_brush.Get());
            }
            m_target->PopAxisAlignedClip();
            const D2D1_RECT_F pill = D2D1::RectF(w.r.left + 18, w.r.top + 28, w.r.right - 18,
                                                 w.r.top + 64);
            const bool solid = w.sarg == "solid";
            const float alpha = solid ? 1.0f : w.sarg == "glass" ? 0.42f : 0.68f;
            round(pill, 18, Rgba(0x111114, alpha),
                  solid ? Rgba(0x2A2A30) : Rgba(0xFFFFFF, w.sarg == "glass" ? 0.45f : 0.2f));
            // The level bars (still: nothing repaints for them) and what was
            // said.
            const float heights[] = {5, 9, 14, 8, 12, 6, 10, 4};
            m_brush->SetColor(p.accent);
            for (int i = 0; i < 8; i++) {
                const float bh = heights[i];
                const float bx = pill.left + 18 + i * 5.0f;
                const float middle = (pill.top + pill.bottom) / 2;
                m_target->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(bx, middle - bh / 2, bx + 2.5f, middle + bh / 2), 1.2f, 1.2f),
                    m_brush.Get());
            }
            text(w.text, Format(12.5f, DWRITE_FONT_WEIGHT_NORMAL, false),
                 D2D1::RectF(pill.left + 70, pill.top, pill.right - 14, pill.bottom), Rgba(0xF2F2F2));
            break;
        }
        case W::Illustration: {
            // The option's picture: it moves with its control (same slide).
            round(w.r, 10, p.surface2, p.line);
            const float t = SlideAt(w, (float)w.selected);
            const float cx = (w.r.left + w.r.right) / 2;
            const float cy = (w.r.top + w.r.bottom) / 2;
            m_target->PushAxisAlignedClip(w.r, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            IDWriteTextFormat* icons = Format(20, DWRITE_FONT_WEIGHT_NORMAL, false, false, true);
            if (icons) {
                icons->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            }
            switch (w.act) {
                case ActPosition: {
                    // A screen, the bar at its bottom or top.
                    const D2D1_RECT_F screen =
                        D2D1::RectF(w.r.left + 16, w.r.top + 9, w.r.right - 16, w.r.bottom - 9);
                    round(screen, 5, p.surface, p.lineStrong);
                    const float by = screen.bottom - 10 + (screen.top + 4 - (screen.bottom - 10)) * t;
                    round(D2D1::RectF(cx - 15, by, cx + 15, by + 6), 3, p.accent, none);
                    break;
                }
                case ActMode: {
                    // The key's presses over the recording: two taps, or one
                    // long press.
                    text(T(L"key", L"tecla"), Format(8.5f, DWRITE_FONT_WEIGHT_NORMAL, true),
                         D2D1::RectF(w.r.left + 8, w.r.top + 12, w.r.left + 40, w.r.top + 26), p.text3);
                    text(T(L"rec", L"grava"), Format(8.5f, DWRITE_FONT_WEIGHT_NORMAL, true),
                         D2D1::RectF(w.r.left + 8, w.r.top + 36, w.r.left + 40, w.r.top + 50), p.text3);
                    const float left = w.r.left + 42;
                    const float right = w.r.right - 8;
                    const float a = left + (right - left) * 0.15f;
                    const float b = left + (right - left) * 0.85f;
                    round(D2D1::RectF(a, w.r.top + 15, a + (b - a) * t + 4 * (1 - t), w.r.top + 23), 2,
                          WithAlpha(p.text2, 1), none);
                    round(D2D1::RectF(b - 4, w.r.top + 15, b, w.r.top + 23), 2,
                          WithAlpha(p.text2, 1 - t), none);
                    round(D2D1::RectF(a, w.r.top + 39, b, w.r.top + 47), 2, p.accent, none);
                    break;
                }
                case ActAutoPaste: {
                    // A field filling with text, or the clipboard holding it.
                    const D2D1_RECT_F field =
                        D2D1::RectF(w.r.left + 10, cy - 11, w.r.right - 34, cy + 11);
                    round(field, 5, p.surface, p.lineStrong);
                    const float lw = (field.right - field.left - 16) * t;
                    round(D2D1::RectF(field.left + 7, cy - 2, field.left + 7 + lw, cy + 2), 2, p.text2,
                          none);
                    m_brush->SetColor(p.accent);
                    m_target->FillRectangle(
                        D2D1::RectF(field.left + 8 + lw, cy - 6, field.left + 9.5f + lw, cy + 6),
                        m_brush.Get());
                    if (icons) {
                        text(kIconPaste, icons, D2D1::RectF(w.r.right - 32, cy - 12, w.r.right - 6, cy + 12),
                             Mix(p.accent, p.text3, t));
                    }
                    break;
                }
                case ActSounds: {
                    if (icons) {
                        // A speaker, playing or muted.
                        constexpr WCHAR kVolume[] = L"";
                        constexpr WCHAR kMuted[] = L"";
                        const D2D1_RECT_F box = D2D1::RectF(cx - 16, cy - 14, cx + 16, cy + 14);
                        text(kVolume, icons, box, WithAlpha(p.text, t));
                        text(kMuted, icons, box, WithAlpha(p.text3, 1 - t));
                    }
                    break;
                }
            }
            if (icons) {
                icons->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            m_target->PopAxisAlignedClip();
            break;
        }
        case W::Seal: {
            // The test worked: a disc pops in with its tick, a ripple goes out.
            const float e = std::clamp((GetTickCount64() - m_celebratedAt) / 520.0f, 0.0f, 1.0f);
            const float pop = 1 + 0.18f * std::sin(e * 3.1416f) * (1 - e);
            const D2D1_POINT_2F center{(w.r.left + w.r.right) / 2, (w.r.top + w.r.bottom) / 2};
            const float ripple = std::clamp((GetTickCount64() - m_celebratedAt) / 900.0f, 0.0f, 1.0f);
            if (ripple < 1) {
                m_brush->SetColor(WithAlpha(p.accent, 0.5f * (1 - ripple)));
                const float rr = 21 + 14 * EaseOutCubic(ripple);
                m_target->DrawEllipse(D2D1::Ellipse(center, rr, rr), m_brush.Get(), 2);
            }
            const float radius = 21 * EaseOutCubic(e) * pop;
            m_brush->SetColor(p.accent);
            m_target->FillEllipse(D2D1::Ellipse(center, radius, radius), m_brush.Get());
            if (IDWriteTextFormat* format = Format(18, DWRITE_FONT_WEIGHT_BOLD, false, false, true)) {
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                text(kIconCheck, format, w.r, WithAlpha(p.onAccent, EaseOutCubic(e)));
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            break;
        }
        case W::ProviderHead: {
            if (hover) {
                round(D2D1::RectF(w.r.left + 1, w.r.top + 1, w.r.right - 1, w.r.bottom - 1), 11,
                      Mix(p.surface, p.text, 0.03f), none);
            }
            const D2D1_RECT_F logo =
                D2D1::RectF(w.r.left + 16, w.r.top + 16, w.r.left + 44, w.r.top + 44);
            DrawLogo(w.sarg, logo);
            if (w.on) {
                // A key is saved: a green light on the mark.
                const D2D1_POINT_2F led{logo.right - 1, logo.bottom - 1};
                m_brush->SetColor(p.surface);
                m_target->FillEllipse(D2D1::Ellipse(led, 5, 5), m_brush.Get());
                m_brush->SetColor(p.ok);
                m_target->FillEllipse(D2D1::Ellipse(led, 3.5f, 3.5f), m_brush.Get());
            }
            // The chevron turns as the card opens.
            const D2D1_POINT_2F center{w.r.right - 28, (w.r.top + w.r.bottom) / 2};
            D2D1_MATRIX_3X2_F old;
            m_target->GetTransform(&old);
            m_target->SetTransform(
                D2D1::Matrix3x2F::Rotation(180 * SlideAt(w, w.selected ? 1.0f : 0.0f), center) * old);
            if (IDWriteTextFormat* format = Format(12, DWRITE_FONT_WEIGHT_NORMAL, false, false, true)) {
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                text(kIconChevronDown, format,
                     D2D1::RectF(center.x - 12, center.y - 12, center.x + 12, center.y + 12),
                     hover ? p.text : p.text2);
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            m_target->SetTransform(old);
            break;
        }
        case W::Logo: {
            // A mark in the header's stack: ringed by the page, it rises
            // under the mouse.
            const float lift = hover ? -2.0f : 0.0f;
            const D2D1_RECT_F r = D2D1::RectF(w.r.left, w.r.top + lift, w.r.right, w.r.bottom + lift);
            round(D2D1::RectF(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2), 8, p.bg, none);
            DrawLogo(w.sarg, r);
            break;
        }
        case W::OrderRow: {
            // (A row that just moved slides into its place.)
            const float dy = SlideAt(w, 0) * 44;
            const D2D1_RECT_F r = D2D1::RectF(w.r.left, w.r.top + dy, w.r.right, w.r.bottom + dy);
            round(r, 10, p.surface, p.line);
            text(std::to_wstring(w.selected + 1), Format(12, DWRITE_FONT_WEIGHT_NORMAL, true),
                 D2D1::RectF(r.left + 14, r.top, r.left + 30, r.bottom), p.text3);
            const D2D1_RECT_F logo = D2D1::RectF(r.left + 34, r.top + 11, r.left + 52, r.top + 29);
            DrawLogo(w.sarg.substr(w.sarg.find('|') + 1), logo);
            if (!w.on) {
                // Without a key: dimmed.
                m_brush->SetColor(WithAlpha(p.surface, 0.6f));
                m_target->FillRoundedRectangle(D2D1::RoundedRect(logo, 4.5f, 4.5f), m_brush.Get());
            }
            // (In a narrow column the name keeps the room: the dimmed row
            // already says it, FlowVoice's.)
            const bool roomy = r.right - r.left >= 380;
            text(w.text, Format(13.5f, DWRITE_FONT_WEIGHT_MEDIUM, false),
                 D2D1::RectF(r.left + 62, r.top, r.right - (roomy && !w.on ? 150 : 76), r.bottom),
                 w.on ? p.text : p.text3);
            if (!w.on && roomy) {
                if (IDWriteTextFormat* format = Format(11, DWRITE_FONT_WEIGHT_NORMAL, true)) {
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    text(T(L"no key", L"sem chave"), format,
                         D2D1::RectF(r.right - 160, r.top, r.right - 76, r.bottom), p.text3);
                    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
            }
            break;
        }
        case W::Hotkey: {
            round(w.r, 9, w.on ? p.accentSoft : (hover ? p.hover : p.surface2),
                  w.on ? p.accentLine : p.lineStrong);
            text(w.text.empty() ? T(L"Off", L"Desligado") : w.text,
                 Format(13, DWRITE_FONT_WEIGHT_MEDIUM, true),
                 D2D1::RectF(w.r.left + 12, w.r.top, w.r.right - 36, w.r.bottom),
                 w.text.empty() ? p.text3 : p.text);
            if (!w.on && !w.text.empty()) {
                text(L"", Format(10, DWRITE_FONT_WEIGHT_NORMAL, false, false, true),
                     D2D1::RectF(w.r.right - 32, w.r.top, w.r.right - 8, w.r.bottom), p.text3);
            }
            break;
        }
    }
}

void SettingsWindow::DrawRail() {
    const SettingsPalette& p = m_palette;
    RECT client;
    GetClientRect(m_hwnd, &client);
    const float h = client.bottom / Dpi();
    m_brush->SetColor(m_glass ? WithAlpha(p.rail, 0.5f) : p.rail);
    m_target->FillRectangle(D2D1::RectF(0, 0, kRailW, h), m_brush.Get());
    m_brush->SetColor(p.line);
    m_target->FillRectangle(D2D1::RectF(kRailW - 1, 0, kRailW, h), m_brush.Get());
    // The mark (FlowVoice's), its caret in the accent.
    const std::optional<D2D1_COLOR_F> accent = CustomAccent();
    DrawMark(m_target.Get(), {20, 22}, 32, false,
             accent ? Mix(*accent, Rgba(0xFFFFFF), 0.3f) : Rgba(0xEBFF8F),
             accent ? Mix(*accent, Rgba(0x000000), 0.15f) : Rgba(0xB9E01F));
    auto railText = [&](const std::wstring& s, IDWriteTextFormat* format, D2D1_RECT_F r) {
        m_target->DrawText(s.c_str(), (UINT32)s.size(), format, r, m_brush.Get());
    };
    if (IDWriteTextFormat* format = Format(14, DWRITE_FONT_WEIGHT_SEMI_BOLD, false)) {
        m_brush->SetColor(p.text);
        railText(L"AI Voice Typing", format, D2D1::RectF(62, 22, kRailW - 12, 54));
    }
    struct Item {
        Page page;
        PCWSTR icon;
        std::wstring label;
        std::wstring group;
    };
    const Item items[] = {
        {Page::Home, L"", T(L"Home", L"Início"), T(L"USE", L"USAR")},
        {Page::Styles, L"", T(L"Styles", L"Estilos"), L""},
        {Page::Providers, L"", T(L"Providers", L"Provedores"), T(L"SET UP", L"CONFIGURAR")},
        {Page::Speech, L"", T(L"Speech", L"Transcrição"), L""},
        {Page::Shortcuts, L"", T(L"Shortcuts", L"Atalhos"), L""},
        {Page::General, L"", T(L"General", L"Geral"), L""},
        {Page::About, L"", T(L"About", L"Sobre"), L"-"},
    };
    float y = 78;
    for (int i = 0; i < (int)std::size(items); i++) {
        const Item& item = items[i];
        if (!item.group.empty()) {
            y += 12;
            if (item.group != L"-") {
                if (IDWriteTextFormat* format = Format(10, DWRITE_FONT_WEIGHT_MEDIUM, true)) {
                    m_brush->SetColor(p.text3);
                    railText(item.group, format, D2D1::RectF(26, y, kRailW - 12, y + 20));
                }
                y += 24;
            }
        }
        const D2D1_RECT_F row = D2D1::RectF(12, y, kRailW - 12, y + 36);
        const bool active = m_page == item.page;
        if (active || m_hoverNav == i) {
            m_brush->SetColor(active ? p.railActive : p.hover);
            m_target->FillRoundedRectangle(D2D1::RoundedRect(row, 8, 8), m_brush.Get());
        }
        if (active) {
            m_brush->SetColor(p.accentText);
            m_target->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(12, y + 9, 15, y + 27), 1.5f, 1.5f), m_brush.Get());
        }
        if (IDWriteTextFormat* icon = Format(15, DWRITE_FONT_WEIGHT_NORMAL, false, false, true)) {
            m_brush->SetColor(active ? p.accentText : p.text2);
            railText(item.icon, icon, D2D1::RectF(24, y, 46, y + 36));
        }
        if (IDWriteTextFormat* format = Format(13.5f, active ? DWRITE_FONT_WEIGHT_SEMI_BOLD
                                                            : DWRITE_FONT_WEIGHT_NORMAL, false)) {
            m_brush->SetColor(active ? p.text : p.text2);
            railText(item.label, format, D2D1::RectF(54, y, kRailW - 16, y + 36));
        }
        y += 38;
    }
}

int SettingsWindow::HitNav(float x, float y) const {
    if (x < 12 || x > kRailW - 12) {
        return -1;
    }
    // Same walk as DrawRail.
    const bool groups[] = {true, false, true, false, false, false, true};
    const bool labels[] = {true, false, true, false, false, false, false};
    float top = 78;
    for (int i = 0; i < 7; i++) {
        if (groups[i]) {
            top += 12;
            if (labels[i]) {
                top += 24;
            }
        }
        if (y >= top && y < top + 36) {
            return i;
        }
        top += 38;
    }
    return -1;
}

void SettingsWindow::DrawSelectPopup() {
    if (m_popup < 0) {
        return;
    }
    const Widget& w = m_widgets[m_popup];
    const SettingsPalette& p = m_palette;
    const D2D1_RECT_F r = m_popupRect;
    // It opens with a quick fade and scale, from the field's side.
    const float open = EaseOutCubic(std::min(1.0f, (GetTickCount64() - m_popupStart) / 140.0f));
    D2D1_MATRIX_3X2_F old;
    m_target->GetTransform(&old);
    if (open < 1) {
        const bool below = r.top >= w.r.bottom;
        m_target->SetTransform(
            D2D1::Matrix3x2F::Scale(1, 0.96f + 0.04f * open,
                                    D2D1::Point2F(r.left, below ? r.top : r.bottom)) *
            old);
        m_target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                  D2D1::IdentityMatrix(), open),
                            nullptr);
    }
    for (int i = 6; i >= 0; i--) {
        m_brush->SetColor(Rgba(0x000000, 0.05f * (1 - i / 7.0f)));
        m_target->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(r.left - i, r.top - i + 4, r.right + i, r.bottom + i + 4),
                              10 + i, 10 + i),
            m_brush.Get());
    }
    m_brush->SetColor(m_dark ? p.surface : Rgba(0xFFFFFF));
    m_target->FillRoundedRectangle(D2D1::RoundedRect(r, 10, 10), m_brush.Get());
    m_brush->SetColor(p.lineStrong);
    m_target->DrawRoundedRectangle(D2D1::RoundedRect(r, 10, 10), m_brush.Get(), 1);
    m_target->PushAxisAlignedClip(D2D1::RectF(r.left, r.top + 4, r.right, r.bottom - 4),
                                  D2D1_ANTIALIAS_MODE_ALIASED);
    IDWriteTextFormat* format = Format(13, DWRITE_FONT_WEIGHT_NORMAL, false);
    const int count = (int)w.options.size();
    const float contentH = count * 32.0f + 8;
    const float height = r.bottom - r.top;
    // Only the rows in view (the language list has ~100).
    const int first = std::max(0, (int)(m_popupScroll / 32) - 1);
    const int last = std::min(count, (int)((m_popupScroll + height) / 32) + 1);
    for (int i = first; i < last; i++) {
        const float top = r.top + 4 + i * 32 - m_popupScroll;
        const D2D1_RECT_F item = D2D1::RectF(r.left + 4, top, r.right - 10, top + 32);
        if (i == m_popupHover || i == w.selected) {
            m_brush->SetColor(i == w.selected ? p.accentSoft : p.hover);
            m_target->FillRoundedRectangle(D2D1::RoundedRect(item, 7, 7), m_brush.Get());
        }
        if (format) {
            float tx = item.left + 10;
            if (i < (int)w.flags.size() && !w.flags[i].empty()) {
                const float middle = (item.top + item.bottom) / 2;
                const D2D1_RECT_F flag = D2D1::RectF(tx, middle - 7, tx + 21, middle + 7);
                m_flags.Draw(m_target.Get(), m_brush.Get(),
                             Format(7, DWRITE_FONT_WEIGHT_BOLD, true), w.flags[i], flag, p.text);
                tx += 29;
            }
            m_brush->SetColor(i == w.selected ? p.accentText : p.text);
            const D2D1_RECT_F line = D2D1::RectF(tx, item.top, item.right - 8, item.bottom);
            m_target->DrawText(w.options[i].c_str(), (UINT32)w.options[i].size(), format,
                               line, m_brush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }
    m_target->PopAxisAlignedClip();
    // Where in the list it is, when it scrolls.
    if (contentH > height) {
        const float trackTop = r.top + 6;
        const float trackH = height - 12;
        const float thumbH = std::max(24.0f, trackH * height / contentH);
        const float k = std::clamp(m_popupScroll / (contentH - height), 0.0f, 1.0f);
        const float thumbTop = trackTop + (trackH - thumbH) * k;
        m_brush->SetColor(p.lineStrong);
        m_target->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(r.right - 7, thumbTop, r.right - 3, thumbTop + thumbH),
                              2, 2),
            m_brush.Get());
    }
    if (open < 1) {
        m_target->PopLayer();
        m_target->SetTransform(old);
    }
}

void SettingsWindow::Paint() {
    if (!m_target) {
        RECT client;
        GetClientRect(m_hwnd, &client);
        // (With alpha: see-through where the acrylic shows. Presented
        // without waiting for the display's refresh: DWM composes it anyway,
        // and the wait made every frame of the animations take two refreshes.)
        if (FAILED(m_factory->CreateHwndRenderTarget(
                D2D1::RenderTargetProperties(
                    D2D1_RENDER_TARGET_TYPE_DEFAULT,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
                D2D1::HwndRenderTargetProperties(m_hwnd, D2D1::SizeU(client.right, client.bottom),
                                                 D2D1_PRESENT_OPTIONS_IMMEDIATELY),
                m_target.GetAddressOf()))) {
            return;
        }
        m_target->CreateSolidColorBrush(Rgba(0xFFFFFF), m_brush.GetAddressOf());
    }
    m_target->SetDpi((float)m_dpi, (float)m_dpi);
    m_target->BeginDraw();
    m_target->Clear(m_glass ? WithAlpha(m_palette.bg, 0.55f) : m_palette.bg);
    m_target->SetTransform(D2D1::Matrix3x2F::Identity());
    RECT client;
    GetClientRect(m_hwnd, &client);
    const float viewH = client.bottom / Dpi();
    const float viewW = client.right / Dpi();
    // The page fades in when it changes, its parts rising one after the
    // other from the top (FlowVoice's stagger).
    const ULONGLONG now = GetTickCount64();
    const float k = std::min(1.0f, (now - m_pageStart) / 220.0f);
    const bool wizard = m_page == Page::Wizard;
    m_target->PushAxisAlignedClip(D2D1::RectF(RailW(), ViewTop(), viewW, viewH - ViewBottomMargin()),
                                  D2D1_ANTIALIAS_MODE_ALIASED);
    const bool fade = k < 1;
    if (fade) {
        m_target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                  D2D1::IdentityMatrix(), EaseOutCubic(k)),
                            nullptr);
    }
    auto rise = [&](const Widget& w) {
        const float delay = std::clamp((w.r.top - m_scroll) / 700.0f, 0.0f, 1.0f) * 140;
        const float t = std::clamp((now - m_pageStart - delay) / 260.0f, 0.0f, 1.0f);
        return (1 - EaseOutCubic(t)) * 12;
    };
    // A wizard step also comes in from the side it's going to.
    const float slideX =
        wizard ? (1 - EaseOutCubic(std::clamp((now - m_pageStart) / 320.0f, 0.0f, 1.0f))) * 36 *
                     m_wizardDir
               : 0;
    // An item of the history that just opened: its details fade and rise in.
    const float detail = std::clamp((now - m_detailStart) / 260.0f, 0.0f, 1.0f);
    auto inDetail = [&](const Widget& w) {
        return detail < 1 && w.r.top >= m_detailTop && w.r.bottom <= m_detailBottom;
    };
    for (int pass = 0; pass < 2; pass++) {
        if (pass == 1) {
            if (detail >= 1) {
                break;
            }
            m_target->SetTransform(D2D1::Matrix3x2F::Identity());
            m_target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                      D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                      D2D1::IdentityMatrix(), EaseOutCubic(detail)),
                                nullptr);
        }
        for (size_t i = 0; i < m_widgets.size(); i++) {
            const Widget& w = m_widgets[i];
            if (w.fixed || w.r.bottom - m_scroll < 0 || w.r.top - m_scroll > viewH ||
                inDetail(w) != (pass == 1)) {
                continue;
            }
            const float lift = pass == 1 ? (1 - EaseOutCubic(detail)) * -6 : 0;
            m_target->SetTransform(
                D2D1::Matrix3x2F::Translation(RailW() + slideX, -m_scroll + rise(w) + lift));
            DrawWidget(w, (int)i == m_hover && m_popup < 0);
        }
        if (pass == 1) {
            m_target->PopLayer();
        }
    }
    m_target->SetTransform(D2D1::Matrix3x2F::Translation(RailW(), -m_scroll));
    DrawSelectPopup();
    m_target->SetTransform(D2D1::Matrix3x2F::Identity());
    if (fade) {
        m_target->PopLayer();
    }
    m_target->PopAxisAlignedClip();
    if (wizard) {
        // The wizard's top and bottom, over the step.
        for (size_t i = 0; i < m_widgets.size(); i++) {
            if (m_widgets[i].fixed) {
                DrawWidget(m_widgets[i], (int)i == m_hover && m_popup < 0);
            }
        }
    } else {
        DrawRail();
    }
    if (m_target->EndDraw() == D2DERR_RECREATE_TARGET) {
        m_formats.clear();
        m_brush.Reset();
        m_flags.Reset();
        m_target.Reset();
    }
}

void SettingsWindow::StartRedo(UINT64 id, const std::string& styleId, const std::string& target) {
    AcquireSRWLockExclusive(&g_redoLock);
    if (g_redoRunning) {
        ReleaseSRWLockExclusive(&g_redoLock);
        return;
    }
    g_redoId = id;
    g_redoRunning = true;
    g_redoText.clear();
    ReleaseSRWLockExclusive(&g_redoLock);
    auto job = std::make_shared<Job>();
    job->kind = JobKind::RedoHistory;
    job->gen = id;
    job->chip = styleId;
    job->translateTo = target;
    job->settings = CurrentSettings();
    job->config = CurrentConfig();
    StartJob(std::move(job));
}

// The color picker followed the mouse to (x, y) (window DIPs).
void SettingsWindow::PickAt(float x, float y) {
    for (const Widget& w : m_widgets) {
        const float cx = std::clamp((x - RailW() - w.r.left) / (w.r.right - w.r.left), 0.0f, 1.0f);
        const float cy =
            std::clamp((y + m_scroll - w.r.top) / (w.r.bottom - w.r.top), 0.0f, 1.0f);
        if (w.kind == W::ColorSquare && m_pickDrag == 1) {
            m_pickS = cx;
            m_pickV = 1 - cy;
        } else if (w.kind == W::HueStrip && m_pickDrag == 2) {
            m_pickH = cx * 359.9f;
        }
    }
    const std::wstring hex = Utf8ToWide(AccentText(HsvToRgb(m_pickH, m_pickS, m_pickV)));
    SetEditText("accent", hex);
    InvalidateRect(m_hwnd, nullptr, FALSE);
}

float SettingsWindow::SlideAt(const Widget& w, float to) const {
    const ULONGLONG now = GetTickCount64();
    for (const Slide& s : m_slides) {
        if (s.act == w.act && s.arg == w.arg && s.sarg == w.sarg && now - s.start < 200) {
            return s.from + (to - s.from) * EaseOutCubic((now - s.start) / 200.0f);
        }
    }
    return to;
}

void SettingsWindow::StartSlide(const Widget& w, float from) {
    m_slides.push_back({w.act, w.arg, w.sarg, from, GetTickCount64()});
    Animate();
}

int SettingsWindow::HitWidget(float x, float y) const {
    const float cx = x - RailW();
    RECT client;
    GetClientRect(m_hwnd, &client);
    // (The wizard's step only between its fixed top and bottom.)
    const bool inView = y >= ViewTop() && y < client.bottom / Dpi() - ViewBottomMargin();
    for (int i = (int)m_widgets.size() - 1; i >= 0; i--) {
        const Widget& w = m_widgets[i];
        const bool clickable = w.act != ActNone && w.enabled && (w.fixed || inView);
        const float cy = w.fixed ? y : y + m_scroll;
        if (clickable && cx >= w.r.left && cx < w.r.right && cy >= w.r.top && cy < w.r.bottom) {
            return i;
        }
    }
    return -1;
}

int SettingsWindow::HitPopup(float x, float y) const {
    if (m_popup < 0) {
        return -1;
    }
    const float cx = x - RailW();
    const float cy = y + m_scroll;
    const D2D1_RECT_F& r = m_popupRect;
    if (cx < r.left || cx >= r.right || cy < r.top || cy >= r.bottom) {
        return -2;
    }
    const int index = (int)((cy - r.top - 4 + m_popupScroll) / 32);
    return index >= 0 && index < (int)m_widgets[m_popup].options.size() ? index : -1;
}

// A provider's "Test text" / "Test voice", with `key` (its first one when
// empty).
void SettingsWindow::StartTest(const std::string& provider,
                               bool voice,
                               const std::string& key) {
    AcquireSRWLockExclusive(&g_keyTestLock);
    if (g_keyTestRunning) {
        ReleaseSRWLockExclusive(&g_keyTestLock);
        return;
    }
    g_keyTestRunning = true;
    g_keyTestText.clear();
    g_keyTestProvider = provider;
    ReleaseSRWLockExclusive(&g_keyTestLock);
    auto job = std::make_shared<Job>();
    job->kind = JobKind::KeyTest;
    job->chip = voice ? "voice" : "text";
    job->translateTo = provider;
    if (!key.empty()) {
        job->key = key;
    } else if (const std::vector<std::string> keys = SplitKeys(LoadApiKey(provider));
               !keys.empty()) {
        job->key = keys.front();
    }
    job->config = CurrentConfig();
    StartJob(std::move(job));
}

// The typed fields, a moment after the typing (or as the page or the
// window goes).
void SettingsWindow::SaveFields() {
    KillTimer(m_hwnd, kFieldTimer);
    m_fieldsDirty = false;
    std::vector<std::pair<std::string, std::string>> fields;
    for (const EditField& field : m_edits) {
        if (IsTypedField(field.key)) {
            fields.push_back({field.key, WideToUtf8(Trim(EditText(field.key)))});
        }
    }
    if (fields.empty()) {
        return;
    }
    UpdateConfig([&](Config& c) {
        for (const auto& [key, value] : fields) {
            if (key == "wizard-name") {
                c.userName = value;
                continue;
            }
            const size_t dash = key.find('-');
            const std::string what = key.substr(0, dash);
            const std::string id = key.substr(dash + 1);
            if (id == "groq") {
                (what == "stt" ? c.sttModel : c.chatModel) = value;
                continue;
            }
            auto it = std::find_if(c.providers.begin(), c.providers.end(),
                                   [&](const auto& p) { return p.first == id; });
            if (it == c.providers.end()) {
                c.providers.push_back({id, {}});
                it = c.providers.end() - 1;
            }
            (what == "model" ? it->second.model
             : what == "stt" ? it->second.sttModel
                             : it->second.baseUrl) = value;
        }
    });
}

void SettingsWindow::FinishCapture(const std::wstring& hotkey, bool save) {
    const int which = m_capture;
    m_capture = 0;
    m_captureHint.clear();
    // The global shortcuts come back (the new ones, when saved: UpdateConfig
    // tells the bar).
    if (save) {
        UpdateConfig([&](Config& c) { HotkeyField(c, which) = WideToUtf8(hotkey); });
    } else if (HWND overlay = g_overlayWnd) {
        PostMessage(overlay, WM_APP_RELOAD, 0, 0);
    }
    Rebuild();
}

void SettingsWindow::Run(const Widget& w, int option) {
    switch (w.act) {
        case ActGoto:
            Open((Page)w.arg);
            return;
        case ActStyleUse:
            UpdateConfig([&](Config& c) { c.style = w.sarg; });
            break;
        case ActStyleNew:
        case ActStyleEdit: {
            m_editingStyle = w.act == ActStyleNew ? "new" : w.sarg;
            Rebuild();
            const Config c = CurrentConfig();
            for (const CustomStyle& s : c.customStyles) {
                if (s.id == m_editingStyle) {
                    SetEditText("style-name", Utf8ToWide(s.name));
                    SetEditText("style-description", Utf8ToWide(s.description));
                    SetEditText("style-prompt", Utf8ToWide(s.prompt));
                }
            }
            return;
        }
        case ActStyleDelete:
            UpdateConfig([&](Config& c) {
                std::erase_if(c.customStyles, [&](const CustomStyle& s) { return s.id == w.sarg; });
            });
            break;
        case ActStyleSave: {
            const std::string name = WideToUtf8(Trim(EditText("style-name")));
            std::wstring prompt = Trim(EditText("style-prompt"));
            for (size_t at; (at = prompt.find(L"\r\n")) != std::wstring::npos;) {
                prompt.replace(at, 2, L"\n");
            }
            if (name.empty() || prompt.empty()) {
                return;
            }
            const std::string description = WideToUtf8(Trim(EditText("style-description")));
            const std::string editing = m_editingStyle;
            UpdateConfig([&](Config& c) {
                for (CustomStyle& s : c.customStyles) {
                    if (s.id == editing) {
                        s.name = name;
                        s.description = description;
                        s.prompt = WideToUtf8(prompt);
                        return;
                    }
                }
                c.customStyles.push_back({NewCustomStyleId(c), name, description, WideToUtf8(prompt)});
            });
            m_editingStyle.clear();
            break;
        }
        case ActStyleCancel:
            m_editingStyle.clear();
            break;
        case ActStrength:
            UpdateConfig([&](Config& c) {
                c.promptStrength = option == 0 ? "light" : option == 2 ? "strong" : "medium";
            });
            break;
        case ActTranslateTo:
            if (const std::vector<std::string> targets = LanguageList(true);
                option >= 0 && option < (int)targets.size()) {
                UpdateConfig([&](Config& c) { c.translateTo = targets[option]; });
            }
            break;
        case ActFillers:
            UpdateConfig([](Config& c) { c.removeFillers = !c.removeFillers; });
            break;
        case ActAskAi:
            UpdateConfig([](Config& c) { c.askAi = !c.askAi; });
            break;
        case ActWorkDictionary:
            UpdateConfig([](Config& c) { c.workDictionary = !c.workDictionary; });
            break;
        case ActProgramNames:
            SetProgramNames(!g_programNames);
            break;
        case ActOpenReplacements:
            OpenReplacementsFile();
            return;
        case ActImportSheet:
            ImportSheet();
            break;
        case ActRemoveCodes:
            RemoveImportedList(kProgramsFile);
            break;
        case ActRemoveReplacements:
            RemoveImportedList(kReplacementsFile);
            break;
        case ActDictAdd: {
            const std::string term = WideToUtf8(Trim(EditText("dict")));
            if (term.empty()) {
                return;
            }
            UpdateConfig([&](Config& c) { c.dictionary.push_back(term); });
            SetEditText("dict", L"");
            break;
        }
        case ActDictRemove:
            UpdateConfig([&](Config& c) {
                if (w.arg < (int)c.dictionary.size()) {
                    c.dictionary.erase(c.dictionary.begin() + w.arg);
                }
            });
            break;
        case ActRulesToggle:
            UpdateConfig([](Config& c) { c.appStylesEnabled = !c.appStylesEnabled; });
            break;
        case ActRuleStyle: {
            const std::vector<StyleView> styles = AllStyles(CurrentConfig());
            UpdateConfig([&](Config& c) {
                if (w.arg < (int)c.appStyles.size() && option < (int)styles.size()) {
                    c.appStyles[w.arg].style = styles[option].id;
                }
            });
            break;
        }
        case ActRuleNewStyle:
            m_ruleStyle = option;
            break;
        case ActRuleRemove:
            UpdateConfig([&](Config& c) {
                if (w.arg < (int)c.appStyles.size()) {
                    c.appStyles.erase(c.appStyles.begin() + w.arg);
                }
            });
            break;
        case ActRuleAdd:
        case ActRuleSuggest: {
            const std::string app = w.act == ActRuleSuggest
                                        ? w.sarg
                                        : WideToUtf8(NormalizeAppId(Trim(EditText("rule-app"))));
            const std::vector<StyleView> styles = AllStyles(CurrentConfig());
            if (app.empty() || styles.empty()) {
                return;
            }
            const std::string style = styles[std::min<size_t>(m_ruleStyle, styles.size() - 1)].id;
            UpdateConfig([&](Config& c) {
                std::erase_if(c.appStyles, [&](const AppRule& r) { return r.app == app; });
                c.appStyles.push_back({app, style});
            });
            SetEditText("rule-app", L"");
            break;
        }
        case ActKeySave: {
            // Added after the ones saved (FlowVoice's), then tested.
            const std::string& id = w.sarg;
            std::wstring text = EditText("key-" + id);
            std::string pasted = CleanPastedKey(text);
            SecureZeroMemory(text.data(), text.size() * sizeof(WCHAR));
            if (pasted.empty()) {
                return;
            }
            std::vector<std::string> list = SplitKeys(LoadApiKey(id));
            // The key just pasted is the one tested, not the first one saved.
            std::string tested;
            for (std::string& key : SplitKeys(pasted)) {
                if (tested.empty()) {
                    tested = key;
                }
                // (Room for a few dozen: the stored value has a size limit.)
                if (std::find(list.begin(), list.end(), key) == list.end() &&
                    JoinKeys(list).size() + key.size() < 3000) {
                    list.push_back(std::move(key));
                }
            }
            std::string joined = JoinKeys(list);
            SaveApiKey(joined, id);
            SecureZeroMemory(pasted.data(), pasted.size());
            SecureZeroMemory(joined.data(), joined.size());
            for (std::string& key : list) {
                SecureZeroMemory(key.data(), key.size());
            }
            SetEditText("key-" + id, L"");
            StartTest(id, false, tested);
            SecureZeroMemory(tested.data(), tested.size());
            break;
        }
        case ActKeyRemove: {
            const size_t bar = w.sarg.find('|');
            const std::string id = w.sarg.substr(0, bar);
            std::vector<std::string> list = SplitKeys(LoadApiKey(id));
            const size_t index = std::stoul(w.sarg.substr(bar + 1));
            if (index < list.size()) {
                list.erase(list.begin() + index);
            }
            std::string joined = JoinKeys(list);
            SaveApiKey(joined, id);
            SecureZeroMemory(joined.data(), joined.size());
            AcquireSRWLockExclusive(&g_keyTestLock);
            if (g_keyTestProvider == id) {
                g_keyTestText.clear();
            }
            ReleaseSRWLockExclusive(&g_keyTestLock);
            break;
        }
        case ActKeyTestText:
        case ActKeyTestVoice:
            StartTest(w.sarg, w.act == ActKeyTestVoice);
            break;
        case ActProviderOpen: {
            const auto it = std::find(m_providersOpen.begin(), m_providersOpen.end(), w.sarg);
            const bool wasOpen = it != m_providersOpen.end();
            // A mark in the header: opens its card and goes to it.
            if (w.arg == 1) {
                m_revealProvider = w.sarg;
                Animate();
                if (wasOpen) {
                    break;
                }
            }
            Widget head = w;
            head.arg = 0;
            StartSlide(head, wasOpen ? 1.0f : 0.0f);
            if (wasOpen) {
                m_providersOpen.erase(it);
            } else {
                m_providersOpen.push_back(w.sarg);
                m_detailProvider = w.sarg;
                m_detailStart = GetTickCount64();
            }
            break;
        }
        case ActProviderHowto: {
            const auto it = std::find(m_howtoOpen.begin(), m_howtoOpen.end(), w.sarg);
            if (it != m_howtoOpen.end()) {
                m_howtoOpen.erase(it);
            } else {
                m_howtoOpen.push_back(w.sarg);
                m_detailProvider = "howto/" + w.sarg;
                m_detailStart = GetTickCount64();
                Animate();
            }
            break;
        }
        case ActWizardGo:
        case ActWizardNext:
        case ActWizardBack: {
            const int to = std::clamp(w.act == ActWizardNext   ? m_wizardStep + 1
                                      : w.act == ActWizardBack ? m_wizardStep - 1
                                                               : w.arg,
                                      1, kWizardSteps);
            if (to == m_wizardStep) {
                return;
            }
            // Leaving the connection: the provider chosen goes first in
            // both orders (FlowVoice's).
            if (w.act == ActWizardNext && m_wizardStep == 3) {
                const std::string id = m_wizardOther ? m_wizardProvider : "groq";
                UpdateConfig([&](Config& c) {
                    for (std::vector<std::string>* order : {&c.llmOrder, &c.sttOrder}) {
                        if (const auto it = std::find(order->begin(), order->end(), id);
                            it != order->end()) {
                            std::rotate(order->begin(), it, it + 1);
                        }
                    }
                });
            }
            if (m_capture) {
                FinishCapture(L"", false);
            }
            Widget track;
            track.kind = W::WizardTrack;
            track.sarg = "track";
            StartSlide(track, (float)m_wizardStep);
            m_wizardDir = to > m_wizardStep ? 1 : -1;
            m_wizardStep = to;
            m_scroll = m_scrollTarget = 0;
            m_pageStart = GetTickCount64();
            Animate();
            break;
        }
        case ActWizardFinish:
            UpdateConfig([](Config& c) { c.onboarded = true; });
            Open(Page::Home);
            return;
        case ActWizardRedo:
            UpdateConfig([](Config& c) { c.onboarded = false; });
            Open(Page::Wizard);
            return;
        case ActWizardPath:
            m_wizardOther = w.arg == 1;
            break;
        case ActWizardProvider:
            m_wizardProvider = w.sarg;
            break;
        case ActWizardTry:
            // A dictation into the test box (this window has the focus).
            for (const EditField& field : m_edits) {
                if (field.key == "wizard-test") {
                    SetFocus(field.hwnd);
                }
            }
            PostCtl({CtlKind::Toggle});
            return;
        case ActOrderUp:
        case ActOrderDown: {
            const bool speech = w.sarg == "stt";
            const Config c = CurrentConfig();
            const std::vector<std::string>& order = speech ? c.sttOrder : c.llmOrder;
            const int from = w.arg;
            const int to = from + (w.act == ActOrderUp ? -1 : 1);
            if (from < 0 || to < 0 || from >= (int)order.size() || to >= (int)order.size()) {
                return;
            }
            // The two rows trade places, sliding.
            for (const int at : {from, to}) {
                Widget row;
                row.kind = W::OrderRow;
                row.sarg = w.sarg + "|" + order[at];
                StartSlide(row, (float)(at == from ? from - to : to - from));
            }
            UpdateConfig([&](Config& c) {
                std::vector<std::string>& list = speech ? c.sttOrder : c.llmOrder;
                std::swap(list[from], list[to]);
            });
            break;
        }
        case ActOpenUrl:
            ShellExecute(m_hwnd, L"open", Utf8ToWide(w.sarg).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            return;
        case ActLanguage:
            if (const std::vector<std::string> spoken = SpeechLanguageChoices();
                option >= 0 && option < (int)spoken.size()) {
                UpdateConfig([&](Config& c) { c.speechLanguage = spoken[option]; });
            }
            break;
        case ActMic: {
            std::string name;
            if (option > 0 && option < (int)w.options.size()) {
                const std::wstring chosen = w.options[option];
                const std::wstring suffix = T(L" (not connected)", L" (desconectado)");
                name = WideToUtf8(chosen.ends_with(suffix)
                                      ? chosen.substr(0, chosen.size() - suffix.size())
                                      : chosen);
            }
            UpdateConfig([&](Config& c) { c.microphone = name; });
            break;
        }
        case ActMicFilter: {
            static constexpr const char* kLevels[] = {"off", "medium", "strong"};
            if (option >= 0 && option < (int)std::size(kLevels)) {
                UpdateConfig([&](Config& c) { c.micFilter = kLevels[option]; });
            }
            break;
        }
        case ActPreview:
            UpdateConfig([](Config& c) { c.livePreview = !c.livePreview; });
            break;
        case ActHotkey:
            if (m_capture == w.arg) {
                return;
            }
            m_capture = w.arg;
            m_captureHint.clear();
            // The global shortcuts are off while recording a new one.
            if (HWND overlay = g_overlayWnd) {
                SendMessage(overlay, WM_APP_HOTKEYS_OFF, 0, 0);
            }
            SetFocus(m_hwnd);
            break;
        case ActMode:
            UpdateConfig([&](Config& c) { c.holdMode = option == 1; });
            break;
        case ActTheme:
            UpdateConfig([&](Config& c) {
                c.theme = option == 1 ? "light" : option == 2 ? "dark" : "system";
            });
            LoadTheme();
            for (EditField& field : m_edits) {
                InvalidateRect(field.hwnd, nullptr, TRUE);
            }
            break;
        case ActPosition:
            UpdateConfig([&](Config& c) { c.overlayTop = option == 1; });
            break;
        case ActAutoPaste:
            UpdateConfig([](Config& c) { c.autoPaste = !c.autoPaste; });
            break;
        case ActFeedback:
            OpenProblemReport(m_withLog);
            return;
        case ActFeedbackLog:
            m_withLog = !m_withLog;
            break;
        case ActFeedbackLogShow:
            m_showLog = !m_showLog;
            break;
        case ActUiLanguage: {
            // (The list: automatic, then the interface languages.)
            if (option >= 0 && option <= (int)std::size(kUiLanguages)) {
                const std::string code = option ? kUiLanguages[option - 1] : "auto";
                UpdateConfig([&](Config& c) { c.uiLanguage = code; });
                ApplyUiLanguage(code);
                SetWindowText(m_hwnd, T(L"AI Voice Typing", L"Digitação por Voz com IA"));
                m_formats.clear();
            }
            break;
        }
        case ActSounds:
            UpdateConfig([](Config& c) { c.sounds = !c.sounds; });
            break;
        case ActAccent:
        case ActAccentCustom: {
            std::string accent = w.act == ActAccent ? WideToUtf8(w.text)
                                                    : WideToUtf8(Trim(EditText("accent")));
            if (!accent.empty() && accent[0] != '#') {
                accent = "#" + accent;
            }
            if (!ParseAccent(accent)) {
                return;
            }
            for (char& ch : accent) {
                ch = (char)toupper((unsigned char)ch);
            }
            UpdateConfig([&](Config& c) { c.accent = accent; });
            SetEditText("accent", Utf8ToWide(accent));
            LoadTheme();
            break;
        }
        case ActWidth:
            UpdateConfig([&](Config& c) {
                c.overlayWidth = option == 0 ? "compact" : option == 2 ? "wide" : "normal";
            });
            break;
        case ActGlass:
            UpdateConfig([&](Config& c) {
                c.overlayGlass = option == 1 ? "glass" : option == 2 ? "translucent" : "solid";
            });
            LoadTheme();
            break;
        case ActGlassLight:
            UpdateConfig([](Config& c) { c.glassLight = !c.glassLight; });
            break;
        case ActWindowGlass:
            UpdateConfig([](Config& c) { c.windowGlass = !c.windowGlass; });
            LoadTheme();
            break;
        case ActRedoStyle: {
            const size_t bar = w.sarg.find('|');
            const UINT64 id = std::stoull(w.sarg.substr(0, bar));
            for (const HistoryItem& item : HistorySnapshot()) {
                if (item.id == id) {
                    StartRedo(id, w.sarg.substr(bar + 1), item.target);
                }
            }
            break;
        }
        case ActRedoLang: {
            const UINT64 id = std::stoull(w.sarg);
            const std::vector<std::string> targets = LanguageList(true);
            const std::string target =
                option > 0 && option <= (int)targets.size() ? targets[option - 1] : "";
            for (const HistoryItem& item : HistorySnapshot()) {
                if (item.id == id) {
                    StartRedo(id, item.styleId, target);
                }
            }
            break;
        }
        case ActHistoryToggle: {
            bool on = false;
            UpdateConfig([&](Config& c) {
                c.historyEnabled = !c.historyEnabled;
                on = c.historyEnabled;
            });
            if (!on) {
                ClearHistory();
            }
            break;
        }
        case ActSaveHistory:
            UpdateConfig([](Config& c) { c.saveHistory = !c.saveHistory; });
            break;
        case ActMeeting:
            ToggleMeeting();
            break;
        case ActMeetingNotice:
            UpdateConfig([](Config& c) { c.meetingNotice = !c.meetingNotice; });
            break;
        case ActMeetingSummary: {
            static constexpr const char* kModes[] = {"ask", "always", "never"};
            if (option >= 0 && option < (int)std::size(kModes)) {
                UpdateConfig([&](Config& c) { c.meetingSummary = kModes[option]; });
            }
            break;
        }
        case ActOpenMeetingsFolder:
            if (const std::wstring folder = MeetingsFolder(); !folder.empty()) {
                ShellExecute(nullptr, L"open", folder.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            return;
        case ActOpenHistoryFolder:
            if (const std::wstring folder = SavedHistoryFolder(); !folder.empty()) {
                ShellExecute(nullptr, L"open", folder.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            return;
        case ActHistoryClear:
            ClearHistory();
            m_historyOpen = 0;
            break;
        case ActHistoryDelete:
            DeleteHistory(std::stoull(w.sarg));
            break;
        case ActHistoryCopy:
            for (const HistoryItem& item : HistorySnapshot()) {
                if (std::to_string(item.id) == w.sarg && SetClipboardText(item.text, false)) {
                    // A tick for a moment.
                    m_copiedId = item.id;
                    SetTimer(m_hwnd, kCopiedTimer, 1500, nullptr);
                }
            }
            break;
        case ActHistoryRetry: {
            Ctl ctl{CtlKind::Retry};
            ctl.id = std::stoull(w.sarg);
            ctl.fromMenu = true;
            PostCtl(std::move(ctl));
            break;
        }
        case ActHistoryOpen: {
            const UINT64 id = std::stoull(w.sarg);
            m_historyOpen = m_historyOpen == id ? 0 : id;
            if (m_historyOpen) {
                m_detailStart = GetTickCount64();
                Animate();
            }
            break;
        }
    }
    Rebuild();
}

void SettingsWindow::OnClick(float x, float y) {
    if (m_popup >= 0) {
        const int option = HitPopup(x, y);
        const Widget w = m_widgets[m_popup];
        m_popup = -1;
        if (option >= 0) {
            Run(w, option);
        } else {
            PlaceEdits();
            InvalidateRect(m_hwnd, nullptr, FALSE);
        }
        return;
    }
    const int nav = HitNav(x, y);
    if (x < RailW()) {
        if (nav >= 0) {
            if (m_capture) {
                FinishCapture(L"", false);
            }
            m_editingStyle.clear();
            Open((Page)nav);
        }
        return;
    }
    const int index = HitWidget(x, y);
    if (index < 0) {
        if (m_capture) {
            FinishCapture(L"", false);
        }
        return;
    }
    const Widget w = m_widgets[index];
    if (m_capture && w.act != ActHotkey) {
        FinishCapture(L"", false);
    }
    switch (w.kind) {
        case W::Select: {
            m_popup = index;
            const float listH = std::min<float>(w.options.size() * 32 + 8, 8 * 32 + 8);
            RECT client;
            GetClientRect(m_hwnd, &client);
            const float viewBottom = client.bottom / Dpi() + m_scroll;
            float top = w.r.bottom + 4;
            if (top + listH > viewBottom - 8) {
                top = w.r.top - 4 - listH;
            }
            m_popupRect = D2D1::RectF(w.r.left, top, std::max(w.r.right, w.r.left + 200), top + listH);
            m_popupScroll = std::clamp(w.selected * 32.0f - 3 * 32.0f, 0.0f,
                                       std::max(0.0f, w.options.size() * 32.0f + 8 - listH));
            m_popupHover = -1;
            m_popupStart = GetTickCount64();
            Animate();
            PlaceEdits();
            InvalidateRect(m_hwnd, nullptr, FALSE);
            return;
        }
        case W::Segment: {
            const float sw = (w.r.right - w.r.left - 6) / std::max<size_t>(1, w.options.size());
            const int option = std::clamp((int)((x - RailW() - w.r.left - 3) / sw), 0,
                                          (int)w.options.size() - 1);
            if (option != w.selected) {
                StartSlide(w, (float)w.selected);
                Run(w, option);
            }
            return;
        }
        case W::Toggle:
            StartSlide(w, w.on ? 1.0f : 0.0f);
            break;
        case W::Hotkey:
            // The x clears it.
            if (!w.on && x - RailW() > w.r.right - 34 && !w.text.empty()) {
                const int which = w.arg;
                UpdateConfig([&](Config& c) { HotkeyField(c, which).clear(); });
                Rebuild();
                return;
            }
            break;
        default:
            break;
    }
    Run(w);
}

LRESULT CALLBACK SettingsWindow::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* create = (CREATESTRUCT*)lp;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)create->lpCreateParams);
        ((SettingsWindow*)create->lpCreateParams)->m_hwnd = hwnd;
    }
    auto* self = (SettingsWindow*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    if (!self) {
        return DefWindowProc(hwnd, msg, wp, lp);
    }
    return self->Handle(msg, wp, lp);
}

LRESULT SettingsWindow::Handle(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(m_hwnd, &ps);
            Paint();
            EndPaint(m_hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_SIZE:
            if (m_target) {
                m_target->Resize(D2D1::SizeU(LOWORD(lp), HIWORD(lp)));
            }
            Rebuild();
            return 0;
        case WM_GETMINMAXINFO: {
            auto* info = (MINMAXINFO*)lp;
            info->ptMinTrackSize = {MulDiv(860, m_dpi, 96), MulDiv(580, m_dpi, 96)};
            return 0;
        }
        case WM_DPICHANGED: {
            m_dpi = HIWORD(wp);
            const RECT* r = (const RECT*)lp;
            m_formats.clear();
            UpdateFonts();
            SetWindowPos(m_hwnd, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            Rebuild();
            return 0;
        }
        case WM_TIMER: {
            if (wp == kFieldTimer) {
                SaveFields();
                Rebuild();
                return 0;
            }
            if (wp == kCopiedTimer) {
                KillTimer(m_hwnd, kCopiedTimer);
                m_copiedId = 0;
                Rebuild();
                return 0;
            }
            // Smooth scrolling and the animations.
            const ULONGLONG now = GetTickCount64();
            bool moving = now - m_pageStart < 420 || now - m_detailStart < 280 ||
                          now - m_celebratedAt < 950 ||
                          now - m_popupStart < 160 ||
                          std::any_of(m_slides.begin(), m_slides.end(), [&](const Slide& s) {
                              return now - s.start < 220;
                          });
            if (!moving) {
                m_slides.clear();
            }
            if (now - m_pageStart < 440) {
                PlaceEdits();
            }
            if (std::fabs(m_scrollTarget - m_scroll) > 0.5f) {
                m_scroll += (m_scrollTarget - m_scroll) * 0.25f;
                moving = true;
                PlaceEdits();
            } else if (m_scroll != m_scrollTarget) {
                m_scroll = m_scrollTarget;
                PlaceEdits();
                moving = true;
            }
            if (moving) {
                InvalidateRect(m_hwnd, nullptr, FALSE);
            } else {
                // Nothing moves: no timer until something does.
                KillTimer(m_hwnd, kSettingsTimer);
                m_animating = false;
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            const float delta = -GET_WHEEL_DELTA_WPARAM(wp) / 120.0f * 72;
            if (m_popup >= 0) {
                const float listH = m_popupRect.bottom - m_popupRect.top;
                m_popupScroll = std::clamp(m_popupScroll + delta, 0.0f,
                                           std::max(0.0f, m_widgets[m_popup].options.size() * 32.0f + 8 - listH));
                // The row under the mouse changed with the list.
                POINT cursor;
                GetCursorPos(&cursor);
                ScreenToClient(m_hwnd, &cursor);
                m_popupHover = HitPopup(cursor.x / Dpi(), cursor.y / Dpi());
                InvalidateRect(m_hwnd, nullptr, FALSE);
                return 0;
            }
            RECT client;
            GetClientRect(m_hwnd, &client);
            const float maxScroll = std::max(0.0f, m_contentH - client.bottom / Dpi());
            m_scrollTarget = std::clamp(m_scrollTarget + delta, 0.0f, maxScroll);
            Animate();
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!m_tracking) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, m_hwnd, 0};
                m_tracking = TrackMouseEvent(&track);
            }
            const float x = GET_X_LPARAM(lp) / Dpi();
            const float y = GET_Y_LPARAM(lp) / Dpi();
            if (m_pickDrag) {
                PickAt(x, y);
                return 0;
            }
            const int hover = x >= RailW() ? HitWidget(x, y) : -1;
            const int nav = HitNav(x, y);
            const int popup = HitPopup(x, y);
            if (hover != m_hover || nav != m_hoverNav || popup != m_popupHover) {
                m_hover = hover;
                m_hoverNav = nav;
                m_popupHover = popup;
                InvalidateRect(m_hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            m_tracking = false;
            m_hover = m_hoverNav = m_popupHover = -1;
            InvalidateRect(m_hwnd, nullptr, FALSE);
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursor(nullptr, m_hover >= 0 || m_hoverNav >= 0 || m_popupHover >= 0
                                                  ? IDC_HAND
                                                  : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_LBUTTONDOWN: {
            SetFocus(m_hwnd);
            // The color picker follows the mouse while it's held.
            const float x = GET_X_LPARAM(lp) / Dpi();
            const float y = GET_Y_LPARAM(lp) / Dpi();
            const int index = m_popup < 0 && x >= RailW() ? HitWidget(x, y) : -1;
            if (index >= 0 && (m_widgets[index].kind == W::ColorSquare ||
                               m_widgets[index].kind == W::HueStrip)) {
                m_pickDrag = m_widgets[index].kind == W::ColorSquare ? 1 : 2;
                SetCapture(m_hwnd);
                PickAt(x, y);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (m_pickDrag) {
                // Saved once, on release.
                m_pickDrag = 0;
                ReleaseCapture();
                const std::string accent = AccentText(HsvToRgb(m_pickH, m_pickS, m_pickV));
                UpdateConfig([&](Config& c) { c.accent = accent; });
                LoadTheme();
                Rebuild();
                return 0;
            }
            OnClick(GET_X_LPARAM(lp) / Dpi(), GET_Y_LPARAM(lp) / Dpi());
            return 0;
        case WM_CAPTURECHANGED:
            // Lost mid-drag (another window, Alt+Tab): nothing saved.
            if (m_pickDrag && (HWND)lp != m_hwnd) {
                m_pickDrag = 0;
                Rebuild();
            }
            return 0;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (m_capture) {
                const UINT vk = (UINT)wp;
                if (vk == VK_ESCAPE) {
                    FinishCapture(L"", false);
                    return 0;
                }
                if (vk == VK_BACK) {
                    FinishCapture(L"", true);
                    return 0;
                }
                std::wstring mods;
                if (GetKeyState(VK_CONTROL) & 0x8000) mods += L"Ctrl+";
                if (GetKeyState(VK_MENU) & 0x8000) mods += L"Alt+";
                if (GetKeyState(VK_SHIFT) & 0x8000) mods += L"Shift+";
                if ((GetKeyState(VK_LWIN) | GetKeyState(VK_RWIN)) & 0x8000) mods += L"Win+";
                const std::wstring name = HotkeyKeyName(vk);
                if (name.empty()) {
                    // A modifier alone: shown while held.
                    m_captureHint = mods;
                    Rebuild();
                    return 0;
                }
                UINT parsedMods, parsedVk;
                if (!ParseHotkey(mods + name, &parsedMods, &parsedVk)) {
                    m_captureHint = mods + name + T(L"  — add Ctrl, Alt or Win",
                                                    L"  — use Ctrl, Alt ou Win junto");
                    Rebuild();
                    return 0;
                }
                // One action per combination (the second one couldn't be
                // registered).
                const Config c = CurrentConfig();
                for (int other = 1; other <= 4; other++) {
                    UINT otherMods, otherVk;
                    if (other != m_capture &&
                        ParseHotkey(Utf8ToWide(HotkeyField(c, other)), &otherMods, &otherVk) &&
                        otherMods == parsedMods && otherVk == parsedVk) {
                        m_captureHint = mods + name + T(L"  — already used by another shortcut",
                                                        L"  — já usado em outro atalho");
                        Rebuild();
                        return 0;
                    }
                }
                FinishCapture(mods + name, true);
                return 0;
            }
            if (wp == VK_ESCAPE && m_popup >= 0) {
                m_popup = -1;
                PlaceEdits();
                InvalidateRect(m_hwnd, nullptr, FALSE);
                return 0;
            }
            if (wp == VK_RETURN && m_popup >= 0 && m_popupHover >= 0) {
                const Widget w = m_widgets[m_popup];
                const int option = m_popupHover;
                m_popup = -1;
                Run(w, option);
                return 0;
            }
            break;
        case WM_CHAR:
            // In an open list, a letter goes to the next option starting
            // with it (the language list is long).
            if (m_popup >= 0 && wp > L' ') {
                const std::vector<std::wstring>& options = m_widgets[m_popup].options;
                const int count = (int)options.size();
                const int from =
                    m_popupHover >= 0 ? m_popupHover : m_widgets[m_popup].selected;
                const std::wstring typed = Lower(std::wstring(1, (wchar_t)wp));
                for (int step = 1; step <= count; step++) {
                    const int i = (from + step) % count;
                    if (Lower(options[i].substr(0, 1)) == typed) {
                        m_popupHover = i;
                        const float listH = m_popupRect.bottom - m_popupRect.top;
                        m_popupScroll = std::clamp(i * 32.0f - 3 * 32.0f, 0.0f,
                                                   std::max(0.0f, count * 32.0f + 8 - listH));
                        InvalidateRect(m_hwnd, nullptr, FALSE);
                        break;
                    }
                }
                return 0;
            }
            break;
        case WM_KILLFOCUS:
            if (m_capture) {
                FinishCapture(L"", false);
            }
            break;
        case WM_COMMAND:
            if (HIWORD(wp) == EN_CHANGE) {
                for (const EditField& field : m_edits) {
                    if (field.hwnd == (HWND)lp && field.key == "search") {
                        m_search = EditText("search");
                        Rebuild();
                        break;
                    }
                    if (field.hwnd == (HWND)lp && IsTypedField(field.key)) {
                        m_fieldsDirty = true;
                        SetTimer(m_hwnd, kFieldTimer, 700, nullptr);
                    }
                    // The wizard's test: text in the box means it worked.
                    if (field.hwnd == (HWND)lp && field.key == "wizard-test" && !m_celebrated &&
                        GetWindowTextLength(field.hwnd) > 0) {
                        m_celebrated = true;
                        m_celebratedAt = GetTickCount64();
                        Animate();
                        Rebuild();
                        break;
                    }
                }
            }
            return 0;
        case WM_APP_EDIT_ENTER: {
            std::string key;
            for (const EditField& field : m_edits) {
                if (field.hwnd == (HWND)wp) {
                    key = field.key;
                }
            }
            if (IsTypedField(key)) {
                SaveFields();
                Rebuild();
                return 0;
            }
            const int act = key.starts_with("key-") ? ActKeySave : key == "dict" ? ActDictAdd
                            : key == "accent" ? ActAccentCustom
                            : key == "rule-app" ? ActRuleAdd : key.starts_with("style-") ? ActStyleSave
                                                                                          : ActNone;
            if (act != ActNone) {
                Widget w;
                w.act = act;
                if (act == ActKeySave) {
                    w.sarg = key.substr(4);
                }
                Run(w);
            }
            return 0;
        }
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)wp, ToColorRef(m_palette.text));
            SetBkColor((HDC)wp, ToColorRef(m_palette.surface2));
            return (LRESULT)m_editBrush;
        case WM_APP_HISTORY:
        case WM_APP_TEST:
            Rebuild();
            return 0;
        case WM_SETTINGCHANGE:
            if (lp && wcscmp((PCWSTR)lp, L"ImmersiveColorSet") == 0) {
                LoadTheme();
                Rebuild();
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(m_hwnd);
            return 0;
        case WM_DESTROY:
            KillTimer(m_hwnd, kSettingsTimer);
            m_animating = false;
            // (The fields still exist: their children go after.)
            if (m_fieldsDirty) {
                SaveFields();
            }
            // A wizard closed half-way isn't shown again (General can
            // redo it).
            if (m_page == Page::Wizard) {
                UpdateConfig([](Config& c) { c.onboarded = true; });
            }
            m_providersInit = false;
            m_providersOpen.clear();
            m_howtoOpen.clear();
            if (m_capture) {
                m_capture = 0;
                if (HWND overlay = g_overlayWnd) {
                    PostMessage(overlay, WM_APP_RELOAD, 0, 0);
                }
            }
            return 0;
        case WM_NCDESTROY: {
            const HWND hwnd = m_hwnd;
            SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
            g_settingsWnd = nullptr;
            m_hwnd = nullptr;
            m_edits.clear();
            m_widgets.clear();
            m_popup = -1;
            for (HICON& icon : m_icons) {
                if (icon) {
                    DestroyIcon(icon);
                    icon = nullptr;
                }
            }
            m_flags.Reset();
            m_target.Reset();
            m_brush.Reset();
            m_formats.clear();
            if (m_editFont) {
                DeleteObject(m_editFont);
                m_editFont = nullptr;
            }
            if (m_editBrush) {
                DeleteObject(m_editBrush);
                m_editBrush = nullptr;
            }
            return DefWindowProc(hwnd, msg, wp, lp);
        }
    }
    return DefWindowProc(m_hwnd, msg, wp, lp);
}

void OpenKeyWindowNow() {
    if (g_settingsUi) {
        g_settingsUi->Open(Page::Providers);
    }
}

