// 18_janela_capsula.h: a cápsula flutuante e o cartão de resultado
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

///////////////////////////////////////////////////////////////////////////////
// Overlay window (UI thread): FlowVoice's capsule and result card, drawn
// with Direct2D in a layered window. Fully transparent pixels let clicks
// through; the window never takes the focus.

HMODULE g_module;
const WCHAR kOverlayClass[] = L"AIVoiceTypingOverlay_" APP_ID;
const WCHAR kTrayClass[] = L"AIVoiceTypingTray_" APP_ID;

constexpr int kHotkeyDictate = 1;
constexpr int kHotkeyEscape = 2;
constexpr int kHotkeyTranslate = 3;
constexpr int kHotkeyCommand = 4;
constexpr int kHotkeyPasteLast = 5;
// Tab enquanto o ditado grava: alterna "Com IA" e "Sem IA" (o segundo, com as
// teclas do atalho seguradas, no modo segurar).
constexpr int kHotkeyAiToggle = 6;
constexpr int kHotkeyAiToggleHeld = 7;

constexpr UINT_PTR kFrameTimer = 1;

// Defined with the settings window.
void OpenKeyWindowNow();

// Sizes in DIPs (the FlowVoice ones). The window has a fixed size; the card
// grows and shrinks inside it (tall enough for the 34 languages of the
// translation picker on the compact card).
constexpr float kWindowW = 760;
constexpr float kWindowH = 660;
constexpr float kMargin = 22;
constexpr float kRowH = 54;
// The capsule, the live text, the result card and the error card, for each
// width (FlowVoice's).
struct OverlaySizes {
    float pill, live, card, error;
};
constexpr OverlaySizes kCompactSizes{368, 440, 440, 440};
constexpr OverlaySizes kNormalSizes{388, 500, 600, 520};
constexpr OverlaySizes kWideSizes{400, 560, 700, 560};
// FlowVoice 2.1: 12 bars (the ripple and the processing sweep keep their
// timing).
constexpr int kBars = 12;
constexpr float kBarW = 3;
constexpr float kBarGap = 3;
constexpr float kWaveW = kBars * kBarW + (kBars - 1) * kBarGap;
constexpr float kPadLeft = 20;
constexpr float kBarMaxH = 30;
constexpr int kHistory = 24;
constexpr float kLiveLineH = 22;
constexpr int kLiveLines = 3;
constexpr float kTextLineH = 21;
constexpr int kTextLines = 6;
constexpr float kMorphMs = 460;

// Segoe Fluent Icons / Segoe MDL2 Assets glyphs.
constexpr WCHAR kIconStop[] = L"";
constexpr WCHAR kIconClose[] = L"";
constexpr WCHAR kIconCheck[] = L"";
constexpr WCHAR kIconCopy[] = L"";
constexpr WCHAR kIconPaste[] = L"";
constexpr WCHAR kIconReplace[] = L"";
constexpr WCHAR kIconGlobe[] = L"";
constexpr WCHAR kIconBack[] = L"";
constexpr WCHAR kIconKey[] = L"";
constexpr WCHAR kIconInfo[] = L"";
constexpr WCHAR kIconAlert[] = L"";

constexpr WCHAR kIconRefresh[] = L"";

constexpr WCHAR kIconChevronDown[] = L"";
constexpr WCHAR kIconChevronUp[] = L"";
constexpr WCHAR kIconChevronRight[] = L"";
constexpr WCHAR kIconPlay[] = L"";
constexpr WCHAR kIconOpen[] = L"";
constexpr WCHAR kIconForward[] = L"";

// FlowVoice's blips: two short sine notes (start 660 then 990 Hz, done 880
// then 1320 Hz, error 330 then 247 Hz), made once as WAV files in memory.
enum class Blip { Start, Done, Error };

std::string MakeBlip(float first, float second) {
    std::vector<float> samples(kSampleRate / 5);
    for (int note = 0; note < 2; note++) {
        const float frequency = note ? second : first;
        const size_t start = (size_t)(kSampleRate * 0.07f) * note;
        for (size_t i = 0; i < (size_t)(kSampleRate * 0.13f) && start + i < samples.size();
             i++) {
            const float t = (float)i / kSampleRate;
            const float gain = t < 0.012f ? 0.07f * t / 0.012f
                                          : 0.07f * std::pow(0.0001f / 0.07f, (t - 0.012f) / 0.108f);
            samples[start + i] += gain * std::sin(6.2831853f * frequency * t);
        }
    }
    return ToWav(samples);
}

void PlayBlip(Blip blip) {
    static const std::string kSounds[] = {MakeBlip(660, 990), MakeBlip(880, 1320),
                                          MakeBlip(330, 247)};
    PlaySound((LPCWSTR)kSounds[(int)blip].data(), nullptr,
              SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}

struct Palette {
    D2D1_COLOR_F bg, text, text2, line, hover, accent, accentLine, accentSoft,
        wave, onAccent, danger, dangerText, warn;
    // Success (the accent, green with a warm accent).
    D2D1_COLOR_F ok, onOk;
};

D2D1_COLOR_F Rgba(UINT32 rgb, float alpha = 1) {
    return D2D1::ColorF(rgb, alpha);
}

Palette DarkPalette() {
    return {Rgba(0x0E0E10),       Rgba(0xEDEDEA),       Rgba(0x9B9B96),
            Rgba(0xFFFFFF, 0.10f), Rgba(0xFFFFFF, 0.07f), Rgba(0xD7FF3F),
            Rgba(0xD7FF3F),        Rgba(0xD7FF3F, 0.22f), Rgba(0xD7FF3F),
            Rgba(0x0B0B0C),        Rgba(0xFF5A4E),       Rgba(0xFF7A70),
            Rgba(0xFFC46B)};
}

Palette LightPalette() {
    return {Rgba(0xF9F8F4),       Rgba(0x111111),       Rgba(0x66665F),
            Rgba(0x111111, 0.12f), Rgba(0x111111, 0.06f), Rgba(0xCDF53A),
            Rgba(0x5B7D00),        Rgba(0x5B7D00, 0.18f), Rgba(0x161616),
            Rgba(0x0B0B0C),        Rgba(0xFF5A4E),       Rgba(0xC73A2F),
            Rgba(0x9A5B00)};
}

bool SystemUsesLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    return RegGetValue(
               HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
               L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
               &size) == ERROR_SUCCESS &&
           value != 0;
}

float EaseOutCubic(float x) {
    return 1 - std::pow(1 - x, 3.0f);
}

// A soft spring: overshoots a little and settles.
float EaseOutBack(float x) {
    constexpr float c1 = 0.6f;
    constexpr float c3 = c1 + 1;
    return 1 + c3 * std::pow(x - 1, 3.0f) + c1 * std::pow(x - 1, 2.0f);
}

D2D1_COLOR_F Mix(D2D1_COLOR_F a, D2D1_COLOR_F b, float k) {
    return D2D1::ColorF(a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k,
                        a.b + (b.b - a.b) * k, a.a + (b.a - a.a) * k);
}

D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float alpha) {
    c.a = alpha;
    return c;
}

// Relative luminance (WCAG).
float Luminance(D2D1_COLOR_F c) {
    auto channel = [](float v) {
        return v <= 0.03928f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f);
    };
    return 0.2126f * channel(c.r) + 0.7152f * channel(c.g) + 0.0722f * channel(c.b);
}

float Contrast(D2D1_COLOR_F a, D2D1_COLOR_F b) {
    const float x = Luminance(a);
    const float y = Luminance(b);
    return (std::max(x, y) + 0.05f) / (std::min(x, y) + 0.05f);
}

// The accent darkened until it reads on the light background (~4.5:1).
D2D1_COLOR_F ReadableOnLight(D2D1_COLOR_F c) {
    const D2D1_COLOR_F paper = Rgba(0xF4F3EF);
    D2D1_COLOR_F out = c;
    for (int k = 1; k <= 20 && Contrast(out, paper) < 4.5f; k++) {
        const float f = 1 - k * 0.045f;
        out = D2D1::ColorF(c.r * f, c.g * f, c.b * f);
    }
    return out;
}

// The text on an accent fill.
D2D1_COLOR_F OnAccent(D2D1_COLOR_F accent) {
    return Luminance(accent) > 0.45f ? Rgba(0x0B0B0C) : Rgba(0xFFFFFF);
}

// The user's accent, or nothing for the default lime (its hand-tuned
// colors stay).
std::optional<D2D1_COLOR_F> CustomAccent() {
    const std::string accent = CurrentConfig().accent;
    const std::optional<UINT32> rgb = ParseAccent(accent);
    if (!rgb || *rgb == 0xD7FF3F) {
        return std::nullopt;
    }
    return Rgba(*rgb);
}

enum class Hit {
    None,
    Stop,
    Cancel,
    Dismiss,
    Chip,
    Copy,
    Paste,
    Replace,
    OpenKey,
    Retry,
};

// Something clickable, in card coordinates.
struct HitBox {
    D2D1_RECT_F rect;
    Hit hit;
    int chip = -1;
};

struct Chip {
    std::wstring label;
    std::wstring icon;
    // A style id, "translate", "original", "back", "notranslate" or
    // "lang:xx".
    std::string id;
    bool on = false;
    D2D1_RECT_F rect{};
    // A language's flag before the label ("" = none).
    std::string flag;
};

// A piece of the live text and how it arrived (FlowVoice's chunks): words
// added at the end fade in; a rewrite brightens from 30%; the part that may
// still change stays at 70% until confirmed.
struct LiveChunk {
    UINT32 start;
    UINT32 length;
    bool rewrite;
    bool stable;
    // When it arrived (0 = no animation) and when it got confirmed.
    ULONGLONG born;
    ULONGLONG stableAt;
};

struct CardSize {
    float w = 0;
    float h = 0;
    float radius = 0;
};

// The FlowVoice mark ("Pauta"): voice bars landing on a ruled line as a
// caret, from its icon's source (1024 units). Small sizes get the simplified
// art of its 16 px icon. `caret` and `caretEnd`: the caret's colors, top and
// bottom.
void DrawMark(ID2D1RenderTarget* target,
              D2D1_POINT_2F at,
              float size,
              bool small,
              D2D1_COLOR_F caret,
              D2D1_COLOR_F caretEnd) {
    ComPtr<ID2D1SolidColorBrush> solid;
    if (FAILED(target->CreateSolidColorBrush(Rgba(0xFFFFFF), solid.GetAddressOf()))) {
        return;
    }
    // A vertical gradient over [top, bottom].
    auto vertical = [&](std::initializer_list<D2D1_GRADIENT_STOP> stops, float top,
                        float bottom) {
        ComPtr<ID2D1GradientStopCollection> collection;
        ComPtr<ID2D1LinearGradientBrush> brush;
        if (SUCCEEDED(target->CreateGradientStopCollection(stops.begin(), (UINT32)stops.size(),
                                                           collection.GetAddressOf()))) {
            target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties({0, top}, {0, bottom}), collection.Get(),
                brush.GetAddressOf());
        }
        return brush;
    };
    auto fill = [&](float x, float y, float w, float h, float r, ID2D1Brush* brush) {
        if (brush) {
            target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r),
                                         brush);
        }
    };
    D2D1_MATRIX_3X2_F old;
    target->GetTransform(&old);
    target->SetTransform(D2D1::Matrix3x2F::Scale(size / 1024, size / 1024) *
                         D2D1::Matrix3x2F::Translation(at.x, at.y) * old);
    fill(0, 0, 1024, 1024, 232,
         vertical({{0, Rgba(small ? 0x222226 : 0x1E1E21)}, {1, Rgba(0x0B0B0C)}}, 0, 1024).Get());
    if (small) {
        solid->SetColor(Rgba(0xEDEDEA));
        fill(182, 362, 136, 300, 68, solid.Get());
        fill(382, 252, 136, 520, 68, solid.Get());
        solid->SetColor(caret);
        fill(666, 196, 136, 632, 40, solid.Get());
        fill(584, 164, 300, 128, 56, solid.Get());
        fill(584, 732, 300, 128, 56, solid.Get());
        target->SetTransform(old);
        return;
    }
    if (auto rim = vertical({{0, Rgba(0xFFFFFF, 0.22f)},
                             {0.18f, Rgba(0xFFFFFF, 0.04f)},
                             {0.85f, Rgba(0x000000, 0)},
                             {1, Rgba(0x000000, 0.5f)}},
                            0, 1024)) {
        target->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(5, 5, 1019, 1019), 227, 227),
                                     rim.Get(), 10);
    }
    // The ruled lines and the base line.
    for (float y : {300.0f, 512.0f, 724.0f}) {
        solid->SetColor(Rgba(0x000000, 0.55f));
        target->FillRectangle(D2D1::RectF(150, y - 3, 874, y + 3), solid.Get());
        solid->SetColor(Rgba(0xFFFFFF, 0.10f));
        target->FillRectangle(D2D1::RectF(150, y + 3, 874, y + 7), solid.Get());
    }
    solid->SetColor(WithAlpha(caret, 0.45f));
    fill(174, 768, 706, 12, 6, solid.Get());
    // The voice, each bar with its own light.
    static constexpr float kBars[][3] = {{168, 427, 170}, {288, 317, 390}, {408, 382, 260},
                                         {520, 447, 130}};
    for (const auto& bar : kBars) {
        fill(bar[0], bar[1], 92, bar[2], 46,
             vertical({{0, Rgba(0xFFFFFF)}, {1, Rgba(0xC9C9C4)}}, bar[1], bar[1] + bar[2]).Get());
    }
    // The caret.
    static constexpr float kCaret[][5] = {
        {710, 250, 84, 524, 42}, {644, 208, 216, 84, 42}, {644, 732, 216, 84, 42}};
    for (const auto& part : kCaret) {
        fill(part[0], part[1], part[2], part[3], part[4],
             vertical({{0, caret}, {1, caretEnd}}, part[1], part[1] + part[3]).Get());
    }
    target->SetTransform(old);
}

