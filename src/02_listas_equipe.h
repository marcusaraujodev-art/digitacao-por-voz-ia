// 02_listas_equipe.h: listas importadas: catálogo de códigos e substituições (programas.csv, substituicoes.csv)
//
// Parte do app: incluída por app.cpp, nesta ordem (não compile sozinho).
#pragma once

////////////////////////////////////////////////////////////////////////////////
// Listas importadas: catálogo de códigos (programas.csv) e substituições
// (substituicoes.csv)
//
// O app não traz lista nenhuma: cada pessoa (ou equipe) importa as suas pelas
// configurações ("Importar planilha…"), que grava os arquivos em
// %LOCALAPPDATA%\AIVoiceTyping. Também valem arquivos com esses nomes ao lado
// do .exe (uma pasta de rede da equipe, por exemplo). São relidos sozinhos
// quando mudam: dá para editar com o app aberto.
//
// Catálogo: códigos de uma sigla de 2-3 letras + número, 6 caracteres (ex.:
// programas de um sistema). Todo texto ditado tem os códigos corrigidos antes
// de ser colado: "AB 123", "ab123", "A.B. 123" e "AB-0123" viram "AB0123" (só
// quando o código existe no catálogo). A sigla também vale falada letra a
// letra ("a bê 123") e o número também vale por extenso ("ab cento e vinte e
// três", "ab zero um dois três"). Opcional (menu da bandeja e configurações),
// e sempre nos estilos importados que pedem: o nome junto, "AB0123 - Nome".
// A IA recebe as siglas, para escrever o código em algarismos.
//
// Liga e desliga tudo junto (Config::workDictionary): desligado, nem o
// catálogo nem as substituições são usados. O Dicionário pessoal das
// configurações continua valendo.
//
// Substituições: "o que a transcrição escreve;o que deve sair" (ex.:
// "uatsap;WhatsApp"), por palavra inteira, sem diferenciar maiúsculas.
// Aplicadas antes da IA (que já recebe o termo certo) e de novo no fim, porque
// nos estilos sem IA ninguém mais corrige. Uma linha "XY#;AB#" faz a sigla XY
// seguida de número valer como AB (sigla do catálogo ouvida errado). O
// Dicionário da janela de configurações aceita o mesmo formato com "=".

struct Replacement {
    std::vector<std::wstring> words;  // A origem em minúsculas, palavra a palavra.
    std::wstring to;
    size_t length = 0;  // Tamanho da origem: as mais longas são tentadas antes.
    bool once = false;  // O destino contém a origem: aplicada uma vez só.
};

struct WordLists {
    std::unordered_map<std::wstring, std::wstring> programs;  // "AB0123" -> nome
    std::set<std::wstring> prefixes;                            // "AB", "ABC", ...
    std::unordered_map<std::wstring, std::wstring> aliases;     // "XY" -> "AB"
    std::vector<Replacement> replacements;
    std::wstring programsPath;
    std::wstring replacementsPath;
};

SRWLOCK g_listsLock = SRWLOCK_INIT;
std::shared_ptr<const WordLists> g_lists = std::make_shared<WordLists>();
std::mutex g_listsRefreshLock;
std::wstring g_listsSignature;  // Data e tamanho dos arquivos na última leitura.
ULONGLONG g_listsCheckedAt = 0;
std::atomic<bool> g_programNames{false};
constexpr size_t kProgramCodeLength = 6;  // Sigla de 2-3 letras + número.
constexpr PCWSTR kProgramNamesValue = L"programNames";
constexpr PCWSTR kProgramsFile = L"programas.csv";
constexpr PCWSTR kReplacementsFile = L"substituicoes.csv";

bool IsAsciiLetter(WCHAR c) {
    return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z');
}

bool IsAsciiDigit(WCHAR c) {
    return c >= L'0' && c <= L'9';
}

std::wstring UpperAscii(std::wstring text) {
    for (WCHAR& c : text) {
        c = (WCHAR)towupper(c);
    }
    return text;
}

// Onde cada arquivo é procurado, nesta ordem: na pasta de dados do usuário
// (onde a importação grava), depois ao lado do .exe.
std::vector<std::wstring> ListPaths(PCWSTR file) {
    std::vector<std::wstring> paths;
    WCHAR local[MAX_PATH];
    if (const DWORD m = GetEnvironmentVariable(L"LOCALAPPDATA", local, MAX_PATH);
        m && m < MAX_PATH) {
        paths.push_back(std::wstring(local, m) + L"\\AIVoiceTyping\\" + file);
    }
    WCHAR exe[MAX_PATH];
    const DWORD n = GetModuleFileName(nullptr, exe, MAX_PATH);
    if (n && n < MAX_PATH) {
        const std::wstring path(exe, n);
        paths.push_back(path.substr(0, path.rfind(L'\\') + 1) + file);
    }
    return paths;
}

// O arquivo como texto: UTF-8 quando válido; senão o ANSI do Windows (o
// Excel e muitos sistemas exportam assim).
bool ReadTextFile(const std::wstring& path, std::wstring* text) {
    HANDLE file = CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                             nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER size{};
    std::string bytes;
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart < 32 * 1024 * 1024) {
        bytes.resize((size_t)size.QuadPart);
        DWORD read = 0;
        if (!ReadFile(file, bytes.data(), (DWORD)bytes.size(), &read, nullptr)) {
            read = 0;
        }
        bytes.resize(read);
    }
    CloseHandle(file);
    const bool bom = bytes.size() >= 3 && (BYTE)bytes[0] == 0xEF && (BYTE)bytes[1] == 0xBB &&
                     (BYTE)bytes[2] == 0xBF;
    const std::string_view body = bom ? std::string_view(bytes).substr(3) : std::string_view(bytes);
    const bool utf8 = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, body.data(),
                                          (int)body.size(), nullptr, 0) > 0;
    const UINT codePage = utf8 ? CP_UTF8 : 1252;
    text->resize(MultiByteToWideChar(codePage, 0, body.data(), (int)body.size(), nullptr, 0));
    MultiByteToWideChar(codePage, 0, body.data(), (int)body.size(), text->data(),
                        (int)text->size());
    return true;
}

