// AI Voice Typing: ditado por voz com IA em qualquer app do Windows.
//
// Aperte o atalho, fale, e o texto é transcrito, ajustado pela IA no estilo
// escolhido, corrigido (substituições e códigos de programa) e colado onde
// está o cursor.
//
// Como o código está organizado (um único .cpp, compilado pelo build.bat, que
// inclui as partes abaixo nesta ordem: cada parte usa o que veio antes):
//   plataforma.h                   log, registro, iniciar com o Windows
//   01_base.h                      includes, constantes, log, texto e JSON
//   02_listas_equipe.h             listas importadas: catálogo de códigos e substituições (programas.csv, substituicoes.csv)
//   03_estilos_e_prompts.h         estilos (Natural, Profissional, Prompt...), prompts da IA e limpeza do texto
//   04_app_de_destino.h            em qual app o texto vai ser colado (nomes, apps web, estilo por app)
//   05_configuracao.h              a configuração do usuário (Config) e os modelos candidatos da Groq
//   06_texto_ao_vivo.h             alinhar o texto ao vivo enquanto a pessoa fala
//   07_audio.h                     áudio: corte de silêncio, filtro de vozes ao redor, volume e WAV
//   08_atalhos.h                   atalhos de teclado
//   09_https.h                     requisições HTTPS e erros dos provedores
//   10_provedores.h                chaves de API (DPAPI), provedores de voz e texto, gravação da configuração
//   11_microfone.h                 configurações de gravação e o microfone (WASAPI)
//   12_area_de_transferencia.h     área de transferência, seleção e colar
//   13_estado_da_capsula.h         estado da cápsula, compartilhado entre as threads
//   14_processamento.h             processamento de um ditado: transcrição, IA, substituições e colar
//   15_previa_ao_vivo.h            prévia ao vivo enquanto a pessoa fala
//   16_controle.h                  fila de controle: iniciar, parar e cancelar ditados
//   17_bandeiras.h                 bandeiras dos idiomas (desenhos SVG)
//   18_janela_capsula.h            a cápsula flutuante e o cartão de resultado
//   19_janela_configuracoes.h      a janela de configurações (todas as páginas e o assistente inicial)
//   20_bandeja.h                   o ícone perto do relógio e o menu dele
//   21_inicio_e_fim.h              thread da interface, início e encerramento do app
//   22_traducoes.h                 textos da interface em todos os idiomas
//   23_reuniao.h                   modo reunião: transcrição da reunião e ata
//   app.cpp (este)                 ponto de entrada (wWinMain)

#include "plataforma.h"

#include "01_base.h"
#include "02_listas_equipe.h"
#include "03_estilos_e_prompts.h"
#include "04_app_de_destino.h"
#include "05_configuracao.h"
#include "06_texto_ao_vivo.h"
#include "07_audio.h"
#include "08_atalhos.h"
#include "09_https.h"
#include "10_provedores.h"
#include "11_microfone.h"
#include "12_area_de_transferencia.h"
#include "13_estado_da_capsula.h"
#include "14_processamento.h"
#include "15_previa_ao_vivo.h"
#include "16_controle.h"
#include "17_bandeiras.h"
#include "18_janela_capsula.h"
#include "19_janela_configuracoes.h"
#include "20_bandeja.h"
#include "21_inicio_e_fim.h"
#include "22_traducoes.h"
#include "23_reuniao.h"

////////////////////////////////////////////////////////////////////////////////
// Ponto de entrada do .exe (substitui o processo "windhawk.exe -tool-mod").
//
// Faz o mesmo que o Windhawk fazia: uma instância só, AppInit ao
// abrir e AppShutdown ao fechar (item "Sair" da bandeja).