// FlowVoice's icon (its simplified art at small sizes), drawn with Direct2D:
// the tray's, and the settings window's.
HICON MakeMarkIcon(int size) {
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!color || !mask || !dc) {
        if (color) DeleteObject(color);
        if (mask) DeleteObject(mask);
        if (dc) DeleteDC(dc);
        return nullptr;
    }
    const HGDIOBJ old = SelectObject(dc, color);
    bool drawn = false;
    ComPtr<ID2D1Factory> factory;
    ComPtr<ID2D1DCRenderTarget> target;
    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    const RECT rect{0, 0, size, size};
    if (SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf())) &&
        SUCCEEDED(factory->CreateDCRenderTarget(&props, target.GetAddressOf())) &&
        SUCCEEDED(target->BindDC(dc, &rect))) {
        target->BeginDraw();
        target->Clear(D2D1::ColorF(0, 0));
        const bool small = size <= 28;
        DrawMark(target.Get(), {0, 0}, (float)size, small, Rgba(small ? 0xD7FF3F : 0xEBFF8F),
                 Rgba(small ? 0xD7FF3F : 0xB9E01F));
        drawn = SUCCEEDED(target->EndDraw());
    }
    SelectObject(dc, old);
    DeleteDC(dc);
    // Icons take straight (not premultiplied) alpha.
    auto* pixels = (BYTE*)bits;
    for (int i = 0; i < size * size; i++) {
        BYTE* px = pixels + i * 4;
        if (px[3] && px[3] < 255) {
            for (int c = 0; c < 3; c++) {
                px[c] = (BYTE)std::min(255, px[c] * 255 / px[3]);
            }
        }
    }
    ICONINFO info{TRUE, 0, 0, mask, color};
    HICON icon = drawn ? CreateIconIndirect(&info) : nullptr;
    DeleteObject(color);
    DeleteObject(mask);
    return icon;
}

// Glass (UI thread, FlowVoice 2.1, after the island mod's Liquid Glass):
// Windows' own blur of what's behind the bar. A composition visual with the
// host backdrop brush, clipped to the card's rounded box, in a click-through
// window of its own right under the overlay. Windows draws it on the GPU:
// per frame only the box moves. Needs Windows' transparency effects (off, or
// with the energy saver, the bar stays solid).

const WCHAR kGlassClass[] = L"AIVoiceTypingGlass_" APP_ID;

bool GlassAvailable() {
    DWORD transparency = 1;
    DWORD size = sizeof(transparency);
    RegGetValue(HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &transparency, &size);
    SYSTEM_POWER_STATUS power{};
    const bool saver = GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1;
    return transparency != 0 && !saver;
}

// Windows.UI.Composition's interop for a desktop window.
struct ICompositorDesktopInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND window,
                                                        BOOL isTopmost,
                                                        void** target) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD threadId) = 0;
};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ICompositorDesktopInteropLocal>{
    0x29E691FA, 0x4567, 0x4DCA, {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};
// DWMWA_USE_HOSTBACKDROPBRUSH: a window of an app that isn't from the Store
// shows Windows' blur only with this.
constexpr DWORD kDwmUseHostBackdropBrush = 17;

LRESULT CALLBACK GlassWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCHITTEST) {
        return HTTRANSPARENT;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

class Glass {
   public:
    // The blur under `box` (pixels, in the overlay window), with `radius`
    // (pixels) and `opacity`. False: Windows can't show it (Windows 10, say).
    bool Show(HWND owner, POINT position, SIZE size, D2D1_RECT_F box, float radius,
              float opacity);
    void Hide();
    // Its window goes (the compositor stays).
    void Release();
    // On the UI thread, before it ends.
    void Destroy();

   private:
    bool Ensure();

    HWND m_hwnd = nullptr;
    bool m_failed = false;
    bool m_visible = false;
    POINT m_position{};
    SIZE m_size{};
    winrt::Windows::System::DispatcherQueueController m_queue{nullptr};
    winrt::Windows::UI::Composition::Compositor m_compositor{nullptr};
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget m_target{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual m_visual{nullptr};
    winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry m_shape{nullptr};
};

bool Glass::Ensure() {
    namespace Composition = winrt::Windows::UI::Composition;
    if (m_visual) {
        return true;
    }
    if (!m_queue) {
        // The compositor needs a dispatcher queue on this thread.
        using CreateController_t = HRESULT(WINAPI*)(DispatcherQueueOptions, void**);
        static const HMODULE messaging =
            LoadLibraryEx(L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        const auto createController =
            messaging ? (CreateController_t)GetProcAddress(messaging,
                                                           "CreateDispatcherQueueController")
                      : nullptr;
        const DispatcherQueueOptions options{sizeof(options), DQTYPE_THREAD_CURRENT,
                                             DQTAT_COM_STA};
        if (!createController) {
            return false;
        }
        winrt::check_hresult(createController(options, winrt::put_abi(m_queue)));
    }
    if (!m_compositor) {
        m_compositor = Composition::Compositor();
    }
    // The mouse goes through it.
    m_hwnd = CreateWindowEx(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                            kGlassClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_module,
                            nullptr);
    if (!m_hwnd) {
        return false;
    }
    SetLayeredWindowAttributes(m_hwnd, 0, 255, LWA_ALPHA);
    const BOOL hostBackdrop = TRUE;
    winrt::check_hresult(DwmSetWindowAttribute(m_hwnd, kDwmUseHostBackdropBrush, &hostBackdrop,
                                               sizeof(hostBackdrop)));
    auto interop = m_compositor.as<ICompositorDesktopInteropLocal>();
    winrt::check_hresult(interop->CreateDesktopWindowTarget(m_hwnd, TRUE, winrt::put_abi(m_target)));
    const Composition::ContainerVisual root = m_compositor.CreateContainerVisual();
    root.RelativeSizeAdjustment({1, 1});
    m_target.Root(root);
    m_visual = m_compositor.CreateSpriteVisual();
    m_visual.Brush(m_compositor.CreateHostBackdropBrush());
    m_shape = m_compositor.CreateRoundedRectangleGeometry();
    m_visual.Clip(m_compositor.CreateGeometricClip(m_shape));
    root.Children().InsertAtTop(m_visual);
    return true;
}

bool Glass::Show(HWND owner, POINT position, SIZE size, D2D1_RECT_F box, float radius,
                 float opacity) {
    if (m_failed) {
        return false;
    }
    try {
        if (!Ensure()) {
            m_failed = true;
            return false;
        }
        // Right under the overlay (which may have moved to another monitor,
        // or come back over it when shown).
        if (!m_visible || position.x != m_position.x || position.y != m_position.y ||
            size.cx != m_size.cx || size.cy != m_size.cy ||
            GetWindow(owner, GW_HWNDNEXT) != m_hwnd) {
            SetWindowPos(m_hwnd, owner, position.x, position.y, size.cx, size.cy,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
            m_position = position;
            m_size = size;
        }
        const winrt::Windows::Foundation::Numerics::float2 extent{box.right - box.left,
                                                                  box.bottom - box.top};
        m_visual.Offset({box.left, box.top, 0});
        m_visual.Size(extent);
        m_shape.Size(extent);
        const float r = std::clamp(radius, 0.0f, std::min(extent.x, extent.y) / 2);
        m_shape.CornerRadius({r, r});
        m_visual.Opacity(std::clamp(opacity, 0.0f, 1.0f));
        m_visible = true;
        return true;
    } catch (winrt::hresult_error const& e) {
        Log(L"Glass unavailable: %08X", (unsigned)e.code());
        m_failed = true;
        Hide();
        return false;
    }
}

void Glass::Hide() {
    if (m_hwnd && m_visible) {
        ShowWindow(m_hwnd, SW_HIDE);
    }
    m_visible = false;
}

void Glass::Release() {
    m_visual = nullptr;
    m_shape = nullptr;
    m_target = nullptr;
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
    m_visible = false;
}

void Glass::Destroy() {
    Release();
    m_compositor = nullptr;
    if (m_queue) {
        auto queue = std::move(m_queue);
        // The queue ends with the messages it still has (pumped here, a
        // short while at the most).
        try {
            const auto shutdown = queue.ShutdownQueueAsync();
            for (int i = 0; i < 100 && shutdown.Status() ==
                                           winrt::Windows::Foundation::AsyncStatus::Started;
                 i++) {
                MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
                MSG msg;
                while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    DispatchMessage(&msg);
                }
            }
        } catch (winrt::hresult_error const& e) {
            Log(L"Ending the glass queue failed: %08X", (unsigned)e.code());
        }
    }
}

class Overlay {
   public:
    bool Create();
    void Destroy();
    HWND Hwnd() const { return m_hwnd; }
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

   private:
    LRESULT Handle(UINT msg, WPARAM wp, LPARAM lp);

    void RegisterHotkeys();
    void UnregisterHotkeys();
    void SetEscapeHotkey(bool on);
    void SetAiHotkey(bool on);
    void OnState();
    void OnPreview();
    void UpdateLiveChunks(const std::wstring& next, size_t stable);
    float Glide(ULONGLONG now) const;
    void PickMonitor();
    void Place();
    void LoadPalette();
    bool EnsureSurface();
    bool EnsureGlassBrushes();
    bool EnsureFadeMask();
    void ResetBrushes();
    void ReleaseSurface();
    void StartFrames();
    void Frame();
    void UpdateWave(ULONGLONG now);
    void Layout();
    void LayoutDone();
    void LayoutError();
    void Render(float appear, ULONGLONG now);
    void DrawListening(ULONGLONG now);
    void DrawProcessing();
    void DrawDone();
    void DrawError();
    void DrawChip(const Chip& chip, int index);
    void DrawButton(const D2D1_RECT_F& rect,
                    PCWSTR icon,
                    const std::wstring& label,
                    bool primary,
                    bool hover);
    void DrawRoundIcon(D2D1_POINT_2F center,
                       float size,
                       PCWSTR icon,
                       D2D1_COLOR_F background,
                       D2D1_COLOR_F color);
    void DrawLife(float total);
    void DrawText(const std::wstring& text,
                  IDWriteTextFormat* format,
                  D2D1_RECT_F rect,
                  D2D1_COLOR_F color);
    void DrawLayout(D2D1_POINT_2F origin, IDWriteTextLayout* layout);
    float TextWidth(const std::wstring& text, IDWriteTextFormat* format);
    ComPtr<IDWriteTextLayout> MakeLayout(const std::wstring& text,
                                         IDWriteTextFormat* format,
                                         float width,
                                         float maxHeight);
    IDWriteTextFormat* Format(float size,
                              bool mono = false,
                              DWRITE_FONT_WEIGHT weight = DWRITE_FONT_WEIGHT_NORMAL,
                              bool icon = false,
                              bool wrap = false);
    D2D1_RECT_F CardRect(const CardSize& size) const;
    void OnMouseMove(POINT client);
    void OnClick(POINT client);
    int HitAt(POINT client) const;
    bool LifePaused() const;
    std::wstring ShownText() const;

    HWND m_hwnd = nullptr;
    OverlayState m_state;
    bool m_visible = false;
    bool m_hiding = false;
    ULONGLONG m_appearStart = 0;
    bool m_escapeRegistered = false;
    bool m_aiHotkeyRegistered = false;
    // The recording the 12-minute limit already stopped (its start).
    ULONGLONG m_autoStopped = 0;
    // The global shortcuts (dictate, translate, Command, paste again), as
    // registered last (registered again only when they change).
    struct Shortcut {
        int id;
        std::wstring text;
        UINT vk = 0;
        bool registered = false;
    };
    Shortcut m_shortcuts[4] = {{kHotkeyDictate}, {kHotkeyTranslate}, {kHotkeyCommand},
                               {kHotkeyPasteLast}};
    bool m_hotkeysSet = false;
    bool m_holdMode = false;
    // The width setting's sizes and text size.
    OverlaySizes m_sizes = kNormalSizes;
    float m_textSize = 14;
    // The listening card's rows (card coordinates).
    float m_rowY = 0;
    float m_previewTop = 0;
    float m_cmdTop = 0;
    float m_cmdH = 0;
    bool m_top = false;
    bool m_reducedMotion = false;
    Palette m_palette = DarkPalette();

    // Where the bar shows: chosen once per recording.
    POINT m_monitorPoint{};
    UINT m_dpi = 96;
    POINT m_position{};
    SIZE m_size{};

    // The card: animated from one size to the next.
    CardSize m_from;
    CardSize m_to;
    ULONGLONG m_morphStart = 0;
    ULONGLONG m_contentStart = 0;
    std::vector<HitBox> m_hits;
    std::vector<Chip> m_chips;
    int m_hover = -1;
    bool m_mouseInCard = false;
    bool m_tracking = false;
    // Result card: the translation picker, the original, the "copied" tick,
    // the chip being applied.
    bool m_picker = false;
    bool m_showOriginal = false;
    ULONGLONG m_copiedAt = 0;
    std::string m_busyChip;
    // When the chips started coming in, and when the text last changed.
    ULONGLONG m_chipsStart = 0;
    ULONGLONG m_textStart = 0;
    // Countdown before the card closes by itself (paused on hover).
    float m_lifeLeft = 0;
    float m_lifeTotal = 0;
    // The frame timer runs.
    bool m_framesOn = false;
    // The last message to the window (a card still drawing a moment after
    // it), and the countdown line's length last drawn, in 3 px steps.
    ULONGLONG m_lastEvent = 0;
    int m_lifeStep = -1;
    // Layout results.
    ComPtr<IDWriteTextLayout> m_mainText;
    ComPtr<IDWriteTextLayout> m_warnText;
    ComPtr<IDWriteTextLayout> m_previewText;
    float m_mainTextY = 0;
    float m_mainTextH = 0;
    float m_warnY = 0;
    float m_warnH = 0;
    float m_actionsY = 0;
    float m_previewH = 0;
    float m_previewTotalH = 0;
    std::wstring m_liveText;
    size_t m_liveStable = 0;
    std::vector<LiveChunk> m_liveChunks;
    std::vector<ComPtr<ID2D1SolidColorBrush>> m_chunkBrushes;
    UINT32 m_liveLines = 0;
    // The old lines glide up when a line is added.
    float m_glideFrom = 0;
    ULONGLONG m_glideStart = 0;
    D2D1_RECT_F m_copyRect{};
    D2D1_RECT_F m_pasteRect{};
    bool m_pasteReplace = false;
    D2D1_RECT_F m_keyRect{};
    std::wstring m_processingLabel;

    // The glass look (LoadPalette decides it, once per appearance) and the
    // card's tint this frame.
    Glass m_glass;
    bool m_glassOn = false;
    bool m_glassTranslucent = false;
    bool m_glassLight = false;
    bool m_lightTheme = false;
    D2D1_COLOR_F m_tint{};
    // The bright edge (lighter at the top), the sheen and the light along
    // the bottom ("light and shadow").
    ComPtr<ID2D1LinearGradientBrush> m_rim;
    ComPtr<ID2D1LinearGradientBrush> m_sheen;
    ComPtr<ID2D1RadialGradientBrush> m_glow;
    bool m_rimLight = false;
    FlagPainter m_flags;
    // The live text's fade at the top (alpha 0 → 1).
    ComPtr<ID2D1LinearGradientBrush> m_fadeMask;

    ComPtr<ID2D1Factory> m_factory;
    ComPtr<IDWriteFactory> m_dwrite;
    ComPtr<ID2D1DCRenderTarget> m_target;
    ComPtr<ID2D1SolidColorBrush> m_brush;
    HDC m_dc = nullptr;
    HBITMAP m_bitmap = nullptr;
    HGDIOBJ m_oldBitmap = nullptr;
    std::wstring m_textFamily;
    std::wstring m_monoFamily;
    std::wstring m_iconFamily;
    struct CachedFormat {
        float size;
        bool mono;
        DWRITE_FONT_WEIGHT weight;
        bool icon;
        bool wrap;
        ComPtr<IDWriteTextFormat> format;
    };
    std::vector<CachedFormat> m_formats;
    // The interface language they were made for.
    int m_formatsLanguage = -1;

    // Waveform: center bars taller (envelope), speech rippling outward from
    // the center (lag, in frames).
    float m_envelope[kBars] = {};
    int m_lag[kBars] = {};
    float m_scales[kBars] = {};
    float m_hist[kHistory] = {};
    int m_histPos = 0;
    float m_amp = 0;
    float m_peak = 0.3f;
    float m_floor = -1;
    ULONGLONG m_lastFrame = 0;
    ULONGLONG m_processStart = 0;
    float m_processFrom[kBars] = {};
};

bool Overlay::Create() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 m_factory.GetAddressOf())) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                   __uuidof(IDWriteFactory),
                                   (IUnknown**)m_dwrite.GetAddressOf()))) {
        Log(L"Direct2D not available");
        return false;
    }
    // The first font of each list that is installed.
    ComPtr<IDWriteFontCollection> fonts;
    m_dwrite->GetSystemFontCollection(fonts.GetAddressOf(), FALSE);
    auto pick = [&](std::initializer_list<PCWSTR> families) {
        for (PCWSTR family : families) {
            UINT32 index;
            BOOL exists = FALSE;
            if (fonts && SUCCEEDED(fonts->FindFamilyName(family, &index,
                                                         &exists)) &&
                exists) {
                return std::wstring(family);
            }
        }
        return std::wstring(L"Segoe UI");
    };
    m_textFamily = pick({L"Segoe UI Variable Text", L"Segoe UI"});
    m_monoFamily = pick({L"Cascadia Mono", L"Cascadia Code", L"Consolas"});
    m_iconFamily = pick({L"Segoe Fluent Icons", L"Segoe MDL2 Assets"});
    for (int i = 0; i < kBars; i++) {
        m_envelope[i] =
            0.42f + 0.58f * std::pow(std::sin(3.14159265f * (i + 0.5f) / kBars),
                                     1.3f);
        m_lag[i] = (int)std::lround(std::fabs(i - (kBars - 1) / 2.0f) * (23.0f / kBars));
    }

    m_hwnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kOverlayClass, L"AI Voice Typing", WS_POPUP, 0, 0, 1, 1, nullptr,
        nullptr, g_module, this);
    if (!m_hwnd) {
        Log(L"CreateWindowEx failed: %u", GetLastError());
        return false;
    }
    g_overlayWnd = m_hwnd;
    RegisterHotkeys();
    return true;
}