std::vector<std::wstring_view> SplitLines(std::wstring_view text) {
    std::vector<std::wstring_view> lines;
    size_t at = 0;
    while (at < text.size()) {
        size_t end = text.find(L'\n', at);
        if (end == std::wstring_view::npos) {
            end = text.size();
        }
        std::wstring_view line = text.substr(at, end - at);
        if (!line.empty() && line.back() == L'\r') {
            line.remove_suffix(1);
        }
        lines.push_back(line);
        at = end + 1;
    }
    return lines;
}

// Abreviações comuns nas descrições por extenso ("Cons./relat." vira
// "Consulta/relat."): o nome sai legível no texto.
std::wstring ExpandAbbreviations(std::wstring text) {
    static constexpr std::pair<std::wstring_view, std::wstring_view> kAbbreviations[] = {
        {L"Rel.", L"Relatório"},      {L"Cons.", L"Consulta"},
        {L"Cad.", L"Cadastro"},       {L"Monit.", L"Monitoramento"},
        {L"Alt.", L"Alteração"},      {L"Repr.", L"Representante"},
        {L"Ger.", L"Geração"},        {L"Trat.", L"Tratamento"},
        {L"Impr.", L"Impressão"},     {L"Dig.", L"Digitação"},
        {L"Export.", L"Exportação"},  {L"Import.", L"Importação"},
        {L"Incl.", L"Inclusão"},      {L"Transf.", L"Transferência"},
        {L"Canc.", L"Cancelamento"},  {L"Conf.", L"Conferência"},
        {L"Aguard.", L"Aguardando"},  {L"Plan.", L"Planilha"},
        {L"Relac.", L"Relacionamento"}, {L"Autoriz.", L"Autorização"},
        {L"Agend.", L"Agendamento"},
    };
    for (const auto& [shortForm, longForm] : kAbbreviations) {
        size_t at = 0;
        while ((at = text.find(shortForm, at)) != std::wstring::npos) {
            if (at > 0 && iswalnum(text[at - 1])) {
                at += shortForm.size();
                continue;  // Final de uma palavra maior.
            }
            const size_t end = at + shortForm.size();
            // Colada na próxima palavra ("Monit.de"): ganha um espaço.
            const bool glued = end < text.size() && iswalpha(text[end]);
            std::wstring replacement(longForm);
            if (glued) {
                replacement += L' ';
            }
            text.replace(at, shortForm.size(), replacement);
            at += replacement.size();
        }
    }
    return text;
}

// Uma célula do CSV sem espaços, tabulações e aspas em volta (o Excel põe
// aspas quando a célula tem tabulação).
std::wstring CsvCell(std::wstring_view cell) {
    std::wstring value = Trim(cell);
    if (value.size() >= 2 && value.front() == L'"' && value.back() == L'"') {
        value = Trim(std::wstring_view(value).substr(1, value.size() - 2));
    }
    return value;
}

// programas.csv: "Codigo;Descricao;..." (a primeira coluna é o código).
void ParseProgramCatalog(std::wstring_view text, WordLists* lists) {
    for (const std::wstring_view line : SplitLines(text)) {
        const size_t semi = line.find(L';');
        if (semi == std::wstring_view::npos) {
            continue;
        }
        const std::wstring code = UpperAscii(Trim(line.substr(0, semi)));
        size_t letters = 0;
        while (letters < code.size() && IsAsciiLetter(code[letters])) {
            letters++;
        }
        if (code.size() != kProgramCodeLength || letters < 2 || letters > 3 ||
            !std::all_of(code.begin() + letters, code.end(), IsAsciiDigit)) {
            continue;  // O cabeçalho ("Programa") e linhas fora do padrão.
        }
        const std::wstring_view rest = line.substr(semi + 1);
        lists->prefixes.insert(code.substr(0, letters));
        // Repetido: fica o primeiro.
        lists->programs.emplace(code, ExpandAbbreviations(CsvCell(rest.substr(0, rest.find(L';')))));
    }
}

// Uma regra "origem;destino" ou "origem = destino". Linhas vazias ou
// começando com "#" são comentários.
bool ParseRule(std::wstring_view line, std::wstring* from, std::wstring* to) {
    const std::wstring trimmed = Trim(line);
    if (trimmed.empty() || trimmed[0] == L'#') {
        return false;
    }
    size_t sep = trimmed.find(L';');
    if (sep == std::wstring::npos) {
        sep = trimmed.find(L'=');
    }
    if (sep == std::wstring::npos) {
        return false;
    }
    *from = Trim(std::wstring_view(trimmed).substr(0, sep));
    std::wstring rest = trimmed.substr(sep + 1);
    if (const size_t extra = rest.find(L';'); extra != std::wstring::npos) {
        rest.erase(extra);  // ";;" a mais que o Excel põe no fim da linha.
    }
    *to = Trim(rest);
    return !from->empty();
}

// "TR#;TE#": sigla de programa ouvida errado. Devolve false se não é isso.
bool ParseAlias(const std::wstring& from, const std::wstring& to, WordLists* lists) {
    if (from.size() < 2 || to.size() < 2 || from.back() != L'#' || to.back() != L'#') {
        return false;
    }
    const std::wstring a = UpperAscii(Trim(std::wstring_view(from).substr(0, from.size() - 1)));
    const std::wstring b = UpperAscii(Trim(std::wstring_view(to).substr(0, to.size() - 1)));
    if (a.size() >= 2 && a.size() <= 3 && b.size() >= 2 && b.size() <= 3 &&
        std::all_of(a.begin(), a.end(), IsAsciiLetter) &&
        std::all_of(b.begin(), b.end(), IsAsciiLetter)) {
        lists->aliases[a] = b;
    }
    return true;
}

std::optional<Replacement> MakeReplacement(const std::wstring& from, const std::wstring& to) {
    Replacement r;
    const std::wstring lower = Lower(from);
    size_t at = 0;
    while (at < lower.size()) {
        while (at < lower.size() && iswspace(lower[at])) {
            at++;
        }
        size_t end = at;
        while (end < lower.size() && !iswspace(lower[end])) {
            end++;
        }
        if (end > at) {
            r.words.push_back(lower.substr(at, end - at));
        }
        at = end;
    }
    if (r.words.empty()) {
        return std::nullopt;
    }
    r.to = to;
    r.length = from.size();
    r.once = Lower(to).find(lower) != std::wstring::npos;
    return r;
}

