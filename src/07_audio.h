// 07_audio.h: áudio: corte de silêncio, filtro de vozes ao redor, volume e WAV
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Audio processing (16 kHz mono floats)

float Rms(const float* samples, size_t count) {
    if (!count) {
        return 0;
    }
    double sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += samples[i] * samples[i];
    }
    return (float)std::sqrt(sum / count);
}

// The voiced part [first, second) without the near-silence before and after
// (with 200 ms of padding). The threshold follows the microphone's noise
// floor, so quiet microphones aren't taken for silence. Empty when nothing
// stands out.
std::pair<size_t, size_t> TrimSilence(const std::vector<float>& samples) {
    constexpr size_t kWindow = kSampleRate / 50;  // 20 ms
    constexpr size_t kPad = 10;
    const size_t chunks = (samples.size() + kWindow - 1) / kWindow;
    if (!chunks) {
        return {0, 0};
    }
    std::vector<float> levels(chunks);
    for (size_t i = 0; i < chunks; i++) {
        const size_t start = i * kWindow;
        levels[i] = Rms(samples.data() + start,
                        std::min(kWindow, samples.size() - start));
    }
    std::vector<float> sorted = levels;
    std::sort(sorted.begin(), sorted.end());
    const float floor = sorted[sorted.size() / 10];
    const float threshold = std::max(floor * 2.5f, 0.0025f);
    size_t first = chunks;
    size_t last = 0;
    for (size_t i = 0; i < chunks; i++) {
        if (levels[i] > threshold) {
            first = std::min(first, i);
            last = i;
        }
    }
    if (first == chunks) {
        return {0, 0};
    }
    const size_t start = (first > kPad ? first - kPad : 0) * kWindow;
    const size_t end = std::min((last + 1 + kPad) * kWindow, samples.size());
    return {start, end};
}

// Brings quiet microphones to a consistent level before transcription
// (speech recognizers do noticeably worse on very quiet audio). Peak-based
// with a ceiling, so noise isn't blown up.
std::vector<float> Normalize(const std::vector<float>& samples) {
    if (samples.empty()) {
        return {};
    }
    std::vector<float> magnitudes;
    magnitudes.reserve(samples.size() / 4 + 1);
    for (size_t i = 0; i < samples.size(); i += 4) {
        magnitudes.push_back(std::fabs(samples[i]));
    }
    std::sort(magnitudes.begin(), magnitudes.end());
    const float peak = std::max(
        magnitudes[(size_t)(magnitudes.size() * 0.995) % magnitudes.size()],
        1e-4f);
    const float gain = std::clamp(0.6f / peak, 1.0f, 12.0f);
    std::vector<float> result(samples.size());
    for (size_t i = 0; i < samples.size(); i++) {
        result[i] = std::clamp(samples[i] * gain, -0.98f, 0.98f);
    }
    return result;
}

// Filtro de vozes ao redor. Numa sala com outras pessoas falando, quem dita
// está perto do microfone e chega bem mais alto que as conversas em volta.
// O volume da própria fala é medido nos trechos mais altos da gravação; o que
// fica bem abaixo dele vira silêncio antes da transcrição. Uma folga antes e
// depois de cada trecho de fala evita cortar o começo e o fim das palavras.
// `strength`: "medium" (corta 16 dB abaixo da fala) ou "strong" (11 dB).
std::vector<float> GateBackground(const std::vector<float>& samples, std::string_view strength) {
    if (strength != "medium" && strength != "strong") {
        return samples;
    }
    constexpr size_t kWindow = kSampleRate / 50;  // 20 ms
    constexpr size_t kBefore = 3;                 // 60 ms de folga antes
    constexpr size_t kAfter = 10;                 // 200 ms depois
    const size_t chunks = (samples.size() + kWindow - 1) / kWindow;
    if (chunks < 10) {
        return samples;
    }
    std::vector<float> levels(chunks);
    for (size_t i = 0; i < chunks; i++) {
        const size_t start = i * kWindow;
        levels[i] = Rms(samples.data() + start, std::min(kWindow, samples.size() - start));
    }
    std::vector<float> sorted = levels;
    std::sort(sorted.begin(), sorted.end());
    const float voice = sorted[std::min(sorted.size() - 1, sorted.size() * 95 / 100)];
    const float threshold = voice * (strength == "strong" ? 0.28f : 0.16f);
    std::vector<float> gain(chunks, 0.0f);
    for (size_t i = 0; i < chunks; i++) {
        if (levels[i] > threshold) {
            const size_t from = i > kBefore ? i - kBefore : 0;
            const size_t to = std::min(chunks - 1, i + kAfter);
            for (size_t k = from; k <= to; k++) {
                gain[k] = 1.0f;
            }
        }
    }
    // Ganho mudando aos poucos dentro de cada trecho (sem estalos).
    std::vector<float> result(samples.size());
    size_t muted = 0;
    float previous = gain[0];
    for (size_t i = 0; i < chunks; i++) {
        const size_t start = i * kWindow;
        const size_t count = std::min(kWindow, samples.size() - start);
        for (size_t k = 0; k < count; k++) {
            const float g = previous + (gain[i] - previous) * (float)(k + 1) / (float)count;
            result[start + k] = samples[start + k] * g;
        }
        previous = gain[i];
        muted += gain[i] == 0.0f;
    }
    Log(L"Background filter (%S): %u%% of the audio muted", std::string(strength).c_str(),
        (unsigned)(muted * 100 / chunks));
    return result;
}

// 16-bit PCM WAV, mono, 16 kHz.
std::string ToWav(const std::vector<float>& samples) {
    const uint32_t dataSize = (uint32_t)(samples.size() * 2);
    std::string wav;
    wav.reserve(44 + dataSize);
    auto put32 = [&](uint32_t v) {
        for (int i = 0; i < 4; i++) {
            wav.push_back((char)((v >> (8 * i)) & 0xFF));
        }
    };
    auto put16 = [&](uint16_t v) {
        wav.push_back((char)(v & 0xFF));
        wav.push_back((char)(v >> 8));
    };
    wav += "RIFF";
    put32(36 + dataSize);
    wav += "WAVEfmt ";
    put32(16);
    put16(1);  // PCM
    put16(1);  // mono
    put32(kSampleRate);
    put32(kSampleRate * 2);
    put16(2);
    put16(16);
    wav += "data";
    put32(dataSize);
    for (float sample : samples) {
        put16((uint16_t)(int16_t)(std::clamp(sample, -1.0f, 1.0f) * 32767));
    }
    return wav;
}

