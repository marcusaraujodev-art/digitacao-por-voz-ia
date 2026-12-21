// 06_texto_ao_vivo.h: alinhar o texto ao vivo enquanto a pessoa fala
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Live preview text: lining up a newer guess with what is shown

std::vector<std::wstring> NormWords(std::wstring_view text) {
    std::vector<std::wstring> words;
    std::wstring word;
    auto flush = [&] {
        if (!word.empty()) {
            words.push_back(Lower(word));
            word.clear();
        } else {
            words.emplace_back();
        }
    };
    bool inWord = false;
    for (wchar_t c : text) {
        if (IsSpace(c)) {
            if (inWord) {
                flush();
                inWord = false;
            }
            continue;
        }
        inWord = true;
        if (IsCharAlphaNumericW(c)) {
            word.push_back(c);
        }
    }
    if (inWord) {
        flush();
    }
    return words;
}

// Two guesses agree when they share a real word (3+ letters).
bool Agrees(std::wstring_view a, std::wstring_view b) {
    const std::vector<std::wstring> wa = NormWords(a);
    for (const std::wstring& w : NormWords(b)) {
        if (w.size() >= 3 && std::find(wa.begin(), wa.end(), w) != wa.end()) {
            return true;
        }
    }
    return false;
}

// The words of `newer` spoken after `shown`, lined up on `shown`'s last
// words. A window's last word or two are the least reliable (cut mid-word),
// so the anchor may skip up to `maxDrop` of them: `*drop` says how many
// trailing words of `shown` go before appending. False when they can't be
// lined up.
bool PreviewExtension(std::wstring_view shown,
                      std::wstring_view newer,
                      size_t* drop,
                      std::wstring* rest,
                      size_t maxDrop = 2) {
    const std::vector<std::wstring> s = NormWords(shown);
    const std::vector<std::wstring> n = NormWords(newer);
    std::vector<std::wstring_view> original;
    for (size_t i = 0; i < newer.size();) {
        while (i < newer.size() && IsSpace(newer[i])) {
            i++;
        }
        size_t end = i;
        while (end < newer.size() && !IsSpace(newer[end])) {
            end++;
        }
        if (end > i) {
            original.push_back(newer.substr(i, end - i));
        }
        i = end;
    }
    if (s.empty() || n.empty()) {
        return false;
    }
    for (size_t d = 0; d <= std::min<size_t>(maxDrop, 2); d++) {
        if (s.size() < d + 2) {
            break;
        }
        const size_t sLength = s.size() - d;
        for (size_t k : {3u, 2u, 1u}) {
            if (sLength < k || (d > 0 && k < 2)) {
                continue;
            }
            size_t letters = 0;
            for (size_t j = sLength - k; j < sLength; j++) {
                letters += s[j].size();
            }
            if (letters < (k == 1 ? 5u : 6u) || n.size() < k) {
                continue;
            }
            for (size_t p = n.size() - k + 1; p-- > 0;) {
                if (!std::equal(n.begin() + p, n.begin() + p + k,
                                s.begin() + sLength - k)) {
                    continue;
                }
                // Must add more than it removes.
                if (n.size() - (p + k) <= d) {
                    return false;
                }
                *drop = d;
                rest->clear();
                for (size_t j = p + k; j < original.size(); j++) {
                    if (!rest->empty()) {
                        rest->push_back(L' ');
                    }
                    rest->append(original[j]);
                }
                return true;
            }
        }
    }
    return false;
}