void SortReplacements(std::vector<Replacement>* rules) {
    std::stable_sort(rules->begin(), rules->end(),
                     [](const Replacement& a, const Replacement& b) { return a.length > b.length; });
}

// Data e tamanho de todos os arquivos possíveis: muda quando um deles é
// salvo, criado ou apagado.
std::wstring ListsSignature() {
    std::wstring signature;
    for (const PCWSTR file : {kProgramsFile, kReplacementsFile}) {
        for (const std::wstring& path : ListPaths(file)) {
            WIN32_FILE_ATTRIBUTE_DATA data;
            if (GetFileAttributesEx(path.c_str(), GetFileExInfoStandard, &data)) {
                signature += std::to_wstring(data.ftLastWriteTime.dwHighDateTime) + L"." +
                             std::to_wstring(data.ftLastWriteTime.dwLowDateTime) + L"." +
                             std::to_wstring(data.nFileSizeLow);
            }
            signature += L"|";
        }
    }
    return signature;
}

void LoadWordLists() {
    auto lists = std::make_shared<WordLists>();
    std::wstring text;
    for (const std::wstring& path : ListPaths(kProgramsFile)) {
        if (ReadTextFile(path, &text)) {
            ParseProgramCatalog(text, lists.get());
            if (!lists->programs.empty()) {
                lists->programsPath = path;
                break;
            }
        }
    }
    for (const std::wstring& path : ListPaths(kReplacementsFile)) {
        if (!ReadTextFile(path, &text)) {
            continue;
        }
        lists->replacementsPath = path;
        for (const std::wstring_view line : SplitLines(text)) {
            std::wstring from, to;
            if (!ParseRule(line, &from, &to) || ParseAlias(from, to, lists.get())) {
                continue;
            }
            if (std::optional<Replacement> rule = MakeReplacement(from, to)) {
                lists->replacements.push_back(std::move(*rule));
            }
        }
        SortReplacements(&lists->replacements);
        break;
    }
    Log(L"Word lists: %u programs, %u prefixes, %u replacements, %u aliases",
        (unsigned)lists->programs.size(), (unsigned)lists->prefixes.size(),
        (unsigned)lists->replacements.size(), (unsigned)lists->aliases.size());
    AcquireSRWLockExclusive(&g_listsLock);
    g_lists = std::move(lists);
    ReleaseSRWLockExclusive(&g_listsLock);
}

// As listas em uso, relidas antes se um dos arquivos mudou (olha no máximo a
// cada 2 segundos: só a data dos arquivos, é barato).
std::shared_ptr<const WordLists> CurrentLists() {
    {
        std::lock_guard guard(g_listsRefreshLock);
        const ULONGLONG now = GetTickCount64();
        if (!g_listsCheckedAt || now - g_listsCheckedAt >= 2000) {
            g_listsCheckedAt = now;
            std::wstring signature = ListsSignature();
            if (signature != g_listsSignature) {
                g_listsSignature = std::move(signature);
                LoadWordLists();
            }
        }
    }
    AcquireSRWLockShared(&g_listsLock);
    std::shared_ptr<const WordLists> lists = g_lists;
    ReleaseSRWLockShared(&g_listsLock);
    return lists;
}

void InitWordLists() {
    CurrentLists();
    WCHAR value[4] = L"";
    g_programNames = StorageGetString(kProgramNamesValue, value, ARRAYSIZE(value)) &&
                     value[0] == L'1';
}

void SetProgramNames(bool on) {
    g_programNames = on;
    StorageSetString(kProgramNamesValue, on ? L"1" : L"0");
}

// Os termos do Dicionário que são só grafia (os "ouvido = correto" viram
// substituições e não vão para a IA como termo).
std::vector<std::string> DictionaryTerms(const std::vector<std::string>& dictionary) {
    std::vector<std::string> terms;
    for (const std::string& entry : dictionary) {
        std::wstring from, to;
        if (!ParseRule(Utf8ToWide(entry), &from, &to)) {
            terms.push_back(entry);
        }
    }
    return terms;
}

// As palavras de `words` começam em `at` (já em minúsculas), separadas por
// espaços, terminando numa palavra inteira. `end`: logo depois delas.
bool MatchWords(const std::wstring& lower, size_t at, const std::vector<std::wstring>& words,
                size_t* end) {
    size_t k = at;
    for (size_t w = 0; w < words.size(); w++) {
        if (w) {
            const size_t spaces = k;
            while (k < lower.size() && iswspace(lower[k])) {
                k++;
            }
            if (k == spaces) {
                return false;
            }
        }
        if (lower.compare(k, words[w].size(), words[w]) != 0) {
            return false;
        }
        k += words[w].size();
    }
    if (k < lower.size() && iswalnum(lower[k]) && iswalnum(lower[k - 1])) {
        return false;  // Só um pedaço de uma palavra maior.
    }
    *end = k;
    return true;
}

// Aplica as substituições do arquivo e as "ouvido = correto" do Dicionário.
// `final`: a segunda passada (depois da IA), sem as regras que não podem ser
// aplicadas duas vezes.
std::wstring ApplyReplacements(const WordLists& lists, const std::vector<std::string>& dictionary,
                               const std::wstring& text, bool final) {
    std::vector<Replacement> rules = lists.replacements;
    for (const std::string& entry : dictionary) {
        std::wstring from, to;
        if (ParseRule(Utf8ToWide(entry), &from, &to)) {
            if (std::optional<Replacement> rule = MakeReplacement(from, to)) {
                rules.push_back(std::move(*rule));
            }
        }
    }
    if (rules.empty()) {
        return text;
    }
    SortReplacements(&rules);
    const std::wstring lower = Lower(text);
    std::wstring out;
    out.reserve(text.size() + 32);
    size_t i = 0;
    while (i < text.size()) {
        bool replaced = false;
        if (i == 0 || !iswalnum(text[i - 1]) || !iswalnum(text[i])) {
            for (const Replacement& rule : rules) {
                size_t end;
                if ((!final || !rule.once) && MatchWords(lower, i, rule.words, &end)) {
                    out += rule.to;
                    i = end;
                    replaced = true;
                    break;
                }
            }
        }
        if (!replaced) {
            out += text[i++];
        }
    }
    return out;
}

