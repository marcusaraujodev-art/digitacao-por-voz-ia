// 11_microfone.h: configurações de gravação e o microfone (WASAPI)
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Settings: o que as threads de gravação leem da configuração (Config). O
// ícone da bandeja fica sempre ligado: é por ele que se abre o app e se sai.

struct Settings {
    std::wstring dictateHotkey;
    std::wstring translateHotkey;
    std::wstring commandHotkey;
    std::wstring pasteLastHotkey;
    bool holdMode = false;
    std::wstring speechLanguage;
    std::wstring microphone;
    bool autoPaste = true;
    bool overlayTop = false;
    bool showTrayIcon = true;
};

Settings CurrentSettings() {
    const Config c = CurrentConfig();
    Settings s;
    s.dictateHotkey = Utf8ToWide(c.dictateHotkey);
    s.translateHotkey = Utf8ToWide(c.translateHotkey);
    s.commandHotkey = Utf8ToWide(c.commandHotkey);
    s.pasteLastHotkey = Utf8ToWide(c.pasteLastHotkey);
    s.holdMode = c.holdMode;
    s.speechLanguage = Utf8ToWide(c.speechLanguage);
    s.microphone = Utf8ToWide(c.microphone);
    s.autoPaste = c.autoPaste;
    s.overlayTop = c.overlayTop;
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Microphone (WASAPI, shared mode)

// O nome do aparelho como o Windows mostra ("Microfone (Headset USB)").
std::wstring MicDeviceName(IMMDevice* device) {
    static const PROPERTYKEY kFriendlyName = {
        {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
    std::wstring name;
    ComPtr<IPropertyStore> properties;
    PROPVARIANT value;
    PropVariantInit(&value);
    if (device && SUCCEEDED(device->OpenPropertyStore(STGM_READ, properties.GetAddressOf())) &&
        SUCCEEDED(properties->GetValue(kFriendlyName, &value)) && value.vt == VT_LPWSTR) {
        name = value.pwszVal;
    }
    PropVariantClear(&value);
    return name;
}

// O microfone padrão do Windows agora ("" se não há nenhum).
std::wstring DefaultMicrophoneName() {
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDevice> device;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator),
                                (void**)enumerator.GetAddressOf())) ||
        FAILED(enumerator->GetDefaultAudioEndpoint(eCapture, eConsole, device.GetAddressOf()))) {
        return {};
    }
    return MicDeviceName(device.Get());
}

// The current recording's level (0-1) for the waveform.
std::atomic<float> g_micLevel;

// Lives as long as its capture thread or its recorder, whichever is longer.
struct CaptureState {
    SRWLOCK lock = SRWLOCK_INIT;
    std::vector<float> samples;
    HANDLE stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    HANDLE readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    std::wstring micName;
    // Set before readyEvent when the microphone couldn't be opened.
    std::wstring error;
    bool usedFallback = false;
    // The device failed mid-recording (unplugged, driver reset).
    std::atomic<bool> failed{false};

    ~CaptureState() {
        CloseHandle(stopEvent);
        CloseHandle(readyEvent);
    }
};

std::wstring MicErrorText(HRESULT hr) {
    if (hr == E_ACCESSDENIED) {
        return T(L"Windows blocked the microphone. Allow desktop apps to use "
                 L"it in Settings > Privacy & security > Microphone.",
                 L"O Windows bloqueou o microfone. Permita que apps da área de "
                 L"trabalho o usem em Configurações > Privacidade e segurança "
                 L"> Microfone.");
    }
    if (hr == HRESULT_FROM_WIN32(ERROR_NOT_FOUND) || hr == E_NOTFOUND) {
        return T(L"No microphone found.", L"Nenhum microfone encontrado.");
    }
    if (hr == AUDCLNT_E_DEVICE_IN_USE) {
        return T(L"Another app is using the microphone exclusively.",
                 L"Outro app está usando o microfone com exclusividade.");
    }
    WCHAR text[160];
    swprintf_s(text,
               T(L"Couldn't open the microphone (error 0x%08X).",
                 L"Não foi possível abrir o microfone (erro 0x%08X)."),
               (unsigned)hr);
    return text;
}

// The active capture device whose name contains `name`, if any.
ComPtr<IMMDevice> FindMicrophone(IMMDeviceEnumerator* enumerator,
                                 const std::wstring& name) {
    // PKEY_Device_FriendlyName.
    static const PROPERTYKEY kFriendlyName = {
        {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
        14};
    ComPtr<IMMDeviceCollection> devices;
    UINT count = 0;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                              devices.GetAddressOf())) ||
        FAILED(devices->GetCount(&count))) {
        return nullptr;
    }
    const std::wstring wanted = Lower(name);
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        ComPtr<IPropertyStore> properties;
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(devices->Item(i, device.GetAddressOf())) &&
            SUCCEEDED(device->OpenPropertyStore(STGM_READ,
                                                properties.GetAddressOf())) &&
            SUCCEEDED(properties->GetValue(kFriendlyName, &value)) &&
            value.vt == VT_LPWSTR) {
            const bool match =
                Lower(value.pwszVal).find(wanted) != std::wstring::npos;
            PropVariantClear(&value);
            if (match) {
                return device;
            }
        }
        PropVariantClear(&value);
    }
    return nullptr;
}