void Overlay::Destroy() {
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
    }
    m_glass.Destroy();
    ReleaseSurface();
    m_mainText.Reset();
    m_warnText.Reset();
    m_previewText.Reset();
    m_formats.clear();
    ResetBrushes();
    m_target.Reset();
    m_dwrite.Reset();
    m_factory.Reset();
}

LRESULT CALLBACK Overlay::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* create = (CREATESTRUCT*)lp;
        SetWindowLongPtr(hwnd, GWLP_USERDATA,
                         (LONG_PTR)create->lpCreateParams);
        ((Overlay*)create->lpCreateParams)->m_hwnd = hwnd;
    }
    auto* self = (Overlay*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    if (!self) {
        return DefWindowProc(hwnd, msg, wp, lp);
    }
    if (msg == WM_NCDESTROY) {
        SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
        self->m_hwnd = nullptr;
        return DefWindowProc(hwnd, msg, wp, lp);
    }
    return self->Handle(msg, wp, lp);
}

void Overlay::UnregisterHotkeys() {
    for (Shortcut& shortcut : m_shortcuts) {
        if (shortcut.registered) {
            UnregisterHotKey(m_hwnd, shortcut.id);
            shortcut.registered = false;
        }
    }
    m_hotkeysSet = false;
}

void Overlay::RegisterHotkeys() {
    const Settings s = CurrentSettings();
    m_holdMode = s.holdMode;
    m_top = s.overlayTop;
    const std::wstring wanted[] = {s.dictateHotkey, s.translateHotkey, s.commandHotkey,
                                   s.pasteLastHotkey};
    // (Another option changed: the shortcuts stay as they are.)
    bool same = m_hotkeysSet;
    for (int i = 0; i < 4; i++) {
        same = same && m_shortcuts[i].text == wanted[i];
    }
    if (same) {
        return;
    }
    UnregisterHotkeys();
    m_hotkeysSet = true;
    std::wstring problems;
    auto add = [&](int id, const std::wstring& text, UINT* vk) {
        if (text.empty()) {
            return false;
        }
        UINT modifiers;
        if (!ParseHotkey(text, &modifiers, vk)) {
            Log(L"Invalid shortcut: %s", text.c_str());
            problems += (problems.empty() ? L"" : L"\n") +
                        (T(L"Invalid shortcut: ", L"Atalho inválido: ") + text);
            return false;
        }
        if (!RegisterHotKey(m_hwnd, id, modifiers | MOD_NOREPEAT, *vk)) {
            Log(L"Shortcut %s not registered: %u", text.c_str(),
                   GetLastError());
            problems += (problems.empty() ? L"" : L"\n") +
                        Printf(T(L"%s is in use by another program.",
                                 L"%s está em uso por outro programa."),
                               text.c_str());
            return false;
        }
        return true;
    };
    for (int i = 0; i < 4; i++) {
        Shortcut& shortcut = m_shortcuts[i];
        shortcut.text = wanted[i];
        shortcut.registered = add(shortcut.id, shortcut.text, &shortcut.vk);
    }
    if (!problems.empty()) {
        ShowError(problems + T(L" Choose another one in the settings (Shortcuts).",
                               L" Escolha outro nas configurações (Atalhos)."));
    }
}

// Esc is taken only while recording, so it keeps working in other apps (the
// bar's cancel button stops the processing).
void Overlay::SetEscapeHotkey(bool on) {
    if (on == m_escapeRegistered) {
        return;
    }
    if (on) {
        m_escapeRegistered =
            RegisterHotKey(m_hwnd, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);
    } else {
        UnregisterHotKey(m_hwnd, kHotkeyEscape);
        m_escapeRegistered = false;
    }
}

// Tab também só enquanto um ditado com a escolha "Com IA / Sem IA" grava (a
// pessoa está falando, não digitando). No modo segurar, as teclas do atalho
// estão apertadas: vale também Tab com elas.
void Overlay::SetAiHotkey(bool on) {
    if (on == m_aiHotkeyRegistered) {
        return;
    }
    if (on) {
        m_aiHotkeyRegistered = RegisterHotKey(m_hwnd, kHotkeyAiToggle, MOD_NOREPEAT, VK_TAB);
        UINT modifiers = 0;
        UINT vk = 0;
        if (m_holdMode && ParseHotkey(Utf8ToWide(CurrentConfig().dictateHotkey), &modifiers, &vk) &&
            modifiers) {
            RegisterHotKey(m_hwnd, kHotkeyAiToggleHeld, modifiers | MOD_NOREPEAT, VK_TAB);
        }
    } else {
        UnregisterHotKey(m_hwnd, kHotkeyAiToggle);
        UnregisterHotKey(m_hwnd, kHotkeyAiToggleHeld);
        m_aiHotkeyRegistered = false;
    }
}

// The monitor of the window being typed into; the one under the mouse when
// that's the desktop, the taskbar or nothing. Never follows the mouse
// afterwards.
void Overlay::PickMonitor() {
    HMONITOR monitor = nullptr;
    const HWND foreground = GetForegroundWindow();
    WCHAR className[64] = L"";
    if (foreground) {
        GetClassName(foreground, className, ARRAYSIZE(className));
    }
    static constexpr PCWSTR kShellClasses[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"};
    const bool shell = std::any_of(
        std::begin(kShellClasses), std::end(kShellClasses),
        [&](PCWSTR c) { return wcscmp(className, c) == 0; });
    if (foreground && !shell) {
        monitor = MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL);
    }
    if (!monitor) {
        POINT cursor;
        GetCursorPos(&cursor);
        monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    }
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfo(monitor, &info)) {
        m_monitorPoint = {(info.rcMonitor.left + info.rcMonitor.right) / 2,
                          (info.rcMonitor.top + info.rcMonitor.bottom) / 2};
    }
}

// Size and position for the chosen monitor's scale.
void Overlay::Place() {
    // (The monitor may be gone: the nearest one.)
    const HMONITOR monitor =
        MonitorFromPoint(m_monitorPoint, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        dpiX = 96;
    }
    m_dpi = dpiX;
    const float scale = m_dpi / 96.0f;
    m_size = {(LONG)std::ceil(kWindowW * scale),
              (LONG)std::ceil(kWindowH * scale)};
    MONITORINFO info{sizeof(info)};
    GetMonitorInfo(monitor, &info);
    const RECT& work = info.rcWork;
    // (FlowVoice's: the card 50 px from the taskbar.)
    const LONG gap = (LONG)std::lround(28 * scale);
    m_position.x = (work.left + work.right - m_size.cx) / 2;
    m_position.y = m_top ? work.top + gap : work.bottom - gap - m_size.cy;
}

void Overlay::LoadPalette() {
    const Config c = CurrentConfig();
    const bool light =
        c.theme == "light" || (c.theme == "system" && SystemUsesLightTheme());
    m_palette = light ? LightPalette() : DarkPalette();
    if (const std::optional<D2D1_COLOR_F> accent = CustomAccent()) {
        const D2D1_COLOR_F line = light ? ReadableOnLight(*accent) : *accent;
        m_palette.accent = *accent;
        m_palette.onAccent = OnAccent(*accent);
        m_palette.accentLine = line;
        m_palette.accentSoft = WithAlpha(line, light ? 0.18f : 0.22f);
        if (!light) {
            m_palette.wave = *accent;
        }
    }
    m_palette.ok = m_palette.accent;
    m_palette.onOk = m_palette.onAccent;
    if (IsWarmAccent(ParseAccent(c.accent).value_or(0))) {
        m_palette.ok = light ? Rgba(0x1C7A43) : Rgba(0x62D98F);
        m_palette.onOk = light ? Rgba(0xFFFFFF) : Rgba(0x0B0B0C);
    }
    m_lightTheme = light;
    m_glassOn = c.overlayGlass != "solid" && GlassAvailable();
    m_glassTranslucent = c.overlayGlass == "translucent";
    m_glassLight = c.glassLight;
    if (m_glassOn) {
        // Readable over anything behind (a white page, a bright video): the
        // secondary text close to the main one, stronger lines and fills.
        m_palette.text2 = WithAlpha(m_palette.text, 0.82f);
        m_palette.line = WithAlpha(m_palette.text, 0.24f);
        m_palette.hover = WithAlpha(m_palette.text, 0.13f);
    } else {
        m_glass.Hide();
    }
    m_sizes = c.overlayWidth == "compact" ? kCompactSizes
              : c.overlayWidth == "wide"  ? kWideSizes
                                          : kNormalSizes;
    // Compact also makes the text a little smaller.
    m_textSize = c.overlayWidth == "compact" ? 13 : 14;
}

bool Overlay::EnsureSurface() {
    BITMAP current{};
    if (m_bitmap && GetObject(m_bitmap, sizeof(current), &current) &&
        current.bmWidth == m_size.cx && current.bmHeight == m_size.cy &&
        m_target) {
        return true;
    }
    ReleaseSurface();
    HDC screen = GetDC(nullptr);
    m_dc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = m_size.cx;
    bmi.bmiHeader.biHeight = -m_size.cy;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits;
    m_bitmap = CreateDIBSection(m_dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!m_dc || !m_bitmap) {
        ReleaseSurface();
        return false;
    }
    m_oldBitmap = SelectObject(m_dc, m_bitmap);
    if (!m_target) {
        const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96, 96);
        if (FAILED(m_factory->CreateDCRenderTarget(&props,
                                                   m_target.GetAddressOf()))) {
            ReleaseSurface();
            return false;
        }
        m_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        m_brush.Reset();
        m_chunkBrushes.clear();
    }
    const RECT rect{0, 0, m_size.cx, m_size.cy};
    if (FAILED(m_target->BindDC(m_dc, &rect))) {
        ReleaseSurface();
        return false;
    }
    if (!m_brush) {
        m_target->CreateSolidColorBrush(Rgba(0xFFFFFF), m_brush.GetAddressOf());
    }
    return m_brush != nullptr;
}

void Overlay::ResetBrushes() {
    m_brush.Reset();
    m_chunkBrushes.clear();
    m_rim.Reset();
    m_sheen.Reset();
    m_glow.Reset();
    m_fadeMask.Reset();
    m_flags.Reset();
}