// --- Código falado ----------------------------------------------------------

// Minúscula e sem acento (á → a, ç → c): para comparar palavras faladas.
std::wstring FoldWord(std::wstring_view word) {
    std::wstring out;
    out.reserve(word.size());
    for (WCHAR c : word) {
        c = (WCHAR)towlower(c);
        switch (c) {
            case L'á': case L'à': case L'â': case L'ã': case L'ä': c = L'a'; break;
            case L'é': case L'è': case L'ê': case L'ë': c = L'e'; break;
            case L'í': case L'ì': case L'î': case L'ï': c = L'i'; break;
            case L'ó': case L'ò': case L'ô': case L'õ': case L'ö': c = L'o'; break;
            case L'ú': case L'ù': case L'û': case L'ü': c = L'u'; break;
            case L'ç': c = L'c'; break;
        }
        out += c;
    }
    return out;
}

// O valor de um número falado ("setenta" → 70), ou -1.
int NumberWordValue(const std::wstring& folded) {
    static const std::unordered_map<std::wstring, int> kWords = {
        {L"zero", 0},       {L"um", 1},          {L"uma", 1},        {L"dois", 2},
        {L"duas", 2},       {L"tres", 3},        {L"quatro", 4},     {L"cinco", 5},
        {L"seis", 6},       {L"sete", 7},        {L"oito", 8},       {L"nove", 9},
        {L"dez", 10},       {L"onze", 11},       {L"doze", 12},      {L"treze", 13},
        {L"catorze", 14},   {L"quatorze", 14},   {L"quinze", 15},    {L"dezesseis", 16},
        {L"dezessete", 17}, {L"dezoito", 18},    {L"dezenove", 19},  {L"vinte", 20},
        {L"trinta", 30},    {L"quarenta", 40},   {L"cinquenta", 50}, {L"sessenta", 60},
        {L"setenta", 70},   {L"oitenta", 80},    {L"noventa", 90},   {L"cem", 100},
        {L"cento", 100},    {L"duzentos", 200},  {L"trezentos", 300}, {L"quatrocentos", 400},
        {L"quinhentos", 500}, {L"seiscentos", 600}, {L"setecentos", 700},
        {L"oitocentos", 800}, {L"novecentos", 900},
    };
    const auto found = kWords.find(folded);
    return found == kWords.end() ? -1 : found->second;
}

// Uma letra da sigla falada: "tê", "vê", "éle", "efe"... → as siglas que ela
// pode ser ("ti" é TE inteiro ou só o T).
std::vector<std::wstring> SpokenPrefixOptions(const std::wstring& folded,
                                              const std::set<std::wstring>& prefixes) {
    static const std::unordered_map<std::wstring, WCHAR> kLetters = {
        {L"a", L'A'},   {L"ah", L'A'},  {L"b", L'B'},   {L"be", L'B'},  {L"c", L'C'},
        {L"ce", L'C'},  {L"e", L'E'},   {L"eh", L'E'},  {L"f", L'F'},   {L"efe", L'F'},
        {L"fe", L'F'},  {L"i", L'I'},   {L"l", L'L'},   {L"ele", L'L'}, {L"le", L'L'},
        {L"m", L'M'},   {L"eme", L'M'}, {L"n", L'N'},   {L"ene", L'N'}, {L"p", L'P'},
        {L"pe", L'P'},  {L"r", L'R'},   {L"erre", L'R'}, {L"re", L'R'}, {L"t", L'T'},
        {L"te", L'T'},  {L"ti", L'T'},  {L"v", L'V'},   {L"ve", L'V'},  {L"d", L'D'},
        {L"de", L'D'},  {L"g", L'G'},   {L"ge", L'G'},  {L"h", L'H'},   {L"aga", L'H'},
        {L"j", L'J'},   {L"jota", L'J'}, {L"k", L'K'},  {L"ca", L'K'},  {L"o", L'O'},
        {L"q", L'Q'},   {L"que", L'Q'}, {L"s", L'S'},   {L"esse", L'S'}, {L"u", L'U'},
        {L"x", L'X'},   {L"xis", L'X'}, {L"z", L'Z'},   {L"ze", L'Z'},
    };
    static const std::set<std::wstring> kTeHeard = {L"t", L"ti", L"tee", L"the", L"tei"};
    std::vector<std::wstring> options;
    if (const std::wstring upper = UpperAscii(folded); prefixes.contains(upper)) {
        options.push_back(upper);
    }
    if (kTeHeard.contains(folded) && prefixes.contains(L"TE")) {
        options.push_back(L"TE");
    }
    if (const auto letter = kLetters.find(folded); letter != kLetters.end()) {
        options.push_back(std::wstring(1, letter->second));
    }
    return options;
}

struct SpokenToken {
    size_t start = 0;
    size_t end = 0;
    std::wstring folded;  // A palavra sem acento; vazio num número.
    bool digits = false;
};

// Palavras e números do texto (o resto é separador).
std::vector<SpokenToken> SpokenTokens(const std::wstring& text) {
    std::vector<SpokenToken> tokens;
    size_t i = 0;
    while (i < text.size()) {
        const bool digit = IsAsciiDigit(text[i]);
        if (!digit && !iswalpha(text[i])) {
            i++;
            continue;
        }
        SpokenToken token;
        token.start = i;
        token.digits = digit;
        while (i < text.size() && (digit ? IsAsciiDigit(text[i]) : iswalpha(text[i]) != 0)) {
            i++;
        }
        token.end = i;
        if (!digit) {
            token.folded = FoldWord(std::wstring_view(text).substr(token.start, i - token.start));
        }
        tokens.push_back(std::move(token));
    }
    return tokens;
}

// Entre duas palavras de um código falado: espaço, hífen ou ponto (pelo menos
// um, até três).
bool SpokenSeparator(const std::wstring& text, size_t from, size_t to) {
    if (to <= from || to - from > 3) {
        return false;
    }
    for (size_t k = from; k < to; k++) {
        if (text[k] != L' ' && text[k] != L'-' && text[k] != L'.') {
            return false;
        }
    }
    return true;
}

