// plataforma.h: o que o app precisa do Windows fora da interface.
//
//   - Identidade: APP_ID (classes de janela, instância única) e APP_VERSION.
//   - Log técnico: %LOCALAPPDATA%\AIVoiceTyping\log.txt (nunca o texto ditado).
//   - Armazenamento: registro do usuário, HKCU\Software\AIVoiceTyping
//     (configuração em JSON e as chaves de API criptografadas com DPAPI).
//   - Iniciar com o Windows: HKCU\...\CurrentVersion\Run.
//   - Sair: g_quitEvent, sinalizado pelo item "Sair" da bandeja.

#pragma once

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <cwchar>

#define APP_ID L"ai-voice-typing"
#define APP_VERSION L"1.1.0"

namespace platform {

inline constexpr PCWSTR kRegKey = L"Software\\AIVoiceTyping";
inline constexpr PCWSTR kRunKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
inline constexpr PCWSTR kRunValue = L"AIVoiceTyping";

// Sinalizado pelo item "Sair" da bandeja: o wWinMain encerra o app.
inline HANDLE g_quitEvent = nullptr;

inline SRWLOCK g_logFileLock = SRWLOCK_INIT;
inline HANDLE g_logFile = INVALID_HANDLE_VALUE;

// %LOCALAPPDATA%\AIVoiceTyping (criada se não existir).
inline bool DataFolder(WCHAR (&path)[MAX_PATH]) {
    const DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", path, MAX_PATH);
    if (!n || n >= MAX_PATH - 32) {
        return false;
    }
    wcscat_s(path, L"\\AIVoiceTyping");
    CreateDirectoryW(path, nullptr);
    return true;
}

// O log é recriado a cada início (não cresce para sempre).
inline void OpenLogFile() {
    WCHAR path[MAX_PATH];
    if (!DataFolder(path)) {
        return;
    }
    wcscat_s(path, L"\\log.txt");
    g_logFile = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS,
                            FILE_ATTRIBUTE_NORMAL, nullptr);
    if (g_logFile != INVALID_HANDLE_VALUE) {
        DWORD written;
        const BYTE bom[] = {0xEF, 0xBB, 0xBF};
        WriteFile(g_logFile, bom, sizeof(bom), &written, nullptr);
    }
}

// "Iniciar com o Windows": um valor em HKCU\...\Run com o caminho deste .exe.
inline bool AutostartEnabled() {
    return RegGetValueW(HKEY_CURRENT_USER, kRunKey, kRunValue, RRF_RT_REG_SZ, nullptr, nullptr,
                        nullptr) == ERROR_SUCCESS;
}

inline void SetAutostart(bool on) {
    if (!on) {
        RegDeleteKeyValueW(HKEY_CURRENT_USER, kRunKey, kRunValue);
        return;
    }
    WCHAR exe[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (!n || n == MAX_PATH) {
        return;
    }
    WCHAR command[MAX_PATH + 3];
    swprintf_s(command, L"\"%s\"", exe);
    RegSetKeyValueW(HKEY_CURRENT_USER, kRunKey, kRunValue, REG_SZ, command,
                    (DWORD)((wcslen(command) + 1) * sizeof(WCHAR)));
}

}  // namespace platform

// Uma linha no log técnico (arquivo e OutputDebugString). Use Log(), que
// também guarda as últimas linhas na memória para o relatório de problema.
inline void PlatformLog(PCWSTR format, ...) {
    WCHAR line[1100];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(line, _TRUNCATE, format, args);
    va_end(args);
    OutputDebugStringW(line);
    OutputDebugStringW(L"\n");
    AcquireSRWLockExclusive(&platform::g_logFileLock);
    if (platform::g_logFile != INVALID_HANDLE_VALUE) {
        char utf8[4096];
        const int len = WideCharToMultiByte(CP_UTF8, 0, line, -1, utf8, sizeof(utf8) - 2,
                                            nullptr, nullptr);
        if (len > 0) {
            utf8[len - 1] = '\r';
            utf8[len] = '\n';
            DWORD written;
            WriteFile(platform::g_logFile, utf8, (DWORD)len + 1, &written, nullptr);
        }
    }
    ReleaseSRWLockExclusive(&platform::g_logFileLock);
}

////////////////////////////////////////////////////////////////////////////////
// Armazenamento no registro (HKCU\Software\AIVoiceTyping)

// Retorna o número de caracteres lidos (sem o terminador); 0 se não existe.
inline size_t StorageGetString(PCWSTR name, PWSTR buffer, size_t bufferChars) {
    if (!bufferChars) {
        return 0;
    }
    buffer[0] = L'\0';
    DWORD bytes = (DWORD)(bufferChars * sizeof(WCHAR));
    if (RegGetValueW(HKEY_CURRENT_USER, platform::kRegKey, name, RRF_RT_REG_SZ, nullptr, buffer,
                     &bytes) != ERROR_SUCCESS) {
        buffer[0] = L'\0';
        return 0;
    }
    return wcsnlen(buffer, bufferChars);
}

inline BOOL StorageSetString(PCWSTR name, PCWSTR value) {
    return RegSetKeyValueW(HKEY_CURRENT_USER, platform::kRegKey, name, REG_SZ, value,
                           (DWORD)((wcslen(value) + 1) * sizeof(WCHAR))) == ERROR_SUCCESS;
}

// Retorna o número de bytes lidos; 0 se não existe ou não cabe.
inline size_t StorageGetBinary(PCWSTR name, void* buffer, size_t bufferSize) {
    DWORD bytes = (DWORD)bufferSize;
    if (RegGetValueW(HKEY_CURRENT_USER, platform::kRegKey, name, RRF_RT_REG_BINARY, nullptr,
                     buffer, &bytes) != ERROR_SUCCESS) {
        return 0;
    }
    return bytes;
}

inline BOOL StorageSetBinary(PCWSTR name, const void* buffer, size_t bufferSize) {
    return RegSetKeyValueW(HKEY_CURRENT_USER, platform::kRegKey, name, REG_BINARY, buffer,
                           (DWORD)bufferSize) == ERROR_SUCCESS;
}

inline BOOL StorageDelete(PCWSTR name) {
    const LSTATUS status = RegDeleteKeyValueW(HKEY_CURRENT_USER, platform::kRegKey, name);
    return status == ERROR_SUCCESS || status == ERROR_FILE_NOT_FOUND;
}