bool Overlay::EnsureFadeMask() {
    if (m_fadeMask) {
        return true;
    }
    const D2D1_GRADIENT_STOP stops[] = {{0, D2D1::ColorF(1, 1, 1, 0)},
                                        {1, D2D1::ColorF(1, 1, 1, 1)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    return SUCCEEDED(m_target->CreateGradientStopCollection(stops, 2,
                                                            collection.GetAddressOf())) &&
           SUCCEEDED(m_target->CreateLinearGradientBrush(
               D2D1::LinearGradientBrushProperties({0, 0}, {0, 1}), collection.Get(),
               m_fadeMask.GetAddressOf()));
}

// The glass's gradients (made with the render target, for the theme).
bool Overlay::EnsureGlassBrushes() {
    if (m_rim && m_rimLight == m_lightTheme) {
        return true;
    }
    m_rim.Reset();
    m_sheen.Reset();
    m_glow.Reset();
    m_rimLight = m_lightTheme;
    auto linear = [&](std::initializer_list<D2D1_GRADIENT_STOP> stops,
                      ComPtr<ID2D1LinearGradientBrush>* brush) {
        ComPtr<ID2D1GradientStopCollection> collection;
        return SUCCEEDED(m_target->CreateGradientStopCollection(
                   stops.begin(), (UINT32)stops.size(), collection.GetAddressOf())) &&
               SUCCEEDED(m_target->CreateLinearGradientBrush(
                   D2D1::LinearGradientBrushProperties({0, 0}, {0, 1}), collection.Get(),
                   brush->GetAddressOf()));
    };
    const bool rim =
        m_lightTheme ? linear({{0.0f, D2D1::ColorF(1, 1, 1, 0.95f)},
                               {0.40f, D2D1::ColorF(1, 1, 1, 0.35f)},
                               {0.70f, D2D1::ColorF(0, 0, 0, 0.06f)},
                               {1.0f, D2D1::ColorF(1, 1, 1, 0.6f)}},
                              &m_rim)
                     : linear({{0.0f, D2D1::ColorF(1, 1, 1, 0.42f)},
                               {0.38f, D2D1::ColorF(1, 1, 1, 0.10f)},
                               {0.62f, D2D1::ColorF(1, 1, 1, 0.05f)},
                               {1.0f, D2D1::ColorF(1, 1, 1, 0.20f)}},
                              &m_rim);
    const bool sheen = linear({{0.0f, D2D1::ColorF(1, 1, 1, 0.13f)},
                               {0.46f, D2D1::ColorF(1, 1, 1, 0.03f)},
                               {0.52f, D2D1::ColorF(1, 1, 1, 0)},
                               {1.0f, D2D1::ColorF(1, 1, 1, 0)}},
                              &m_sheen);
    ComPtr<ID2D1GradientStopCollection> glowStops;
    const D2D1_GRADIENT_STOP glow[] = {{0.0f, D2D1::ColorF(1, 1, 1, 0.12f)},
                                       {0.7f, D2D1::ColorF(1, 1, 1, 0)}};
    const bool glowOk =
        SUCCEEDED(m_target->CreateGradientStopCollection(glow, 2, glowStops.GetAddressOf())) &&
        SUCCEEDED(m_target->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties({0, 0}, {0, 0}, 1, 1), glowStops.Get(),
            m_glow.GetAddressOf()));
    return rim && sheen && glowOk;
}

void Overlay::ReleaseSurface() {
    if (m_dc) {
        if (m_oldBitmap) {
            SelectObject(m_dc, m_oldBitmap);
            m_oldBitmap = nullptr;
        }
        DeleteDC(m_dc);
        m_dc = nullptr;
    }
    if (m_bitmap) {
        DeleteObject(m_bitmap);
        m_bitmap = nullptr;
    }
}

IDWriteTextFormat* Overlay::Format(float size,
                                   bool mono,
                                   DWRITE_FONT_WEIGHT weight,
                                   bool icon,
                                   bool wrap) {
    // (Made again in another interface language: its fallback fonts and
    // direction. It changes between frames, on this thread.)
    if (m_formatsLanguage != g_uiLanguage) {
        m_formats.clear();
        m_formatsLanguage = g_uiLanguage;
    }
    for (const CachedFormat& c : m_formats) {
        if (c.size == size && c.mono == mono && c.weight == weight &&
            c.icon == icon && c.wrap == wrap) {
            return c.format.Get();
        }
    }
    ComPtr<IDWriteTextFormat> format;
    const std::wstring& family =
        icon ? m_iconFamily : mono ? m_monoFamily : m_textFamily;
    if (FAILED(m_dwrite->CreateTextFormat(
            family.c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, UiLocaleName(), format.GetAddressOf()))) {
        return nullptr;
    }
    if (icon) {
        format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    } else if (!wrap) {
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    DWRITE_TRIMMING trimming{wrap ? DWRITE_TRIMMING_GRANULARITY_WORD
                                  : DWRITE_TRIMMING_GRANULARITY_CHARACTER,
                             0, 0};
    ComPtr<IDWriteInlineObject> ellipsis;
    if (!icon && SUCCEEDED(m_dwrite->CreateEllipsisTrimmingSign(
                     format.Get(), ellipsis.GetAddressOf()))) {
        format->SetTrimming(&trimming, ellipsis.Get());
    }
    m_formats.push_back({size, mono, weight, icon, wrap, format});
    return format.Get();
}

ComPtr<IDWriteTextLayout> Overlay::MakeLayout(const std::wstring& text,
                                              IDWriteTextFormat* format,
                                              float width,
                                              float maxHeight) {
    ComPtr<IDWriteTextLayout> layout;
    if (format) {
        m_dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), format,
                                   width, maxHeight, layout.GetAddressOf());
    }
    return layout;
}

float Overlay::TextWidth(const std::wstring& text, IDWriteTextFormat* format) {
    ComPtr<IDWriteTextLayout> layout = MakeLayout(text, format, 4000, 100);
    DWRITE_TEXT_METRICS metrics{};
    if (!layout || FAILED(layout->GetMetrics(&metrics))) {
        return 0;
    }
    return std::ceil(metrics.widthIncludingTrailingWhitespace);
}

D2D1_RECT_F Overlay::CardRect(const CardSize& size) const {
    const float left = (kWindowW - size.w) / 2;
    const float top = m_top ? kMargin : kWindowH - kMargin - size.h;
    return D2D1::RectF(left, top, left + size.w, top + size.h);
}

// The card's text, or its original: the transcript, or the text that was
// selected for a Command.
std::wstring Overlay::ShownText() const {
    const DictationResult& r = m_state.result;
    return m_showOriginal ? (r.command ? r.source : r.raw) : r.text;
}

bool Overlay::LifePaused() const {
    return m_mouseInCard || !m_busyChip.empty() || m_picker;
}

void Overlay::OnState() {
    AcquireSRWLockShared(&g_overlayLock);
    const OverlayState state = g_overlayState;
    ReleaseSRWLockShared(&g_overlayLock);
    if (state.seq == m_state.seq) {
        return;
    }
    const Phase previous = m_state.phase;
    const UINT64 previousResult = m_state.result.id;
    const bool previousChips = m_state.commandChips;
    const bool previousNoAi = m_state.noAi;
    const std::wstring previousText = m_state.result.text;
    m_state = state;
    if (state.phase != Phase::Done) {
        // A chip or paste pending belonged to the card that's gone (else an
        // error card would never close, and keep redrawing).
        m_busyChip.clear();
    }
    if (state.phase == Phase::Hidden) {
        SetEscapeHotkey(false);
        SetAiHotkey(false);
        if (m_visible && !m_hiding) {
            m_hiding = true;
            m_appearStart = GetTickCount64();
            StartFrames();
        }
        return;
    }
    SetEscapeHotkey(state.phase == Phase::Listening);
    SetAiHotkey(state.phase == Phase::Listening && state.aiChoice);
    // Só a escolha "Com IA / Sem IA" mudou: os botões ficam onde estão.
    const bool aiToggled = state.phase == Phase::Listening && previous == Phase::Listening &&
                           state.aiChoice && state.noAi != previousNoAi;
    if (state.phase == Phase::Listening && previous != Phase::Listening) {
        m_floor = -1;
        m_amp = 0;
        std::fill(std::begin(m_hist), std::end(m_hist), 0.0f);
        std::fill(std::begin(m_scales), std::end(m_scales), 0.1f);
        m_previewText.Reset();
        m_previewH = 0;
        m_liveText.clear();
        m_liveStable = 0;
        m_liveChunks.clear();
        m_liveLines = 0;
        m_glideFrom = 0;
    }
    if ((state.phase == Phase::Transcribing || state.phase == Phase::Refining) &&
        previous != Phase::Transcribing && previous != Phase::Refining) {
        m_processStart = GetTickCount64();
        std::copy(std::begin(m_scales), std::end(m_scales),
                  std::begin(m_processFrom));
    }
    const bool sameCard = state.phase == Phase::Done && previous == Phase::Done &&
                          state.result.id == previousResult;
    if ((state.phase != previous || (state.phase == Phase::Done && !sameCard)) &&
        CurrentConfig().sounds) {
        if (state.phase == Phase::Listening) {
            PlayBlip(Blip::Start);
        } else if (state.phase == Phase::Done) {
            PlayBlip(Blip::Done);
        } else if (state.phase == Phase::Error && !state.hint) {
            PlayBlip(Blip::Error);
        }
    }
    if (state.phase == Phase::Done) {
        if (!sameCard) {
            m_picker = false;
            m_showOriginal = false;
            m_copiedAt = 0;
        }
        // A chip's rewrite or the paste finished (they publish only then):
        // the card stays.
        m_busyChip.clear();
        if (!sameCard) {
            m_lifeTotal = m_lifeLeft = 6000;
        }
    } else if (state.phase == Phase::Error) {
        // (Longer with a recording to try again: with the history off, it's
        // the only place.)
        m_lifeTotal = m_lifeLeft = state.hint ? 5000.0f : state.retryId ? 30000.0f : 12000.0f;
    }
    if (aiToggled) {
    } else if (previous != state.phase || !sameCard) {
        m_contentStart = GetTickCount64();
        // The chips come in once the content does.
        m_chipsStart = m_contentStart + 90;
    } else if (state.commandChips && !previousChips) {
        m_chipsStart = GetTickCount64();
    }
    if (sameCard && state.result.text != previousText) {
        // A chip's new version comes in softly.
        m_textStart = GetTickCount64();
    }
    // A new recording, or something to show with the bar hidden: the
    // monitor is chosen now.
    const bool appearing = !m_visible || m_hiding;
    if (appearing || state.phase == Phase::Listening) {
        if (appearing || previous != Phase::Listening) {
            PickMonitor();
        }
        Place();
        if (appearing) {
            LoadPalette();
            m_visible = true;
            m_hiding = false;
            m_appearStart = GetTickCount64();
            m_from = {};
        }
    }
    Layout();
    StartFrames();
}

// FlowVoice's setLive: what changed since the last text becomes a new piece
// (appended, or rewritten from the start of the first changed word), and the
// pieces are split where the confirmed part ends.
void Overlay::UpdateLiveChunks(const std::wstring& next, size_t stable) {
    if (next == m_liveText && stable == m_liveStable) {
        return;
    }
    const std::wstring previous = m_liveText;
    m_liveText = next;
    m_liveStable = stable;
    if (next.empty()) {
        m_liveChunks.clear();
        return;
    }
    const ULONGLONG now = GetTickCount64();
    size_t c = 0;
    while (c < previous.size() && c < next.size() && previous[c] == next[c]) {
        c++;
    }
    const bool appended = c == previous.size();
    if (!appended) {
        while (c > 0 && next[c - 1] != L' ') {
            c--;
        }
    }
    std::vector<LiveChunk> out;
    for (const LiveChunk& chunk : m_liveChunks) {
        if (chunk.start >= c) {
            break;
        }
        LiveChunk kept = chunk;
        kept.length = (UINT32)std::min<size_t>(chunk.length, c - chunk.start);
        out.push_back(kept);
    }
    if (c < next.size()) {
        out.push_back({(UINT32)c, (UINT32)(next.size() - c), !appended, false, now, 0});
    }
    std::vector<LiveChunk> split;
    for (const LiveChunk& chunk : out) {
        const size_t end = chunk.start + chunk.length;
        if (end <= stable) {
            LiveChunk s = chunk;
            if (!s.stable) {
                s.stable = true;
                s.stableAt = now;
            }
            split.push_back(s);
        } else if (chunk.start >= stable) {
            LiveChunk u = chunk;
            u.stable = false;
            split.push_back(u);
        } else {
            LiveChunk s = chunk;
            s.length = (UINT32)(stable - chunk.start);
            if (!s.stable) {
                s.stable = true;
                s.stableAt = now;
            }
            split.push_back(s);
            // The rest keeps its look, without starting over.
            LiveChunk u = chunk;
            u.start = (UINT32)stable;
            u.length = (UINT32)(end - stable);
            u.stable = false;
            split.push_back(u);
        }
    }
    // The oldest neighbours with the same state merge (settled long ago).
    while (split.size() > 8) {
        size_t i = 0;
        while (i + 1 < split.size() && split[i].stable != split[i + 1].stable) {
            i++;
        }
        if (i + 1 >= split.size()) {
            break;
        }
        split[i].length += split[i + 1].length;
        split.erase(split.begin() + i + 1);
    }
    m_liveChunks = std::move(split);
}

// How far below their place the old lines are now (gliding up to 0).
float Overlay::Glide(ULONGLONG now) const {
    if (m_reducedMotion || m_glideFrom <= 0) {
        return 0;
    }
    const float k = std::min(1.0f, (now - m_glideStart) / kMorphMs);
    return m_glideFrom * (1 - EaseOutCubic(k));
}

void Overlay::OnPreview() {
    if (m_state.phase != Phase::Listening) {
        return;
    }
    Layout();
    StartFrames();
}