// O número logo depois do token `at`: algarismos (2 a 4) ou por extenso
// ("setenta e sete", "zero cinco quatro nove"). `next`: o token depois dele.
std::optional<std::wstring> SpokenNumber(const std::wstring& text,
                                         const std::vector<SpokenToken>& tokens, size_t at,
                                         size_t* next) {
    if (at + 1 >= tokens.size() ||
        !SpokenSeparator(text, tokens[at].end, tokens[at + 1].start)) {
        return std::nullopt;
    }
    const SpokenToken& first = tokens[at + 1];
    if (first.digits) {
        const size_t n = first.end - first.start;
        if (n < 2 || n > 4 || (first.end < text.size() && iswalnum(text[first.end]))) {
            return std::nullopt;
        }
        *next = at + 2;
        return text.substr(first.start, n);
    }
    std::vector<int> values;
    size_t q = at + 1;
    size_t end = q;
    while (q < tokens.size() && !tokens[q].digits) {
        if (q > at + 1 && !SpokenSeparator(text, tokens[q - 1].end, tokens[q].start)) {
            break;
        }
        const int value = NumberWordValue(tokens[q].folded);
        if (value >= 0) {
            values.push_back(value);
            end = ++q;
            continue;
        }
        // "setenta e sete": o "e" só liga dois números.
        if (tokens[q].folded == L"e" && !values.empty() && q + 1 < tokens.size() &&
            !tokens[q + 1].digits && NumberWordValue(tokens[q + 1].folded) >= 0) {
            q++;
            continue;
        }
        break;
    }
    if (values.empty()) {
        return std::nullopt;
    }
    std::wstring number;
    if (values.size() > 1 &&
        std::all_of(values.begin(), values.end(), [](int v) { return v <= 9; })) {
        for (const int v : values) {
            number += (WCHAR)(L'0' + v);  // Algarismo por algarismo: "zero cinco" → "05".
        }
    } else {
        int total = 0;
        for (const int v : values) {
            total += v;
        }
        // "um" sozinho é palavra comum, não número de programa.
        if (total <= 0 || (values.size() == 1 && total < 10)) {
            return std::nullopt;
        }
        number = std::to_wstring(total);
    }
    *next = end;
    return number;
}

// O código do catálogo para uma sigla e um número ("AB" + "123" → "AB0123"),
// ou vazio se não existe.
std::wstring CatalogCode(const WordLists& lists, std::wstring prefix, std::wstring number) {
    if (!lists.prefixes.contains(prefix)) {
        if (const auto alias = lists.aliases.find(prefix); alias != lists.aliases.end()) {
            prefix = alias->second;
        }
    }
    while (prefix.size() + number.size() > kProgramCodeLength && number.size() > 1 &&
           number[0] == L'0') {
        number.erase(0, 1);
    }
    if (prefix.size() < 2 || prefix.size() + number.size() > kProgramCodeLength) {
        return L"";
    }
    const std::wstring code =
        prefix + std::wstring(kProgramCodeLength - prefix.size() - number.size(), L'0') + number;
    return lists.programs.contains(code) ? code : L"";
}

// Sigla falada seguida de número ("a bê 123", "a bê cento e vinte e três") vira o
// código, só quando ele existe no catálogo.
std::wstring FixSpokenProgramCodes(const WordLists& lists, const std::wstring& text) {
    if (lists.programs.empty()) {
        return text;
    }
    const std::vector<SpokenToken> tokens = SpokenTokens(text);
    std::wstring out;
    size_t copied = 0;
    size_t i = 0;
    while (i < tokens.size()) {
        const SpokenToken& first = tokens[i];
        const bool startsWord = first.start == 0 || !iswalnum(text[first.start - 1]);
        if (first.digits || !startsWord || first.folded.size() > 5) {
            i++;
            continue;
        }
        // Até três palavras curtas seguidas formam a sigla ("a bê cê").
        std::vector<size_t> words = {i};
        while (words.size() < 3) {
            const size_t last = words.back();
            if (last + 1 >= tokens.size() || tokens[last + 1].digits ||
                tokens[last + 1].folded.size() > 5 ||
                !SpokenSeparator(text, tokens[last].end, tokens[last + 1].start)) {
                break;
            }
            words.push_back(last + 1);
        }
        std::wstring code;
        size_t next = 0;
        for (size_t k = 1; k <= words.size() && code.empty(); k++) {
            size_t after = 0;
            const std::optional<std::wstring> number = SpokenNumber(text, tokens, words[k - 1], &after);
            if (!number) {
                continue;
            }
            // Todas as combinações das letras ouvidas que dão uma sigla.
            std::vector<std::wstring> candidates = {L""};
            for (size_t w = 0; w < k; w++) {
                const std::vector<std::wstring> options =
                    SpokenPrefixOptions(tokens[words[w]].folded, lists.prefixes);
                std::vector<std::wstring> grown;
                for (const std::wstring& base : candidates) {
                    for (const std::wstring& option : options) {
                        if (base.size() + option.size() <= 3) {
                            grown.push_back(base + option);
                        }
                    }
                }
                candidates = std::move(grown);
            }
            for (const std::wstring& prefix : candidates) {
                code = CatalogCode(lists, prefix, *number);
                if (!code.empty()) {
                    next = after;
                    break;
                }
            }
        }
        if (code.empty()) {
            i++;
            continue;
        }
        out.append(text, copied, first.start - copied);
        out += code;
        copied = tokens[next - 1].end;
        i = next;
    }
    out.append(text, copied, std::wstring::npos);
    return out;
}

