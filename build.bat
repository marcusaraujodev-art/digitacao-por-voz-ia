@echo off
rem ===========================================================================
rem  Gera AIVoiceTyping.exe a partir de src\app.cpp (que inclui as partes em src\).
rem
rem  Precisa (uma vez so):
rem   1. llvm-mingw (o mesmo tipo de compilador que o Windhawk usa por dentro):
rem        winget install MartinStorsjo.LLVM-MinGW.UCRT
rem      ou baixe o zip "ucrt-x86_64" em github.com/mstorsjo/llvm-mingw/releases
rem      e aponte LLVM_MINGW para a pasta extraida.
rem   2. cppwinrt.exe (gera os headers winrt\*.h do efeito de vidro/acrilico):
rem        pacote NuGet "Microsoft.Windows.CppWinRT" (o .nupkg e um zip;
rem        o exe fica em bin\cppwinrt.exe). Aponte CPPWINRT para ele.
rem      So e usado na primeira vez: os headers ficam na pasta .\cppwinrt.
rem ===========================================================================
setlocal
cd /d "%~dp0"

set "CXX=clang++"
set "RC=llvm-windres"
if defined LLVM_MINGW (
  set "CXX=%LLVM_MINGW%\bin\clang++.exe"
  set "RC=%LLVM_MINGW%\bin\llvm-windres.exe"
)
if not defined CPPWINRT set "CPPWINRT=cppwinrt"

rem --- 1. Headers C++/WinRT (so na primeira vez) -----------------------------
if not exist "cppwinrt\winrt\base.h" (
  echo [1/3] Gerando headers C++/WinRT a partir do Windows instalado...
  "%CPPWINRT%" -in local -out cppwinrt
  if errorlevel 1 goto :fail
) else (
  echo [1/3] Headers C++/WinRT ja existem.
)

rem --- 2. Recursos (manifesto: DPI, estilos visuais, versao; icone) ---------
echo [2/3] Compilando recursos...
set "RCFLAGS="
if exist app.ico set "RCFLAGS=-DAPP_ICON"
"%RC%" %RCFLAGS% app.rc -O coff -o app.res.o
if errorlevel 1 goto :fail

rem --- 3. O programa ---------------------------------------------------------
echo [3/3] Compilando o app (pode levar 1-2 minutos)...
call :compile
if errorlevel 1 goto :fail

rem Primeira vez: o app desenha o proprio icone e e compilado de novo com ele.
if not exist app.ico (
  echo Gerando app.ico e incluindo no .exe...
  start "" /wait AIVoiceTyping.exe --export-icon app.ico
  if errorlevel 1 goto :fail
  "%RC%" -DAPP_ICON app.rc -O coff -o app.res.o
  if errorlevel 1 goto :fail
  call :compile
  if errorlevel 1 goto :fail
)

del app.res.o 2>nul
echo.
echo OK: AIVoiceTyping.exe gerado. Rode com duplo clique.
echo Listas e estilos da equipe: Configuracoes ^> Estilos ^> Importar planilha.
exit /b 0

:compile
"%CXX%" -std=c++23 -O2 ^
  -DUNICODE -D_UNICODE -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -D_WIN32_IE=0x0A00 ^
  -DNTDDI_VERSION=0x0A00000C -D__USE_MINGW_ANSI_STDIO=0 ^
  -I cppwinrt -I src -municode -mwindows ^
  src\app.cpp app.res.o -o AIVoiceTyping.exe ^
  -static -s ^
  -lwinhttp -ld2d1 -ldwrite -ldwmapi -lole32 -loleaut32 -luuid -lcomctl32 ^
  -lcrypt32 -lwinmm -lshcore -lruntimeobject -lgdi32 -luser32 -lshell32 ^
  -ladvapi32 -lversion -lshlwapi -lwindowscodecs -limm32
exit /b %errorlevel%

:fail
echo.
echo ERRO na compilacao (veja as mensagens acima).
exit /b 1