// The card's target size and its clickable parts, for the current state.
void Overlay::Layout() {
    m_hits.clear();
    m_chips.clear();
    CardSize target;
    switch (m_state.phase) {
        case Phase::Listening: {
            AcquireSRWLockShared(&g_overlayLock);
            const std::wstring text = g_previewText;
            const size_t stable = std::min(g_previewStable, text.size());
            ReleaseSRWLockShared(&g_overlayLock);
            UpdateLiveChunks(text, stable);
            m_previewText.Reset();
            m_previewH = 0;
            const bool chips = m_state.commandChips || m_state.aiChoice;
            target.w = text.empty() && !chips ? m_sizes.pill : m_sizes.live;
            if (!text.empty()) {
                m_previewText = MakeLayout(
                    text,
                    Format(m_textSize + 0.5f, false, DWRITE_FONT_WEIGHT_NORMAL, false, true),
                    target.w - 44, 2000);
                if (m_previewText) {
                    m_previewText->SetReadingDirection(ContentDirection(text));
                    m_previewText->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM,
                                                  kLiveLineH, kLiveLineH * 0.8f);
                    DWRITE_TEXT_METRICS metrics{};
                    m_previewText->GetMetrics(&metrics);
                    const UINT32 lines = std::max<UINT32>(1, metrics.lineCount);
                    // A line more: the old lines glide up a line (they keep
                    // moving if one more comes mid-glide). At the top of the
                    // screen, while the card still grows, they stay put.
                    if (m_liveLines && lines > m_liveLines &&
                        (!m_top || lines > (UINT32)kLiveLines)) {
                        const ULONGLONG now = GetTickCount64();
                        m_glideFrom = Glide(now) + (lines - m_liveLines) * kLiveLineH;
                        m_glideStart = now;
                    }
                    m_liveLines = lines;
                    m_previewTotalH = lines * kLiveLineH;
                    m_previewH = std::min<UINT32>(lines, kLiveLines) * kLiveLineH;
                }
            }
            // A Command by toggle: the styles that apply to the selection
            // without speaking.
            m_cmdH = 0;
            if (m_state.aiChoice && !m_state.commandChips) {
                // Um ditado: com IA (no estilo dele) ou sem IA, antes de o
                // texto ir para a IA. Tab alterna.
                m_chips.push_back({std::wstring(T(L"With AI", L"Com IA")) + L" · " +
                                       m_state.aiStyleName,
                                   L"", "ai"});
                m_chips.back().on = !m_state.noAi;
                m_chips.push_back({T(L"Without AI", L"Sem IA"), L"", "noai"});
                m_chips.back().on = m_state.noAi;
            } else if (chips) {
                const Config c = CurrentConfig();
                for (const StyleView& style : AllStyles(c)) {
                    m_chips.push_back({style.name, L"", "cmdstyle:" + style.id});
                }
                std::wstring code = Utf8ToWide(c.translateTo);
                CharUpperBuffW(code.data(), (DWORD)code.size());
                m_chips.push_back(
                    {std::wstring(T(L"Translate", L"Traduzir")) + L" · " + code, kIconGlobe,
                     "cmdtranslate"});
                m_chips.back().flag = c.translateTo;
            }
            if (chips) {
                IDWriteTextFormat* chipFont = Format(12);
                float x = 16;
                float y = 28;
                for (Chip& chip : m_chips) {
                    const float w = TextWidth(chip.label, chipFont) + 24 +
                                    (chip.icon.empty() ? 0 : 19) + (chip.flag.empty() ? 0 : 23);
                    if (x > 16 && x + w > target.w - 14) {
                        x = 16;
                        y += 34;
                    }
                    chip.rect = D2D1::RectF(x, y, x + w, y + 28);
                    x += w + 6;
                }
                m_cmdH = y + 28 + 4;
            }
            // From the top: the live text, the chips, the row (the other way
            // round at the top of the screen).
            float y = 0;
            if (m_top) {
                m_rowY = 0;
                y = kRowH;
                m_cmdTop = y - 4;
                y += m_cmdH ? m_cmdH - 4 : 0;
                m_previewTop = y + 4;
                y = m_previewH ? m_previewTop + m_previewH + 10 : y;
            } else {
                m_previewTop = 10;
                y = m_previewH ? 10 + m_previewH + 4 : 0;
                m_cmdTop = y;
                y += m_cmdH;
                m_rowY = y;
                y += kRowH;
            }
            target.h = y;
            target.radius = m_previewH || chips ? 22 : kRowH / 2 + 1;
            for (size_t i = 0; i < m_chips.size(); i++) {
                Chip& chip = m_chips[i];
                chip.rect.top += m_cmdTop;
                chip.rect.bottom += m_cmdTop;
                m_hits.push_back({chip.rect, Hit::Chip, (int)i});
            }
            const float rowY = m_rowY;
            const float xRight = target.w - 9;
            m_hits.push_back({D2D1::RectF(xRight - 30, rowY + 12, xRight, rowY + 42),
                              Hit::Cancel});
            m_hits.push_back({D2D1::RectF(xRight - 30 - 12 - 34, rowY + 10,
                                          xRight - 30 - 12, rowY + 44),
                              Hit::Stop});
            break;
        }
        case Phase::Transcribing:
        case Phase::Refining:
        {
            WCHAR label[160];
            swprintf_s(label,
                       m_state.phase == Phase::Transcribing ? T(L"Transcribing with %s…",
                                                                L"Transcrevendo com %s…")
                       : m_state.command ? T(L"Applying with %s…", L"Aplicando com %s…")
                                         : T(L"Rewriting with %s…", L"Reescrevendo com %s…"),
                       m_state.provider.empty() ? L"IA" : m_state.provider.c_str());
            m_processingLabel = label;
        }
            // The label and cancel (Esc is the other apps' while processing).
            target.w = kPadLeft + kWaveW + 12 +
                       TextWidth(m_processingLabel,
                                 Format(13, false, DWRITE_FONT_WEIGHT_MEDIUM)) +
                       12 + 30 + 9;
            target.h = kRowH;
            target.radius = kRowH / 2 + 1;
            m_hits.push_back({D2D1::RectF(target.w - 9 - 30, 12, target.w - 9, 42), Hit::Cancel});
            break;
        case Phase::Done:
            LayoutDone();
            return;
        case Phase::Error:
            LayoutError();
            return;
        case Phase::Hidden:
            return;
    }
    if (target.w != m_to.w || target.h != m_to.h || target.radius != m_to.radius) {
        m_from = m_from.w ? m_from : target;
        m_to = target;
        m_morphStart = GetTickCount64();
    }
}

void Overlay::LayoutDone() {
    const DictationResult& r = m_state.result;
    const bool busy = !m_busyChip.empty();
    CardSize target{m_sizes.card, 0, 18};
    const float left = 16;
    const float right = target.w - 14;
    float y = 12;
    // Header: badge, title, what was applied, close.
    m_hits.push_back({D2D1::RectF(target.w - 8 - 30, y - 2, target.w - 8, y + 28),
                      Hit::Dismiss});
    y += 26 + 10;
    m_mainTextY = y;
    const std::wstring shown = ShownText();
    m_mainText = MakeLayout(shown,
                            Format(m_textSize, false, DWRITE_FONT_WEIGHT_NORMAL, false, true),
                            right - left, kTextLineH * kTextLines);
    m_mainTextH = kTextLineH;
    if (m_mainText) {
        m_mainText->SetReadingDirection(ContentDirection(shown));
        m_mainText->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, kTextLineH,
                                   kTextLineH * 0.78f);
        DWRITE_TEXT_METRICS metrics{};
        m_mainText->GetMetrics(&metrics);
        m_mainTextH = std::clamp<float>(metrics.lineCount, 1, kTextLines) * kTextLineH;
    }
    y += m_mainTextH + 10;
    std::wstring warning = m_state.actionError;
    if (warning.empty()) {
        for (const std::wstring& w : r.warnings) {
            warning += (warning.empty() ? L"" : L" · ") + w;
        }
    }
    m_warnText.Reset();
    m_warnH = 0;
    if (!warning.empty()) {
        m_warnY = y;
        m_warnText = MakeLayout(
            warning, Format(12, false, DWRITE_FONT_WEIGHT_NORMAL, false, true),
            right - left, 17 * 2);
        if (m_warnText) {
            DWRITE_TEXT_METRICS metrics{};
            m_warnText->GetMetrics(&metrics);
            m_warnH = std::min(metrics.height, 34.0f);
        }
        y += m_warnH + 8;
    }
    // Chips: the styles, translate, original; or the translation picker.
    if (m_picker) {
        m_chips.push_back({T(L"Back", L"Voltar"), kIconBack, "back"});
        if (!r.target.empty()) {
            m_chips.push_back({T(L"No translation", L"Sem tradução"), L"",
                               "notranslate"});
        }
        // Every language (FlowVoice's: a dense grid, the card grows).
        for (const char* code : kTranslateTargets) {
            m_chips.push_back({LanguageName(code), L"", std::string("lang:") + code,
                               r.target == code && !m_showOriginal});
            m_chips.back().flag = code;
        }
    } else {
        if (r.command) {
            // The spoken instruction again, on the same selection.
            m_chips.push_back({T(L"Another version", L"Outra versão"), kIconRefresh,
                               "command", !m_showOriginal && r.styleId == "command"});
        }
        // (A Command's styles rewrite the text that was selected.)
        for (const StyleView& style : AllStyles(CurrentConfig())) {
            m_chips.push_back({style.name, L"", style.id,
                               !m_showOriginal && r.styleId == style.id});
        }
        std::wstring translate = T(L"Translate", L"Traduzir");
        if (!r.target.empty()) {
            std::wstring code = Utf8ToWide(r.target);
            CharUpperBuffW(code.data(), (DWORD)code.size());
            translate += L" · " + code;
        }
        m_chips.push_back({translate, kIconGlobe, "translate",
                           !r.target.empty() && !m_showOriginal});
        m_chips.back().flag = r.target;
        m_chips.push_back({T(L"Original", L"Original"), L"", "original",
                           m_showOriginal});
    }
    IDWriteTextFormat* chipFont = Format(12);
    float x = left;
    for (size_t i = 0; i < m_chips.size(); i++) {
        Chip& chip = m_chips[i];
        const float w = TextWidth(chip.label, chipFont) + 24 +
                        (chip.icon.empty() ? 0 : 19) + (chip.flag.empty() ? 0 : 23);
        if (x > left && x + w > right) {
            x = left;
            y += 28 + 6;
        }
        chip.rect = D2D1::RectF(x, y, x + w, y + 28);
        if (!busy) {
            m_hits.push_back({chip.rect, Hit::Chip, (int)i});
        }
        x += w + 6;
    }
    y += 28 + 10;
    // Actions: copy, and paste (nothing pasted yet) or replace (an older
    // version is in the app).
    m_actionsY = y;
    IDWriteTextFormat* buttonFont = Format(12.5f, false, DWRITE_FONT_WEIGHT_MEDIUM);
    float bx = right;
    m_pasteRect = {};
    const bool showPaste = !m_showOriginal && (!m_state.pasted || !m_state.pastedCurrent);
    m_pasteReplace = m_state.pasted && !m_state.pastedCurrent;
    if (showPaste) {
        const std::wstring label = m_pasteReplace ? T(L"Replace", L"Substituir")
                                                  : T(L"Paste", L"Colar");
        const float w = TextWidth(label, buttonFont) + 24 + 21;
        m_pasteRect = D2D1::RectF(bx - w, y, bx, y + 30);
        if (!busy) {
            m_hits.push_back({m_pasteRect, m_pasteReplace ? Hit::Replace : Hit::Paste});
        }
        bx -= w + 6;
    }
    const float copyW = TextWidth(T(L"Copied", L"Copiado"), buttonFont) + 24 + 21;
    m_copyRect = D2D1::RectF(bx - copyW, y, bx, y + 30);
    if (!busy) {
        m_hits.push_back({m_copyRect, Hit::Copy});
    }
    target.h = y + 30 + 14;
    if (target.w != m_to.w || target.h != m_to.h || target.radius != m_to.radius) {
        m_from = m_from.w ? m_from : target;
        m_to = target;
        m_morphStart = GetTickCount64();
    }
}

void Overlay::LayoutError() {
    CardSize target{m_sizes.error, 0, 18};
    const float left = 16;
    const float right = target.w - 14;
    float y = 12;
    m_hits.push_back({D2D1::RectF(target.w - 8 - 30, y - 2, target.w - 8, y + 28),
                      Hit::Dismiss});
    y += 26 + 10;
    m_mainTextY = y;
    m_mainText = MakeLayout(m_state.message,
                            Format(13.5f, false, DWRITE_FONT_WEIGHT_NORMAL, false, true),
                            right - left, 19.5f * 6);
    m_mainTextH = 19.5f;
    if (m_mainText) {
        m_mainText->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 19.5f,
                                   19.5f * 0.78f);
        DWRITE_TEXT_METRICS metrics{};
        m_mainText->GetMetrics(&metrics);
        m_mainTextH = std::clamp<float>(metrics.lineCount, 1, 6) * 19.5f;
    }
    y += m_mainTextH;
    m_keyRect = {};
    // The buttons, from the right: the providers (a key problem), then
    // trying the kept recording again.
    if (m_state.keyProblem || m_state.retryId) {
        y += 12;
        float bx = right;
        IDWriteTextFormat* font = Format(12.5f, false, DWRITE_FONT_WEIGHT_MEDIUM);
        if (m_state.keyProblem) {
            const float w = TextWidth(T(L"Providers…", L"Provedores…"), font) + 24 + 21;
            m_keyRect = D2D1::RectF(bx - w, y, bx, y + 30);
            m_hits.push_back({m_keyRect, Hit::OpenKey});
            bx -= w + 6;
        }
        if (m_state.retryId) {
            const float w = TextWidth(T(L"Try again", L"Tentar de novo"), font) + 24 + 21;
            m_hits.push_back({D2D1::RectF(bx - w, y, bx, y + 30), Hit::Retry});
        }
        y += 30;
    }
    target.h = y + 14;
    if (target.w != m_to.w || target.h != m_to.h || target.radius != m_to.radius) {
        m_from = m_from.w ? m_from : target;
        m_to = target;
        m_morphStart = GetTickCount64();
    }
}