// Corrige os códigos de programa de um texto (veja o começo da seção).
std::wstring FixProgramCodes(const WordLists& lists, const std::wstring& text, bool withNames) {
    if (lists.programs.empty()) {
        return text;
    }
    std::wstring out;
    out.reserve(text.size() + 32);
    size_t i = 0;
    while (i < text.size()) {
        const bool boundary = i == 0 || !iswalnum(text[i - 1]);
        if (!boundary || !IsAsciiLetter(text[i])) {
            out += text[i++];
            continue;
        }
        // A sigla: letras juntas ("AB") ou soletradas em maiúsculas ("A. B.").
        std::wstring prefix;
        bool upper = true;
        size_t j = i;
        size_t run = 0;
        while (j + run < text.size() && IsAsciiLetter(text[j + run])) {
            run++;
        }
        if (run >= 2 && run <= 3) {
            for (size_t k = 0; k < run; k++) {
                upper = upper && iswupper(text[j + k]);
                prefix += (WCHAR)towupper(text[j + k]);
            }
            j += run;
        } else if (run == 1 && iswupper(text[j])) {
            // "A B 123", "A.B. 123", "A. B. C. 75": letras maiúsculas soltas.
            size_t next = j;
            while (prefix.size() < 3 && next < text.size() && IsAsciiLetter(text[next]) &&
                   iswupper(text[next]) &&
                   (next + 1 >= text.size() || !IsAsciiLetter(text[next + 1]))) {
                prefix += text[next++];
                j = next;  // Logo depois da última letra.
                if (next < text.size() && text[next] == L'.') {
                    next++;
                }
                if (next < text.size() && text[next] == L' ') {
                    next++;
                }
            }
        }
        // Sigla ouvida errado ("TR#;TE#" nas substituições).
        if (!lists.prefixes.contains(prefix)) {
            if (const auto alias = lists.aliases.find(prefix); alias != lists.aliases.end()) {
                prefix = alias->second;
            }
        }
        // Entre a sigla e o número: nada, ou espaço, ponto, hífen.
        size_t k = j;
        while (k < text.size() && k - j < 3 &&
               (text[k] == L' ' || text[k] == L'.' || text[k] == L'-' || text[k] == L'\u2013')) {
            k++;
        }
        const bool separated = k > j;
        size_t digits = 0;
        while (k + digits < text.size() && IsAsciiDigit(text[k + digits])) {
            digits++;
        }
        const size_t endAt = k + digits;
        const bool cleanEnd = endAt >= text.size() || !iswalnum(text[endAt]);
        // Separada do número, só a sigla em maiúsculas: "te 5" é um pronome.
        if (prefix.size() < 2 || !digits || !cleanEnd || (separated && !upper) ||
            !lists.prefixes.contains(prefix)) {
            out += text[i++];
            continue;
        }
        std::wstring number = text.substr(k, digits);
        while (prefix.size() + number.size() > kProgramCodeLength && number.size() > 1 &&
               number[0] == L'0') {
            number.erase(0, 1);
        }
        if (prefix.size() + number.size() > kProgramCodeLength) {
            out += text[i++];
            continue;
        }
        const std::wstring code =
            prefix + std::wstring(kProgramCodeLength - prefix.size() - number.size(), L'0') +
            number;
        const auto found = lists.programs.find(code);
        if (found == lists.programs.end()) {
            out += text[i++];
            continue;
        }
        out += code;
        if (withNames && !found->second.empty()) {
            // Sem o nome quando já vem uma descrição logo depois ("AB0123 - ...").
            const std::wstring_view after = std::wstring_view(text).substr(endAt);
            if (!after.starts_with(L" - ") && !after.starts_with(L" \u2013 ")) {
                out += L" - " + found->second;
            }
        }
        i = endAt;
    }
    return out;
}

// As listas da equipe, ou nenhuma com o Dicionário do trabalho desligado.
std::shared_ptr<const WordLists> ListsFor(bool work) {
    static const std::shared_ptr<const WordLists> kNone = std::make_shared<WordLists>();
    return work ? CurrentLists() : kNone;
}

// O texto final de um ditado: substituições (segunda passada) e códigos.
// `styleNames`: o estilo pede o nome junto do código. `work`: as listas
// importadas estão ligadas.
std::wstring FinishDictatedText(const std::wstring& text, const std::vector<std::string>& dictionary,
                                bool styleNames, bool work) {
    const std::shared_ptr<const WordLists> lists = ListsFor(work);
    const bool withNames = g_programNames || styleNames;
    const std::wstring replaced = ApplyReplacements(*lists, dictionary, text, true);
    return FixProgramCodes(*lists, FixSpokenProgramCodes(*lists, replaced), withNames);
}

// Para o prompt da IA: as siglas dos programas e os termos fixos.
std::string WordListsPromptHint(const std::vector<std::string>& dictionary, bool work) {
    const std::shared_ptr<const WordLists> lists = ListsFor(work);
    std::string p;
    if (!lists->prefixes.empty()) {
        std::string list;
        for (const std::wstring& prefix : lists->prefixes) {
            list += (list.empty() ? "" : ", ") + WideToUtf8(prefix);
        }
        p += "\n\nCÓDIGOS DO CATÁLOGO DO USUÁRIO: a pessoa pode ditar códigos formados "
             "por uma sigla (" + list + ") seguida de um número. Quando um deles foi "
             "claramente dito, escreva a sigla em maiúsculas colada ao número em algarismos "
             "(ex.: sigla AB e \"cento e vinte e três\" → AB123). NUNCA invente um código "
             "que não foi dito.";
    }
    std::vector<std::wstring> fixed;
    auto add = [&](const std::wstring& term) {
        if (std::any_of(term.begin(), term.end(), [](WCHAR c) { return iswalpha(c) != 0; }) &&
            std::find(fixed.begin(), fixed.end(), term) == fixed.end()) {
            fixed.push_back(term);
        }
    };
    for (const Replacement& rule : lists->replacements) {
        add(rule.to);
    }
    for (const std::string& entry : dictionary) {
        std::wstring from, to;
        if (ParseRule(Utf8ToWide(entry), &from, &to)) {
            add(to);
        }
    }
    if (!fixed.empty()) {
        p += "\n\nTERMOS FIXOS (já vêm corrigidos na transcrição; mantenha exatamente esta "
             "grafia, sem traduzir nem trocar):";
        for (size_t i = 0; i < fixed.size(); i++) {
            p += (i ? ", " : " ") + WideToUtf8(fixed[i]);
        }
    }
    return p;
}