// "AIVoiceTyping.exe --export-icon app.ico": grava o ícone do app (o mesmo
// desenho da bandeja) num .ico, que o build.bat põe no .exe.
bool ExportIconFile(PCWSTR path) {
    const int sizes[] = {16, 20, 24, 32, 40, 48, 64, 256};
    std::vector<std::string> images;
    for (const int size : sizes) {
        HICON icon = MakeMarkIcon(size);
        ICONINFO info{};
        if (!icon || !GetIconInfo(icon, &info)) {
            return false;
        }
        BITMAPINFOHEADER header{sizeof(header)};
        header.biWidth = size;
        header.biHeight = size;  // De baixo para cima, como o .ico guarda.
        header.biPlanes = 1;
        header.biBitCount = 32;
        header.biCompression = BI_RGB;
        std::string pixels((size_t)size * size * 4, '\0');
        HDC dc = GetDC(nullptr);
        const int lines = GetDIBits(dc, info.hbmColor, 0, size, pixels.data(),
                                    (BITMAPINFO*)&header, DIB_RGB_COLORS);
        ReleaseDC(nullptr, dc);
        DeleteObject(info.hbmColor);
        DeleteObject(info.hbmMask);
        DestroyIcon(icon);
        if (lines != size) {
            return false;
        }
        header.biHeight = size * 2;  // Cor + máscara (vazia: vale o alfa).
        header.biSizeImage = 0;
        std::string image((const char*)&header, sizeof(header));
        image += pixels;
        image += std::string((size_t)((size + 31) / 32 * 4) * size, '\0');
        images.push_back(std::move(image));
    }
    std::string file;
    auto put16 = [&](WORD v) { file.append((const char*)&v, 2); };
    auto put32 = [&](DWORD v) { file.append((const char*)&v, 4); };
    put16(0);
    put16(1);
    put16((WORD)images.size());
    DWORD offset = 6 + 16 * (DWORD)images.size();
    for (size_t i = 0; i < images.size(); i++) {
        file += (char)(sizes[i] >= 256 ? 0 : sizes[i]);
        file += (char)(sizes[i] >= 256 ? 0 : sizes[i]);
        file += '\0';
        file += '\0';
        put16(1);
        put16(32);
        put32((DWORD)images[i].size());
        put32(offset);
        offset += (DWORD)images[i].size();
    }
    for (const std::string& image : images) {
        file += image;
    }
    HANDLE out = CreateFile(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                            FILE_ATTRIBUTE_NORMAL, nullptr);
    if (out == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    const bool ok = WriteFile(out, file.data(), (DWORD)file.size(), &written, nullptr) &&
                    written == file.size();
    CloseHandle(out);
    return ok;
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv && argc == 3 && wcscmp(argv[1], L"--export-icon") == 0) {
        const bool ok = ExportIconFile(argv[2]);
        LocalFree(argv);
        return ok ? 0 : 1;
    }
    if (argv) {
        LocalFree(argv);
    }

    HANDLE instance = CreateMutexW(nullptr, TRUE, L"Local\\AIVoiceTyping_" APP_ID);
    if (!instance || GetLastError() == ERROR_ALREADY_EXISTS) {
        // Já está rodando: abre a janela de configurações dele (permitindo
        // que ela venha para a frente, já que quem clicou foi o usuário).
        if (const HWND running = FindWindowW(kOverlayClass, nullptr)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(running, &pid);
            AllowSetForegroundWindow(pid);
            PostMessageW(running, WM_APP_OPEN_SETTINGS, 0, 0);
            return 0;
        }
        MessageBoxW(nullptr,
                    T(L"AI Voice Typing is already running (notification area icon).",
                      L"A Digitação por Voz com IA já está aberta (ícone perto do relógio)."),
                    L"AI Voice Typing", MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    platform::OpenLogFile();
    platform::g_quitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!platform::g_quitEvent || !AppInit()) {
        MessageBoxW(nullptr, L"AI Voice Typing failed to start. See log.txt in %LOCALAPPDATA%\\AIVoiceTyping.",
                    L"AI Voice Typing", MB_OK | MB_ICONERROR);
        return 1;
    }
    Log(L"Started (standalone %s)", APP_VERSION);

    // Até o usuário escolher "Sair" ou a interface terminar por conta própria.
    HANDLE waits[] = {platform::g_quitEvent, g_uiThread};
    WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE, INFINITE);

    AppShutdown();
    CloseHandle(platform::g_quitEvent);
    ReleaseMutex(instance);
    CloseHandle(instance);
    return 0;
}