void Overlay::StartFrames() {
    m_lastFrame = GetTickCount64();
    // ~60 frames per second while visible; nothing once hidden. (Started
    // once: setting it again would restart its wait.)
    if (!m_framesOn) {
        m_framesOn = SetTimer(m_hwnd, kFrameTimer, 15, nullptr) != 0;
    }
    Frame();
}

void Overlay::Frame() {
    const ULONGLONG now = GetTickCount64();
    const float showMs = m_reducedMotion ? 1.0f : 260.0f;
    const float hideMs = m_reducedMotion ? 1.0f : 190.0f;
    float appear;
    if (m_hiding) {
        const float k = std::min(1.0f, (now - m_appearStart) / hideMs);
        appear = 1 - k;
        if (k >= 1) {
            KillTimer(m_hwnd, kFrameTimer);
            m_framesOn = false;
            ShowWindow(m_hwnd, SW_HIDE);
            // Made again at the next appearance: a glass made too early
            // (Windows still starting) stays black otherwise.
            m_glass.Release();
            m_visible = false;
            m_hiding = false;
            m_hover = -1;
            m_mouseInCard = false;
            m_to = m_from = {};
            return;
        }
    } else {
        appear = std::min(1.0f, (now - m_appearStart) / showMs);
    }
    // Push-to-talk: the shortcut's key released stops the recording.
    if (m_state.phase == Phase::Listening && g_holdActive && g_holdVk &&
        !KeyDown((int)g_holdVk)) {
        g_holdActive = false;
        PostCtl({CtlKind::Stop});
    }
    // The card's countdown.
    if ((m_state.phase == Phase::Done || m_state.phase == Phase::Error) &&
        !m_hiding && !LifePaused()) {
        m_lifeLeft -= (float)(now - m_lastFrame);
        if (m_lifeLeft <= 0) {
            HideOverlay(m_state.seq);
        }
    }
    UpdateWave(now);
    // A card standing still isn't drawn again (a frame is the whole window):
    // only while it comes or goes, while a chip works, for 2 s after anything
    // happened to it (its fades and the "Copied" tick are shorter), and when
    // its countdown line got a step shorter.
    const bool still = (m_state.phase == Phase::Done || m_state.phase == Phase::Error) &&
                       !m_hiding && appear >= 1 && m_busyChip.empty() &&
                       now - m_lastEvent > 2000;
    const int lifeStep =
        m_lifeTotal > 0
            ? (int)(std::clamp(m_lifeLeft / m_lifeTotal, 0.0f, 1.0f) * (m_to.w - 32) / 3)
            : 0;
    if (!still || lifeStep != m_lifeStep) {
        m_lifeStep = lifeStep;
        Render(appear, now);
    }
    m_lastFrame = now;
}

void Overlay::UpdateWave(ULONGLONG now) {
    const float dt =
        std::min(4.0f, std::max(0.0f, (now - m_lastFrame) / 16.67f));
    if (m_state.phase == Phase::Listening) {
        const float raw = g_micLevel;
        // Auto gain: a noise floor that falls fast and rises very slowly,
        // and a decaying peak.
        if (m_floor < 0) {
            m_floor = raw * 0.7f;
        }
        m_floor += (raw - m_floor) * (raw < m_floor
                                          ? 1 - std::pow(0.75f, dt)
                                          : 1 - std::pow(0.9994f, dt));
        m_peak = raw > m_peak ? m_peak + (raw - m_peak) * 0.5f
                              : m_peak * std::pow(0.9982f, dt);
        const float span = std::max(0.2f, m_peak - m_floor);
        float n = std::clamp((raw - m_floor - 0.015f) / span, 0.0f, 1.0f);
        n = std::pow(n, 0.65f);
        // Snappy attack, smooth release.
        m_amp += (n - m_amp) * (n > m_amp ? 1 - std::pow(0.3f, dt)
                                          : 1 - std::pow(0.88f, dt));
        m_histPos = (m_histPos + 1) % kHistory;
        m_hist[m_histPos] = m_amp;
        const float t = (float)(now % 1000000);
        for (int i = 0; i < kBars; i++) {
            if (m_reducedMotion) {
                m_scales[i] = 0.1f + 0.9f * m_amp * m_envelope[i];
                continue;
            }
            const float v = m_hist[(m_histPos - m_lag[i] + kHistory) % kHistory];
            const float wobble =
                0.62f + 0.38f * std::sin(t / (150 + i * 19) + i * 2.3f) *
                            std::sin(t / (410 - i * 7) + i);
            m_scales[i] =
                0.1f + 0.9f * std::min(1.0f, v * m_envelope[i] *
                                                 (0.55f + wobble * 0.65f));
        }
    } else if (m_state.phase == Phase::Transcribing ||
               m_state.phase == Phase::Refining) {
        // The bars settle low, then a slow wave travels through them.
        constexpr float kLow = 0.16f;
        const float elapsed = (float)(now - m_processStart);
        for (int i = 0; i < kBars; i++) {
            if (m_reducedMotion) {
                m_scales[i] = 0.2f + 0.25f * m_envelope[i];
                continue;
            }
            if (elapsed < 320) {
                const float k = EaseOutCubic(elapsed / 320);
                m_scales[i] = m_processFrom[i] + (kLow - m_processFrom[i]) * k;
                continue;
            }
            const float high = 0.28f + 0.42f * m_envelope[i];
            // One sweep across all the bars per cycle.
            const float local = elapsed - 320 - i * 1500.0f / kBars;
            if (local < 0) {
                m_scales[i] = kLow;
                continue;
            }
            const float phase = std::fmod(local, 1500.0f) / 1500;
            m_scales[i] = kLow + (high - kLow) *
                                     (0.5f - 0.5f * std::cos(phase * 6.2831853f));
        }
    }
}

void Overlay::DrawText(const std::wstring& text,
                       IDWriteTextFormat* format,
                       D2D1_RECT_F rect,
                       D2D1_COLOR_F color) {
    if (!format || text.empty()) {
        return;
    }
    m_brush->SetColor(color);
    m_target->DrawText(text.c_str(), (UINT32)text.size(), format, rect, m_brush.Get(),
                       D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

void Overlay::DrawLayout(D2D1_POINT_2F origin, IDWriteTextLayout* layout) {
    m_target->DrawTextLayout(origin, layout, m_brush.Get());
}

void Overlay::DrawRoundIcon(D2D1_POINT_2F center,
                            float size,
                            PCWSTR icon,
                            D2D1_COLOR_F background,
                            D2D1_COLOR_F color) {
    if (background.a > 0) {
        m_brush->SetColor(background);
        m_target->FillEllipse(D2D1::Ellipse(center, size / 2, size / 2),
                              m_brush.Get());
    }
    DrawText(icon, Format(size * 0.5f, false, DWRITE_FONT_WEIGHT_NORMAL, true),
             D2D1::RectF(center.x - size / 2, center.y - size / 2,
                         center.x + size / 2, center.y + size / 2),
             color);
}

void Overlay::Render(float appear, ULONGLONG now) {
    if (!EnsureSurface()) {
        return;
    }
    const Palette& p = m_palette;
    const float scale = m_dpi / 96.0f;
    const float motion = m_reducedMotion ? 1 : EaseOutBack(appear);
    const float grow = 0.94f + 0.06f * motion;
    const float shift = (1 - motion) * 10 * (m_top ? -1 : 1);
    // The card's size now.
    const float morph =
        m_reducedMotion ? 1
                        : EaseOutCubic(std::min(1.0f, (now - m_morphStart) / kMorphMs));
    CardSize size{m_from.w + (m_to.w - m_from.w) * morph,
                  m_from.h + (m_to.h - m_from.h) * morph,
                  m_from.radius + (m_to.radius - m_from.radius) * morph};
    if (morph >= 1) {
        m_from = m_to;
    }
    const D2D1_RECT_F card = CardRect(size);
    const float originY = m_top ? card.top : card.bottom;
    bool glass = m_glassOn && EnsureGlassBrushes();
    // Windows' blur under the card's box as it is now (pixels). Without it
    // the card is drawn solid, not see-through without the blur.
    if (glass) {
        auto toPixels = [&](float x, float y) {
            return D2D1::Point2F(((x - kWindowW / 2) * grow + kWindowW / 2) * scale,
                                 ((y - originY) * grow + originY + shift) * scale);
        };
        const D2D1_POINT_2F a = toPixels(card.left, card.top);
        const D2D1_POINT_2F b = toPixels(card.right, card.bottom);
        glass = m_glass.Show(m_hwnd, m_position, m_size, D2D1::RectF(a.x, a.y, b.x, b.y),
                             size.radius * grow * scale, EaseOutCubic(appear));
    } else {
        m_glass.Hide();
    }
    m_target->BeginDraw();
    m_target->Clear(D2D1::ColorF(0, 0));
    m_target->SetTransform(
        D2D1::Matrix3x2F::Scale(grow, grow, D2D1::Point2F(kWindowW / 2, originY)) *
        D2D1::Matrix3x2F::Translation(0, shift) * D2D1::Matrix3x2F::Scale(scale, scale));
    // A soft shadow under the card (softer and wider with the glass's light
    // and shadow).
    const bool lit = glass && m_glassLight;
    const int layers = lit ? 10 : 8;
    for (int i = layers - 1; i >= 0; i--) {
        const float g = i * (lit ? 2.6f : 1.6f);
        m_brush->SetColor(Rgba(0x000000, (lit ? 0.06f : 0.055f) * (1 - (float)i / layers)));
        m_target->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(card.left - g, card.top - g + (lit ? 10 : 6),
                                          card.right + g, card.bottom + g + (lit ? 10 : 6)),
                              size.radius + g, size.radius + g),
            m_brush.Get());
    }
    const bool error = m_state.phase == Phase::Error && !m_state.hint;
    m_tint = error ? Mix(p.bg, p.danger, 0.08f) : p.bg;
    if (glass) {
        // Only a tint over the blur; denser on the cards with the most text.
        const bool card2 = m_state.phase == Phase::Done || m_state.phase == Phase::Error;
        m_tint.a = card2 ? (m_glassTranslucent ? 0.62f : 0.76f)
                         : (m_glassTranslucent ? 0.46f : 0.66f);
        if (error) {
            m_tint = Mix(m_tint, Rgba(0xFF5A4E, 0.5f), 0.14f);
        }
    }
    const D2D1_ROUNDED_RECT shape = D2D1::RoundedRect(card, size.radius, size.radius);
    const D2D1_ROUNDED_RECT edge = D2D1::RoundedRect(
        D2D1::RectF(card.left + 0.5f, card.top + 0.5f, card.right - 0.5f, card.bottom - 0.5f),
        size.radius - 0.5f, size.radius - 0.5f);
    m_brush->SetColor(m_tint);
    m_target->FillRoundedRectangle(shape, m_brush.Get());
    if (lit) {
        // A sheen over the top half and light along the bottom.
        m_sheen->SetStartPoint({0, card.top});
        m_sheen->SetEndPoint({0, card.bottom});
        m_target->FillRoundedRectangle(shape, m_sheen.Get());
        const float w = card.right - card.left;
        const float h = card.bottom - card.top;
        m_glow->SetCenter({(card.left + card.right) / 2, card.top + h * 1.15f});
        m_glow->SetRadiusX(w * 1.2f);
        m_glow->SetRadiusY(h * 0.6f);
        m_target->FillRoundedRectangle(shape, m_glow.Get());
    }
    if (glass && !error) {
        // A bright edge, lighter at the top, like light caught by the glass.
        m_rim->SetStartPoint({0, card.top});
        m_rim->SetEndPoint({0, card.bottom});
        m_target->DrawRoundedRectangle(edge, m_rim.Get(), 1);
    } else {
        m_brush->SetColor(error ? Rgba(0xFF5A4E, 0.42f) : p.line);
        m_target->DrawRoundedRectangle(edge, m_brush.Get(), 1);
    }
    // The contents, at the final layout, clipped to the card, fading in
    // once the card has its size.
    const float content = m_reducedMotion
                              ? 1
                              : std::clamp((now - m_contentStart - 90) / 220.0f, 0.0f, 1.0f);
    m_target->PushAxisAlignedClip(card, D2D1_ANTIALIAS_MODE_ALIASED);
    const D2D1_RECT_F final = CardRect(m_to);
    m_target->SetTransform(
        D2D1::Matrix3x2F::Translation(final.left, final.top) *
        D2D1::Matrix3x2F::Scale(grow, grow, D2D1::Point2F(kWindowW / 2, originY)) *
        D2D1::Matrix3x2F::Translation(0, shift) * D2D1::Matrix3x2F::Scale(scale, scale));
    // (A null layer: Direct2D manages it, nothing created per frame.)
    const bool fade = content < 1;
    if (fade) {
        m_target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                  D2D1::IdentityMatrix(), content),
                            nullptr);
    }
    switch (m_state.phase) {
        case Phase::Listening:
            DrawListening(now);
            break;
        case Phase::Transcribing:
        case Phase::Refining:
            DrawProcessing();
            break;
        case Phase::Done:
            DrawDone();
            break;
        case Phase::Error:
            DrawError();
            break;
        case Phase::Hidden:
            break;
    }
    if (fade) {
        m_target->PopLayer();
    }
    m_target->PopAxisAlignedClip();
    if (m_target->EndDraw() == D2DERR_RECREATE_TARGET) {
        // Only the Direct2D side goes: the text layouts and formats are
        // DirectWrite's, and the card keeps its text.
        ResetBrushes();
        m_target.Reset();
        m_lastEvent = GetTickCount64();
        return;
    }
    BLENDFUNCTION blend{AC_SRC_OVER, 0,
                        (BYTE)std::lround(255 * EaseOutCubic(appear)),
                        AC_SRC_ALPHA};
    POINT source{0, 0};
    UpdateLayeredWindow(m_hwnd, nullptr, &m_position, &m_size, m_dc, &source, 0,
                        &blend, ULW_ALPHA);
    if (!IsWindowVisible(m_hwnd)) {
        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

void Overlay::DrawListening(ULONGLONG now) {
    const Palette& p = m_palette;
    const float w = m_to.w;
    const float rowY = m_rowY;
    const float middle = rowY + kRowH / 2;
    m_brush->SetColor(p.wave);
    for (int i = 0; i < kBars; i++) {
        const float h = std::max(2.0f, kBarMaxH * m_scales[i]);
        const float x = kPadLeft + i * (kBarW + kBarGap);
        m_target->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(x, middle - h / 2, x + kBarW, middle + h / 2),
                              1.5f, 1.5f),
            m_brush.Get());
    }
    const float metaLeft = kPadLeft + kWaveW + 12;
    const float timeRight = w - 9 - 30 - 12 - 34 - 12;
    std::wstring mode = m_state.command       ? T(L"COMMAND", L"COMANDO")
                        : m_state.translating ? T(L"TRANSLATE", L"TRADUZIR")
                                              : T(L"DICTATION", L"DITADO");
    if (m_state.translating) {
        std::wstring code = Utf8ToWide(m_state.target);
        CharUpperBuffW(code.data(), (DWORD)code.size());
        mode += L" → " + code;
    }
    DrawText(mode, Format(10, true),
             D2D1::RectF(metaLeft, middle - 17, timeRight - 40, middle - 1), p.text2);
    if (m_state.translating && !m_state.target.empty()) {
        // The target's flag after "TRANSLATE → EN", as on the result card.
        const float fx = metaLeft + TextWidth(mode, Format(10, true)) + 6;
        const D2D1_RECT_F flag = D2D1::RectF(fx, middle - 14, fx + 15, middle - 4);
        m_flags.Draw(m_target.Get(), m_brush.Get(), Format(7, true, DWRITE_FONT_WEIGHT_BOLD),
                     m_state.target, flag, p.text);
    }
    IDWriteTextFormat* styleFont = Format(12.5f, false, DWRITE_FONT_WEIGHT_MEDIUM);
    // A Command shows its selection (or that it's being read) instead.
    const std::wstring& styleLine = m_state.command ? m_state.selection : m_state.styleName;
    const float styleW = std::min(TextWidth(styleLine, styleFont), timeRight - 44 - metaLeft);
    DrawText(styleLine, styleFont,
             D2D1::RectF(metaLeft, middle - 1, metaLeft + styleW, middle + 17),
             m_state.command && !m_state.commandChips ? p.text2 : p.text);
    if (!m_state.appName.empty()) {
        DrawText(L"· " + m_state.appName, Format(12.5f),
                 D2D1::RectF(metaLeft + styleW + 5, middle - 1, timeRight - 40,
                             middle + 17),
                 p.text2);
    }
    const ULONGLONG seconds = (now - m_state.listenStart) / 1000;
    WCHAR time[16];
    swprintf_s(time, L"%u:%02u", (unsigned)(seconds / 60), (unsigned)(seconds % 60));
    IDWriteTextFormat* mono = Format(12, true);
    if (mono) {
        mono->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
        DrawText(time, mono, D2D1::RectF(timeRight - 44, middle - 9, timeRight, middle + 9),
                 p.text2);
        mono->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    }
    // Stop and cancel.
    for (size_t i = 0; i < m_hits.size(); i++) {
        const HitBox& h = m_hits[i];
        const bool hover = m_hover == (int)i;
        const D2D1_POINT_2F center{(h.rect.left + h.rect.right) / 2,
                                   (h.rect.top + h.rect.bottom) / 2};
        const float size = h.rect.right - h.rect.left;
        if (h.hit == Hit::Stop) {
            DrawRoundIcon(center, size, kIconStop, hover ? p.accent : p.hover,
                          hover ? p.onAccent : p.text);
        } else if (h.hit == Hit::Cancel) {
            DrawRoundIcon(center, size, kIconClose,
                          hover ? p.hover : D2D1::ColorF(0, 0),
                          hover ? p.text : p.text2);
        }
    }
    // A Command's styles, or a dictation's "with AI / without AI".
    if (m_cmdH > 0) {
        const bool aiChips = m_state.aiChoice && !m_state.commandChips;
        DrawText(aiChips ? T(L"Before sending: with or without AI? (Tab switches)",
                             L"Antes de enviar: com IA ou sem IA? (Tab alterna)")
                         : T(L"Or apply a style directly:", L"Ou aplique um estilo direto:"),
                 Format(11.5f), D2D1::RectF(16, m_cmdTop + 6, w - 16, m_cmdTop + 24), p.text2);
        for (size_t i = 0; i < m_chips.size(); i++) {
            DrawChip(m_chips[i], (int)i);
        }
    }
    // The live text, above the row (below it at the top of the screen): the
    // last lines, older ones fading away at the top.
    if (m_previewText && m_previewH > 0) {
        const float areaTop = m_previewTop;
        const D2D1_RECT_F area = D2D1::RectF(22, areaTop, w - 22, areaTop + m_previewH);
        // Each piece's opacity now: fading in (from 0, or from 30% for a
        // rewrite), 70% while it may change, back to full in 0.7 s once
        // confirmed.
        while (m_chunkBrushes.size() < m_liveChunks.size()) {
            ComPtr<ID2D1SolidColorBrush> brush;
            if (FAILED(m_target->CreateSolidColorBrush(p.text, brush.GetAddressOf()))) {
                break;
            }
            m_chunkBrushes.push_back(brush);
        }
        for (size_t i = 0; i < m_liveChunks.size() && i < m_chunkBrushes.size(); i++) {
            const LiveChunk& chunk = m_liveChunks[i];
            float alpha = 1;
            if (chunk.born && !m_reducedMotion) {
                const float duration = chunk.rewrite ? 650.0f : 380.0f;
                const float from = chunk.rewrite ? 0.3f : 0.0f;
                const float k = std::min(1.0f, (now - chunk.born) / duration);
                alpha = from + (1 - from) * EaseOutCubic(k);
            }
            if (!chunk.stable) {
                alpha *= 0.7f;
            } else if (chunk.stableAt && !m_reducedMotion) {
                alpha *= 0.7f + 0.3f * std::min(1.0f, (now - chunk.stableAt) / 700.0f);
            }
            D2D1_COLOR_F color = p.text;
            color.a *= alpha;
            m_chunkBrushes[i]->SetColor(color);
            m_previewText->SetDrawingEffect(m_chunkBrushes[i].Get(),
                                            {chunk.start, chunk.length});
        }
        // Older lines fade away at the top: the text itself fades (an
        // opacity mask), so nothing is painted over the card or the glass.
        const bool fadeTop = m_previewTotalH > m_previewH && EnsureFadeMask();
        if (fadeTop) {
            m_fadeMask->SetStartPoint({0, area.top});
            m_fadeMask->SetEndPoint({0, area.top + 20});
            m_target->PushLayer(D2D1::LayerParameters(area, nullptr,
                                                      D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                      D2D1::IdentityMatrix(), 1,
                                                      m_fadeMask.Get()),
                                nullptr);
        } else {
            m_target->PushAxisAlignedClip(area, D2D1_ANTIALIAS_MODE_ALIASED);
        }
        m_brush->SetColor(p.text);
        DrawLayout(D2D1::Point2F(22, areaTop + m_previewH - m_previewTotalH + Glide(now)),
                   m_previewText.Get());
        if (fadeTop) {
            m_target->PopLayer();
        } else {
            m_target->PopAxisAlignedClip();
        }
    }
}