// "Abrir lista de substituições": a que está em uso, ou uma nova com as
// instruções (ao lado do .exe se der para escrever lá).
void OpenReplacementsFile() {
    std::wstring path = CurrentLists()->replacementsPath;
    if (path.empty()) {
        static constexpr char kTemplate[] =
            "\xEF\xBB\xBF# Substituições do AI Voice Typing: uma por linha, no formato\r\n"
            "#   o que a transcrição escreve;o que deve sair\r\n"
            "# Palavra inteira, sem diferenciar maiúsculas. Linhas com # são comentários.\r\n"
            "# Sigla do catálogo ouvida errado: XY#;AB# (XY 123 vira AB0123).\r\n"
            "# Salve o arquivo: o app relê sozinho no próximo ditado.\r\n"
            "uatsap;WhatsApp\r\n";
        for (const std::wstring& candidate : ListPaths(kReplacementsFile)) {
            const std::wstring folder = candidate.substr(0, candidate.rfind(L'\\'));
            CreateDirectory(folder.c_str(), nullptr);
            HANDLE file = CreateFile(candidate.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                     FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file != INVALID_HANDLE_VALUE) {
                DWORD written;
                WriteFile(file, kTemplate, sizeof(kTemplate) - 1, &written, nullptr);
                CloseHandle(file);
                path = candidate;
                break;
            }
        }
    }
    if (!path.empty()) {
        ShellExecute(nullptr, L"open", L"notepad.exe", (L"\"" + path + L"\"").c_str(), nullptr,
                     SW_SHOWNORMAL);
    }
}

// --- Importação de planilhas --------------------------------------------------
//
// Uma planilha salva como CSV (no Excel: "CSV UTF-8" ou "CSV (separado por
// vírgulas)"), ou um texto com "|" ou tabulação entre as colunas. O tipo é
// reconhecido pelo conteúdo:
//   - Estilos: cabeçalho "Estilo;Descrição;Instrução;Nome dos códigos" (a
//     descrição e o "Nome dos códigos" — sim/não — são opcionais).
//   - Códigos: a primeira coluna é um código do catálogo (sigla de 2-3 letras
//     + número, 6 caracteres) e a segunda, o nome.
//   - Substituições: o resto, "o que a transcrição escreve;o que deve sair".
// Códigos e substituições viram os arquivos da pasta de dados (substituindo
// os anteriores); os estilos entram como estilos personalizados.

enum class SheetKind { None, Codes, Replacements, Styles };

struct ImportedStyle {
    std::wstring name;
    std::wstring description;
    std::wstring prompt;
    bool codeNames = false;
};

struct Sheet {
    SheetKind kind = SheetKind::None;
    std::vector<std::pair<std::wstring, std::wstring>> rows;  // Códigos ou substituições.
    std::vector<ImportedStyle> styles;
};

// As linhas e colunas de um CSV: aspas (com "" dentro e quebras de linha) e o
// separador mais usado na primeira linha (";", "|", tabulação ou ",").
std::vector<std::vector<std::wstring>> ParseCsv(std::wstring_view text) {
    // O separador: o que aparece fora de aspas em mais linhas, entre as 50
    // primeiras (nem uma frase de título com vírgulas nem um texto longo entre
    // aspas enganam).
    constexpr WCHAR kDelimiters[] = {L';', L'|', L'\t', L','};
    WCHAR delimiter = L';';
    {
        size_t counts[4] = {};
        bool seen[4] = {};
        bool inQuotes = false;
        size_t lines = 0;
        for (size_t i = 0; i < text.size() && lines < 50; i++) {
            const WCHAR c = text[i];
            if (c == L'"') {
                inQuotes = !inQuotes;
            } else if (!inQuotes && c == L'\n') {
                for (int d = 0; d < 4; d++) {
                    counts[d] += seen[d];
                    seen[d] = false;
                }
                lines++;
            } else if (!inQuotes) {
                for (int d = 0; d < 4; d++) {
                    seen[d] = seen[d] || c == kDelimiters[d];
                }
            }
        }
        for (int d = 0; d < 4; d++) {
            counts[d] += seen[d];  // A última linha, sem quebra no fim.
        }
        size_t best = 0;
        for (int d = 0; d < 4; d++) {
            if (counts[d] > best) {
                best = counts[d];
                delimiter = kDelimiters[d];
            }
        }
    }
    std::vector<std::vector<std::wstring>> rows;
    std::vector<std::wstring> row;
    std::wstring cell;
    bool quoted = false;
    bool cellQuoted = false;
    for (size_t i = 0; i < text.size(); i++) {
        const WCHAR c = text[i];
        if (quoted) {
            if (c == L'"') {
                if (i + 1 < text.size() && text[i + 1] == L'"') {
                    cell += L'"';
                    i++;
                } else {
                    quoted = false;
                }
            } else if (c != L'\r') {
                cell += c;
            }
        } else if (c == L'"' && !cellQuoted && Trim(cell).empty()) {
            cell.clear();
            quoted = cellQuoted = true;
        } else if (c == delimiter) {
            row.push_back(std::move(cell));
            cell.clear();
            cellQuoted = false;
        } else if (c == L'\n') {
            row.push_back(std::move(cell));
            rows.push_back(std::move(row));
            row.clear();
            cell.clear();
            cellQuoted = false;
        } else if (c != L'\r') {
            cell += c;
        }
    }
    if (!cell.empty() || !row.empty()) {
        row.push_back(std::move(cell));
        rows.push_back(std::move(row));
    }
    // Sem as linhas vazias (o Excel deixa ";;;" no fim).
    std::erase_if(rows, [](const std::vector<std::wstring>& r) {
        return std::all_of(r.begin(), r.end(),
                           [](const std::wstring& v) { return Trim(v).empty(); });
    });
    return rows;
}

// "ab0123", " AB0123 " → "AB0123"; vazio se não é um código.
std::wstring SheetCode(const std::wstring& cell) {
    const std::wstring code = UpperAscii(Trim(cell));
    size_t letters = 0;
    while (letters < code.size() && IsAsciiLetter(code[letters])) {
        letters++;
    }
    if (code.size() != kProgramCodeLength || letters < 2 || letters > 3 ||
        !std::all_of(code.begin() + letters, code.end(), IsAsciiDigit)) {
        return L"";
    }
    return code;
}