void Capture(CaptureState& state) {
    auto fail = [&](HRESULT hr) {
        Log(L"Microphone not opened: 0x%08X", (unsigned)hr);
        state.error = MicErrorText(hr);
        SetEvent(state.readyEvent);
    };
    ComPtr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                          (void**)enumerator.GetAddressOf());
    if (FAILED(hr)) {
        fail(hr);
        return;
    }
    ComPtr<IMMDevice> device;
    if (!state.micName.empty()) {
        device = FindMicrophone(enumerator.Get(), state.micName);
        if (!device) {
            Log(L"Chosen microphone not found, using the default one");
            state.usedFallback = true;
        }
    }
    if (!device) {
        hr = enumerator->GetDefaultAudioEndpoint(eCapture, eConsole,
                                                 device.GetAddressOf());
        if (FAILED(hr)) {
            fail(hr);
            return;
        }
    }
    // Qual microfone grava (aparece no log e no relatório de problema).
    Log(L"Recording with: %s", MicDeviceName(device.Get()).c_str());
    ComPtr<IAudioClient> client;
    hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                          (void**)client.GetAddressOf());
    if (FAILED(hr)) {
        fail(hr);
        return;
    }
    // Windows converts whatever the device delivers to 16 kHz mono floats.
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
    format.nChannels = 1;
    format.nSamplesPerSec = kSampleRate;
    format.wBitsPerSample = 32;
    format.nBlockAlign = 4;
    format.nAvgBytesPerSec = kSampleRate * 4;
    hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED,
                            AUDCLNT_STREAMFLAGS_EVENTCALLBACK |
                                AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM |
                                AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
                            2000000 /* 200 ms */, 0, &format, nullptr);
    if (FAILED(hr)) {
        fail(hr);
        return;
    }
    HANDLE audioEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    ComPtr<IAudioCaptureClient> capture;
    if (!audioEvent || FAILED(hr = client->SetEventHandle(audioEvent)) ||
        FAILED(hr = client->GetService(__uuidof(IAudioCaptureClient),
                                       (void**)capture.GetAddressOf())) ||
        FAILED(hr = client->Start())) {
        if (audioEvent) {
            CloseHandle(audioEvent);
        }
        fail(hr);
        return;
    }
    SetEvent(state.readyEvent);

    const HANDLE waits[] = {state.stopEvent, audioEvent};
    for (;;) {
        const DWORD wait = WaitForMultipleObjects(2, waits, FALSE, 2000);
        if (wait == WAIT_OBJECT_0) {
            break;
        }
        UINT32 packet = 0;
        while (SUCCEEDED(hr = capture->GetNextPacketSize(&packet)) && packet) {
            BYTE* data;
            UINT32 frames;
            DWORD flags;
            hr = capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr);
            if (FAILED(hr)) {
                break;
            }
            const float* samples = (const float*)data;
            std::vector<float> silence;
            if (flags & AUDCLNT_BUFFERFLAGS_SILENT) {
                silence.assign(frames, 0.0f);
                samples = silence.data();
            }
            // Quiet microphones peak around RMS 0.03 while speaking: that
            // maps near the top.
            g_micLevel = std::min(1.0f, std::sqrt(Rms(samples, frames) * 28));
            AcquireSRWLockExclusive(&state.lock);
            // (Past the limit, until the stop arrives: nothing more kept.)
            if (state.samples.size() < (size_t)kSampleRate * kMaxRecordingSeconds) {
                state.samples.insert(state.samples.end(), samples, samples + frames);
            }
            ReleaseSRWLockExclusive(&state.lock);
            capture->ReleaseBuffer(frames);
        }
        if (FAILED(hr)) {
            Log(L"Microphone failed while recording: 0x%08X", (unsigned)hr);
            state.failed = true;
            break;
        }
    }
    client->Stop();
    CloseHandle(audioEvent);
}

DWORD WINAPI CaptureThreadProc(void* param) {
    std::shared_ptr<CaptureState> state =
        std::move(*(std::shared_ptr<CaptureState>*)param);
    delete (std::shared_ptr<CaptureState>*)param;
    const HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Capture(*state);
    if (SUCCEEDED(hr)) {
        CoUninitialize();
    }
    g_micLevel = 0;
    return 0;
}

class Recorder {
   public:
    ~Recorder() { Stop(); }

    // Opens the microphone (the one named, else the default) and starts
    // capturing.
    bool Start(const std::wstring& micName, std::wstring* error) {
        m_state = std::make_shared<CaptureState>();
        m_state->micName = micName;
        auto* param = new std::shared_ptr<CaptureState>(m_state);
        m_thread = CreateThread(nullptr, 0, CaptureThreadProc, param, 0, nullptr);
        if (!m_thread) {
            delete param;
            *error = MicErrorText(HRESULT_FROM_WIN32(GetLastError()));
            return false;
        }
        // Bluetooth microphones can take a few seconds to open.
        if (WaitForSingleObject(m_state->readyEvent, 5000) != WAIT_OBJECT_0) {
            *error = T(L"The microphone didn't respond.",
                       L"O microfone não respondeu.");
            Stop();
            return false;
        }
        if (!m_state->error.empty()) {
            *error = m_state->error;
            Stop();
            return false;
        }
        return true;
    }

    // Stops and returns what was recorded.
    std::vector<float> Finish() {
        Stop();
        AcquireSRWLockExclusive(&m_state->lock);
        std::vector<float> samples = std::move(m_state->samples);
        ReleaseSRWLockExclusive(&m_state->lock);
        return samples;
    }

    std::shared_ptr<CaptureState> State() const { return m_state; }
    bool UsedFallback() const { return m_state->usedFallback; }
    bool Failed() const { return m_state->failed; }

   private:
    void Stop() {
        if (!m_thread) {
            return;
        }
        SetEvent(m_state->stopEvent);
        // The thread owns its state: a driver that hangs can't make it use
        // freed memory.
        if (WaitForSingleObject(m_thread, 3000) != WAIT_OBJECT_0) {
            Log(L"The capture thread didn't stop in time");
        }
        CloseHandle(m_thread);
        m_thread = nullptr;
    }

    std::shared_ptr<CaptureState> m_state;
    HANDLE m_thread = nullptr;
};