void Overlay::DrawProcessing() {
    const Palette& p = m_palette;
    const float middle = kRowH / 2;
    m_brush->SetColor(p.accentLine);
    for (int i = 0; i < kBars; i++) {
        const float h = std::max(2.0f, kBarMaxH * m_scales[i]);
        const float x = kPadLeft + i * (kBarW + kBarGap);
        m_target->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(x, middle - h / 2, x + kBarW, middle + h / 2),
                              1.5f, 1.5f),
            m_brush.Get());
    }
    DrawText(m_processingLabel, Format(13, false, DWRITE_FONT_WEIGHT_MEDIUM),
             D2D1::RectF(kPadLeft + kWaveW + 12, middle - 10, m_to.w - 9 - 30 - 6, middle + 10),
             p.text);
    for (size_t i = 0; i < m_hits.size(); i++) {
        const HitBox& h = m_hits[i];
        const bool hover = m_hover == (int)i;
        DrawRoundIcon({(h.rect.left + h.rect.right) / 2, (h.rect.top + h.rect.bottom) / 2},
                      h.rect.right - h.rect.left, kIconClose,
                      hover ? p.hover : D2D1::ColorF(0, 0), hover ? p.text : p.text2);
    }
}

void Overlay::DrawButton(const D2D1_RECT_F& rect,
                         PCWSTR icon,
                         const std::wstring& label,
                         bool primary,
                         bool hover) {
    const Palette& p = m_palette;
    const D2D1_ROUNDED_RECT shape = D2D1::RoundedRect(rect, 9, 9);
    const bool busy = !m_busyChip.empty();
    if (primary) {
        m_brush->SetColor(hover ? Mix(p.accent, Rgba(0xFFFFFF), 0.18f) : p.accent);
        m_target->FillRoundedRectangle(shape, m_brush.Get());
    } else {
        if (hover) {
            m_brush->SetColor(p.hover);
            m_target->FillRoundedRectangle(shape, m_brush.Get());
        }
        m_brush->SetColor(p.line);
        m_target->DrawRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                          rect.right - 0.5f, rect.bottom - 0.5f),
                              8.5f, 8.5f),
            m_brush.Get(), 1);
    }
    D2D1_COLOR_F color = primary ? p.onAccent : p.text;
    if (busy) {
        color.a *= 0.4f;
    }
    DrawText(icon, Format(15, false, DWRITE_FONT_WEIGHT_NORMAL, true),
             D2D1::RectF(rect.left + 10, rect.top, rect.left + 27, rect.bottom), color);
    DrawText(label,
             Format(12.5f, false,
                    primary ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_MEDIUM),
             D2D1::RectF(rect.left + 31, rect.top, rect.right - 8, rect.bottom), color);
}

void Overlay::DrawChip(const Chip& chip, int index) {
    const Palette& p = m_palette;
    const bool busy = !m_busyChip.empty();
    const bool loading = busy && m_busyChip == chip.id;
    bool hover = false;
    for (size_t i = 0; i < m_hits.size(); i++) {
        if (m_hits[i].hit == Hit::Chip && m_hits[i].chip == index &&
            m_hover == (int)i) {
            hover = true;
        }
    }
    const D2D1_RECT_F& r = chip.rect;
    const D2D1_ROUNDED_RECT shape = D2D1::RoundedRect(r, 14, 14);
    // The chips come in one after the other, rising a little (FlowVoice's).
    const float in = m_reducedMotion
                         ? 1
                         : std::clamp((GetTickCount64() - (float)m_chipsStart - index * 28.0f) /
                                          240.0f,
                                      0.0f, 1.0f);
    D2D1_MATRIX_3X2_F old;
    m_target->GetTransform(&old);
    if (in < 1) {
        m_target->SetTransform(D2D1::Matrix3x2F::Translation(0, (1 - EaseOutCubic(in)) * 6) *
                               old);
        m_target->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                  D2D1::IdentityMatrix(), EaseOutCubic(in)),
                            nullptr);
    }
    if (chip.on || hover) {
        m_brush->SetColor(chip.on ? p.accentSoft : p.hover);
        m_target->FillRoundedRectangle(shape, m_brush.Get());
    }
    m_brush->SetColor(chip.on || loading ? p.accentLine : p.line);
    m_target->DrawRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                                      r.bottom - 0.5f),
                          13.5f, 13.5f),
        m_brush.Get(), 1);
    D2D1_COLOR_F color = chip.on || hover || loading ? p.text : p.text2;
    if (busy && !loading) {
        color.a *= 0.45f;
    }
    float x = r.left + 12;
    if (!chip.icon.empty()) {
        DrawText(chip.icon, Format(13, false, DWRITE_FONT_WEIGHT_NORMAL, true),
                 D2D1::RectF(x - 2, r.top, x + 15, r.bottom), color);
        x += 19;
    }
    if (!chip.flag.empty()) {
        const float middle = (r.top + r.bottom) / 2;
        const D2D1_RECT_F flag = D2D1::RectF(x, middle - 6, x + 18, middle + 6);
        m_flags.Draw(m_target.Get(), m_brush.Get(), Format(7, true, DWRITE_FONT_WEIGHT_BOLD),
                     chip.flag, flag, color);
        x += 23;
    }
    DrawText(chip.label, Format(12), D2D1::RectF(x, r.top, r.right - 8, r.bottom),
             color);
    if (loading) {
        // A light running along the chip's bottom while it's applied.
        const float k = (float)(GetTickCount64() % 1100) / 1100;
        const float width = (r.right - r.left) * 0.5f;
        const float sx = r.left - width + (r.right - r.left + width) * k;
        m_target->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_ALIASED);
        m_brush->SetColor(p.accentLine);
        m_target->FillRectangle(D2D1::RectF(sx, r.bottom - 2, sx + width, r.bottom),
                                m_brush.Get());
        m_target->PopAxisAlignedClip();
    }
    if (in < 1) {
        m_target->PopLayer();
        m_target->SetTransform(old);
    }
}

void Overlay::DrawLife(float total) {
    if (total <= 0) {
        return;
    }
    const float k = std::clamp(m_lifeLeft / total, 0.0f, 1.0f);
    const float full = m_to.w - 32;
    const float center = m_to.w / 2;
    D2D1_COLOR_F color = m_state.phase == Phase::Error && !m_state.hint
                             ? m_palette.danger
                             : m_palette.accentLine;
    color.a *= LifePaused() ? 0.25f : 0.75f;
    m_brush->SetColor(color);
    m_target->FillRectangle(D2D1::RectF(center - full * k / 2, m_to.h - 2,
                                        center + full * k / 2, m_to.h),
                            m_brush.Get());
}