// Lê e reconhece uma planilha. Sem linha aproveitável: kind None e o motivo
// em `error`.
Sheet ReadSheet(const std::wstring& path, std::wstring* error) {
    Sheet sheet;
    std::wstring text;
    if (!ReadTextFile(path, &text)) {
        *error = L"Não foi possível abrir o arquivo.";
        return sheet;
    }
    const std::vector<std::vector<std::wstring>> rows = ParseCsv(text);
    if (rows.empty()) {
        *error = L"O arquivo está vazio.";
        return sheet;
    }
    auto cellAt = [](const std::vector<std::wstring>& row, int column) {
        return column >= 0 && column < (int)row.size() ? CsvCell(row[column]) : std::wstring();
    };
    // Estilos: pelo cabeçalho.
    int nameCol = -1, descriptionCol = -1, promptCol = -1, namesCol = -1;
    for (int i = 0; i < (int)rows[0].size(); i++) {
        const std::wstring head = FoldWord(CsvCell(rows[0][i]));
        if (head.find(L"codigo") != std::wstring::npos) {
            namesCol = i;
        } else if (head.starts_with(L"estilo") || head == L"nome") {
            nameCol = i;
        } else if (head.starts_with(L"descri")) {
            descriptionCol = i;
        } else if (head.starts_with(L"instru") || head.starts_with(L"prompt")) {
            promptCol = i;
        }
    }
    if (nameCol >= 0 && promptCol >= 0) {
        for (size_t r = 1; r < rows.size(); r++) {
            ImportedStyle style;
            style.name = cellAt(rows[r], nameCol);
            style.description = cellAt(rows[r], descriptionCol);
            style.prompt = cellAt(rows[r], promptCol);
            const std::wstring names = FoldWord(cellAt(rows[r], namesCol));
            style.codeNames = names.starts_with(L"s") || names.starts_with(L"y") || names == L"1" ||
                              names == L"x";
            if (!style.name.empty() && !style.prompt.empty()) {
                sheet.styles.push_back(std::move(style));
            }
        }
        sheet.kind = sheet.styles.empty() ? SheetKind::None : SheetKind::Styles;
        if (sheet.styles.empty()) {
            *error = L"A planilha de estilos não tem nenhuma linha com nome e instrução.";
        }
        return sheet;
    }
    // Códigos: a maioria das linhas começa com um código.
    size_t codes = 0;
    for (const auto& row : rows) {
        codes += !SheetCode(CsvCell(row[0])).empty();
    }
    if (codes * 2 >= rows.size()) {
        for (const auto& row : rows) {
            const std::wstring code = SheetCode(CsvCell(row[0]));
            if (code.empty()) {
                continue;  // O cabeçalho e linhas fora do padrão.
            }
            std::wstring name = cellAt(row, 1);
            std::replace(name.begin(), name.end(), L';', L',');
            sheet.rows.emplace_back(code, std::move(name));
        }
        sheet.kind = SheetKind::Codes;
        return sheet;
    }
    // Substituições: "ouvido;correto" (ou "ouvido = correto" numa coluna só).
    static const std::set<std::wstring> kHeaders = {L"ouvido", L"o que ouve", L"de", L"origem",
                                                    L"palavra", L"errado", L"termo"};
    for (size_t r = 0; r < rows.size(); r++) {
        const std::wstring first = CsvCell(rows[r][0]);
        if (r == 0 && kHeaders.contains(FoldWord(first))) {
            continue;
        }
        std::wstring from, to;
        const std::wstring line =
            rows[r].size() >= 2 ? first + L";" + CsvCell(rows[r][1]) : first;
        if (ParseRule(line, &from, &to)) {
            sheet.rows.emplace_back(std::move(from), std::move(to));
        }
    }
    sheet.kind = sheet.rows.empty() ? SheetKind::None : SheetKind::Replacements;
    if (sheet.rows.empty()) {
        *error = L"Nenhuma linha reconhecida. Use duas colunas: o que a transcrição escreve e o "
                 L"que deve sair.";
    }
    return sheet;
}

// Onde a importação grava um arquivo (a pasta de dados do usuário).
std::wstring ImportedListPath(PCWSTR file) {
    return ListPaths(file).front();
}

// As listas relidas agora (depois de importar ou remover).
void ReloadWordLists() {
    {
        std::lock_guard guard(g_listsRefreshLock);
        g_listsCheckedAt = 0;
    }
    CurrentLists();
}

// Grava códigos ou substituições na pasta de dados, no formato que o app lê.
bool SaveSheet(const Sheet& sheet, std::wstring* error) {
    const bool codes = sheet.kind == SheetKind::Codes;
    std::wstring body = codes ? L"Codigo;Descricao\r\n"
                              : L"# Substituições importadas: o que a transcrição escreve;o que "
                                L"deve sair\r\n";
    for (const auto& [from, to] : sheet.rows) {
        body += from + L";" + to + L"\r\n";
    }
    const std::wstring path = ImportedListPath(codes ? kProgramsFile : kReplacementsFile);
    CreateDirectory(path.substr(0, path.rfind(L'\\')).c_str(), nullptr);
    const std::string bytes = "\xEF\xBB\xBF" + WideToUtf8(body);
    HANDLE file = CreateFile(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                             FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD written = 0;
    const bool ok = file != INVALID_HANDLE_VALUE &&
                    WriteFile(file, bytes.data(), (DWORD)bytes.size(), &written, nullptr) &&
                    written == bytes.size();
    if (file != INVALID_HANDLE_VALUE) {
        CloseHandle(file);
    }
    if (!ok) {
        *error = L"Não foi possível gravar em " + path + L".";
        return false;
    }
    Log(L"Imported %u %s", (unsigned)sheet.rows.size(), codes ? L"codes" : L"replacements");
    ReloadWordLists();
    return true;
}

// "Remover": apaga a lista importada (a de ao lado do .exe, se houver, fica).
void RemoveImportedList(PCWSTR file) {
    DeleteFile(ImportedListPath(file).c_str());
    Log(L"Imported list removed");
    ReloadWordLists();
}