void Overlay::DrawDone() {
    const Palette& p = m_palette;
    const DictationResult& r = m_state.result;
    const bool busy = !m_busyChip.empty();
    const float left = 16;
    const float headerMiddle = 12 + 13;
    // Badge, title, what was applied, close.
    DrawRoundIcon({left + 10, headerMiddle}, 20, kIconCheck, p.ok, p.onOk);
    const std::wstring title = !m_state.pasted ? T(L"Copied", L"Copiado")
                               : m_state.pastedCurrent
                                   ? T(L"Pasted", L"Colado")
                                   : T(L"Pasted (previous version)",
                                       L"Colado (versão anterior)");
    IDWriteTextFormat* titleFont = Format(13, false, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    const float titleW = TextWidth(title, titleFont);
    DrawText(title, titleFont,
             D2D1::RectF(left + 28, headerMiddle - 10, left + 28 + titleW, headerMiddle + 10),
             p.text);
    std::wstring meta;
    if (busy) {
        meta = T(L"Rewriting…", L"Reescrevendo…");
    } else if (m_showOriginal) {
        meta = r.command ? T(L"Selected text", L"Texto selecionado")
                         : T(L"Showing the original", L"Mostrando o original");
    } else if (!r.target.empty()) {
        meta = Printf(T(L"Translated to %s", L"Traduzido para %s"),
                      LanguageName(r.target).c_str());
    } else {
        meta = StyleLabel(CurrentConfig(), r.styleId);
    }
    if (!r.appName.empty() && !busy) {
        meta += L" · " + r.appName;
    }
    if (!r.provider.empty() && !m_showOriginal && !busy) {
        meta += L" · " + r.provider;
    }
    DrawText(meta, Format(12),
             D2D1::RectF(left + 28 + titleW + 8, headerMiddle - 9, m_to.w - 44,
                         headerMiddle + 9),
             busy ? p.text : p.text2);
    // The text (dimmed while a chip is applied).
    if (m_mainText) {
        D2D1_COLOR_F color = m_showOriginal ? p.text2 : p.text;
        if (busy) {
            color.a *= 0.5f;
        }
        if (!m_reducedMotion) {
            color.a *= 0.25f + 0.75f * EaseOutCubic(std::clamp(
                                           (GetTickCount64() - m_textStart) / 260.0f, 0.0f, 1.0f));
        }
        m_brush->SetColor(color);
        DrawLayout(D2D1::Point2F(left, m_mainTextY), m_mainText.Get());
    }
    if (m_warnText) {
        m_brush->SetColor(m_state.actionError.empty() ? p.warn : p.dangerText);
        DrawLayout(D2D1::Point2F(left, m_warnY), m_warnText.Get());
    }
    for (size_t i = 0; i < m_chips.size(); i++) {
        DrawChip(m_chips[i], (int)i);
    }
    // "esc", copy, paste/replace, close.
    const float actionsMiddle = m_actionsY + 15;
    IDWriteTextFormat* escFont = Format(10, true);
    const float escW = TextWidth(L"esc", escFont) + 10;
    m_brush->SetColor(p.line);
    m_target->DrawRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(left + 0.5f, actionsMiddle - 8.5f,
                                      left + escW, actionsMiddle + 8.5f),
                          4, 4),
        m_brush.Get(), 1);
    D2D1_COLOR_F escColor = p.text2;
    escColor.a *= 0.7f;
    DrawText(L"esc", escFont,
             D2D1::RectF(left + 5, actionsMiddle - 8, left + escW, actionsMiddle + 8),
             escColor);
    for (size_t i = 0; i < m_hits.size(); i++) {
        const HitBox& h = m_hits[i];
        const bool hover = m_hover == (int)i;
        if (h.hit == Hit::Dismiss) {
            DrawRoundIcon({(h.rect.left + h.rect.right) / 2,
                           (h.rect.top + h.rect.bottom) / 2},
                          30, kIconClose, hover ? p.hover : D2D1::ColorF(0, 0),
                          hover ? p.text : p.text2);
        }
    }
    auto hovered = [&](Hit hit) {
        return m_hover >= 0 && m_hover < (int)m_hits.size() &&
               m_hits[m_hover].hit == hit;
    };
    const bool copied = m_copiedAt && GetTickCount64() - m_copiedAt < 1500;
    DrawButton(m_copyRect, copied ? kIconCheck : kIconCopy,
               copied ? T(L"Copied", L"Copiado") : T(L"Copy", L"Copiar"), false,
               hovered(Hit::Copy));
    if (m_pasteRect.right > m_pasteRect.left) {
        DrawButton(m_pasteRect, m_pasteReplace ? kIconReplace : kIconPaste,
                   m_pasteReplace ? T(L"Replace", L"Substituir") : T(L"Paste", L"Colar"),
                   true, hovered(m_pasteReplace ? Hit::Replace : Hit::Paste));
    }
    DrawLife(m_lifeTotal);
}

void Overlay::DrawError() {
    const Palette& p = m_palette;
    const float left = 16;
    const float headerMiddle = 12 + 13;
    if (m_state.hint) {
        DrawRoundIcon({left + 10, headerMiddle}, 20, kIconInfo, p.text, p.bg);
    } else {
        DrawRoundIcon({left + 10, headerMiddle}, 20, kIconAlert, p.danger,
                      Rgba(0xFFFFFF));
    }
    DrawText(m_state.hint ? T(L"Notice", L"Aviso") : T(L"Error", L"Erro"),
             Format(13, false, DWRITE_FONT_WEIGHT_SEMI_BOLD),
             D2D1::RectF(left + 28, headerMiddle - 10, m_to.w - 44, headerMiddle + 10),
             p.text);
    if (m_mainText) {
        m_brush->SetColor(p.text);
        DrawLayout(D2D1::Point2F(left, m_mainTextY), m_mainText.Get());
    }
    for (size_t i = 0; i < m_hits.size(); i++) {
        const HitBox& h = m_hits[i];
        const bool hover = m_hover == (int)i;
        if (h.hit == Hit::Dismiss) {
            DrawRoundIcon({(h.rect.left + h.rect.right) / 2,
                           (h.rect.top + h.rect.bottom) / 2},
                          30, kIconClose, hover ? p.hover : D2D1::ColorF(0, 0),
                          hover ? p.text : p.text2);
        } else if (h.hit == Hit::OpenKey) {
            DrawButton(h.rect, kIconKey, T(L"Providers…", L"Provedores…"),
                       true, hover);
        } else if (h.hit == Hit::Retry) {
            // (Second to the providers when a key is the problem.)
            DrawButton(h.rect, kIconRefresh, T(L"Try again", L"Tentar de novo"),
                       !m_state.keyProblem, hover);
        }
    }
    DrawLife(m_lifeTotal);
}

int Overlay::HitAt(POINT client) const {
    const float scale = m_dpi / 96.0f;
    const D2D1_RECT_F card = CardRect(m_to);
    const float x = client.x / scale - card.left;
    const float y = client.y / scale - card.top;
    for (size_t i = 0; i < m_hits.size(); i++) {
        const D2D1_RECT_F& r = m_hits[i].rect;
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) {
            return (int)i;
        }
    }
    return -1;
}

void Overlay::OnMouseMove(POINT client) {
    if (!m_tracking) {
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, m_hwnd, 0};
        m_tracking = TrackMouseEvent(&track);
    }
    const float scale = m_dpi / 96.0f;
    const D2D1_RECT_F card = CardRect(m_to);
    const float x = client.x / scale;
    const float y = client.y / scale;
    m_mouseInCard = x >= card.left && x < card.right && y >= card.top && y < card.bottom;
    const int hover = HitAt(client);
    if (hover != m_hover) {
        m_hover = hover;
        StartFrames();
    }
}

void Overlay::OnClick(POINT client) {
    const int index = HitAt(client);
    if (index < 0) {
        return;
    }
    const HitBox hit = m_hits[index];
    const DictationResult& r = m_state.result;
    switch (hit.hit) {
        case Hit::Stop:
            PostCtl({CtlKind::Stop});
            break;
        case Hit::Cancel:
            PostCtl({CtlKind::Escape});
            break;
        case Hit::Dismiss:
            HideOverlay(m_state.seq);
            break;
        case Hit::Copy:
            if (SetClipboardText(ShownText(), false)) {
                m_copiedAt = GetTickCount64();
            }
            break;
        case Hit::Paste:
        case Hit::Replace:
            m_busyChip = "paste";
            StartCardJob(JobKind::Paste, r.id, "", hit.hit == Hit::Replace);
            break;
        case Hit::OpenKey:
            HideOverlay(m_state.seq);
            OpenKeyWindowNow();
            return;
        case Hit::Retry: {
            Ctl ctl{CtlKind::Retry};
            ctl.id = m_state.retryId;
            PostCtl(std::move(ctl));
            return;
        }
        case Hit::Chip: {
            const Chip chip = m_chips[hit.chip];
            if (m_state.phase == Phase::Listening) {
                // A Command's style (or translation) on the selection, no
                // instruction.
                const Config c = CurrentConfig();
                if (chip.id == "ai" || chip.id == "noai") {
                    PostCtl({CtlKind::ChooseAi, Mode::Dictate, chip.id});
                } else if (chip.id == "cmdtranslate") {
                    PostCtl({CtlKind::CommandStyle, Mode::Command, c.style, c.translateTo});
                } else if (chip.id.starts_with("cmdstyle:")) {
                    PostCtl({CtlKind::CommandStyle, Mode::Command, chip.id.substr(9), ""});
                }
                break;
            }
            if (chip.id == "translate") {
                m_picker = true;
                m_chipsStart = GetTickCount64();
            } else if (chip.id == "back") {
                m_picker = false;
                m_chipsStart = GetTickCount64();
            } else if (chip.id == "original") {
                m_showOriginal = !m_showOriginal;
                m_textStart = GetTickCount64();
            } else if (!(chip.on && !m_picker)) {
                m_busyChip = chip.id;
                m_showOriginal = false;
                m_picker = false;
                StartCardJob(JobKind::Restyle, r.id, chip.id, false);
            }
            break;
        }
        case Hit::None:
            break;
    }
    m_hover = -1;
    Layout();
    OnMouseMove(client);
    StartFrames();
}

LRESULT Overlay::Handle(UINT msg, WPARAM wp, LPARAM lp) {
    // (Anything but the frames themselves may change what the card shows.)
    if (msg != WM_TIMER && msg != WM_PAINT) {
        m_lastEvent = GetTickCount64();
    }
    switch (msg) {
        case WM_CREATE: {
            BOOL animation = TRUE;
            SystemParametersInfo(SPI_GETCLIENTAREAANIMATION, 0, &animation, 0);
            m_reducedMotion = !animation;
            return 0;
        }
        case WM_HOTKEY:
            if (wp == kHotkeyEscape) {
                PostCtl({CtlKind::Escape});
            } else if (wp == kHotkeyPasteLast) {
                PostCtl({CtlKind::PasteLast});
            } else if (wp == kHotkeyAiToggle || wp == kHotkeyAiToggleHeld) {
                PostCtl({CtlKind::ChooseAi, Mode::Dictate, "toggle"});
            } else {
                for (const Shortcut& shortcut : m_shortcuts) {
                    if ((int)wp != shortcut.id) {
                        continue;
                    }
                    const Mode mode = wp == kHotkeyTranslate ? Mode::Translate
                                      : wp == kHotkeyCommand ? Mode::Command
                                                             : Mode::Dictate;
                    if (m_holdMode) {
                        g_holdVk = shortcut.vk;
                        PostCtl({CtlKind::Hold, mode});
                    } else {
                        PostCtl({CtlKind::Toggle, mode});
                    }
                }
            }
            return 0;
        case WM_TIMER:
            if (wp == kFrameTimer) {
                // A recording left running stops by itself at the limit, and
                // is transcribed.
                if (m_state.phase == Phase::Listening && m_autoStopped != m_state.listenStart &&
                    GetTickCount64() - m_state.listenStart >= kMaxRecordingSeconds * 1000ull) {
                    m_autoStopped = m_state.listenStart;
                    Log(L"Recording stopped at the %d-minute limit", kMaxRecordingSeconds / 60);
                    PostCtl({CtlKind::Stop});
                }
                Frame();
            }
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            OnMouseMove({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            return 0;
        case WM_MOUSELEAVE:
            m_tracking = false;
            m_mouseInCard = false;
            if (m_hover != -1) {
                m_hover = -1;
                StartFrames();
            }
            return 0;
        case WM_LBUTTONUP:
            OnClick({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            return 0;
        case WM_SETCURSOR:
            SetCursor(LoadCursor(nullptr, m_hover >= 0 ? IDC_HAND : IDC_ARROW));
            return TRUE;
        case WM_APP_OVERLAY:
            OnState();
            return 0;
        case WM_APP_PREVIEW:
            OnPreview();
            return 0;
        case WM_APP_RELOAD:
            RegisterHotkeys();
            if (m_visible && !m_hiding) {
                Place();
                LoadPalette();
                Layout();
                StartFrames();
            }
            return 0;
        case WM_APP_HOTKEYS_OFF:
            // The settings window records a new shortcut.
            UnregisterHotkeys();
            return 0;
        case WM_APP_QUIT:
            DestroyWindow(m_hwnd);
            return 0;
        case WM_DPICHANGED:
            // The size comes from the chosen monitor's scale (Place), not
            // from Windows' suggestion.
            return 0;
        case WM_DISPLAYCHANGE:
            if (m_visible && !m_hiding) {
                Place();
                StartFrames();
            }
            return 0;
        case WM_SETTINGCHANGE:
            if (wp == SPI_SETWORKAREA && m_visible && !m_hiding) {
                Place();
                StartFrames();
            } else if (wp == SPI_SETCLIENTAREAANIMATION) {
                BOOL animation = TRUE;
                SystemParametersInfo(SPI_GETCLIENTAREAANIMATION, 0, &animation, 0);
                m_reducedMotion = !animation;
            } else if (lp && wcscmp((PCWSTR)lp, L"ImmersiveColorSet") == 0 &&
                       m_visible) {
                LoadPalette();
                Layout();
                StartFrames();
            }
            return 0;
        case WM_CLOSE:
            // Only the mod destroys it.
            return 0;
        case WM_DESTROY:
            KillTimer(m_hwnd, kFrameTimer);
            m_framesOn = false;
            SetEscapeHotkey(false);
            SetAiHotkey(false);
            UnregisterHotkeys();
            // (A blip still playing reads the mod's memory.)
            PlaySound(nullptr, nullptr, 0);
            g_overlayWnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(m_hwnd, msg, wp, lp);
}

