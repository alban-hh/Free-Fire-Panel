@echo off
setlocal
cd /d "%~dp0"

for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS (
  echo Visual Studio with C++ x64 tools was not found.
  exit /b 1
)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1

if not exist build mkdir build

echo [1/3] Building offline tests...
cl.exe /nologo /EHsc /std:c++20 /W4 /O2 /MD src\tests.cpp /link /OUT:build\tests.exe
if errorlevel 1 exit /b 1
build\tests.exe
if errorlevel 1 exit /b 1

echo [2/3] Building injected ESP DLL...
cl.exe /LD /nologo /EHsc /std:c++20 /W4 /O2 /MD /DUNICODE /D_UNICODE ^
  /Isrc /Ithird_party\minhook\include ^
  src\dllmain.cpp src\memory.cpp src\game.cpp src\overlay.cpp ^
  third_party\minhook\src\hook.c third_party\minhook\src\buffer.c third_party\minhook\src\trampoline.c ^
  third_party\minhook\src\HDE\hde32.c third_party\minhook\src\HDE\hde64.c ^
  /link /OUT:build\MsiEsp.dll user32.lib gdi32.lib
if errorlevel 1 exit /b 1
if /i "%~1"=="dll" exit /b 0

echo [3/3] Building external menu and injector...
cl.exe /nologo /EHsc /std:c++20 /W4 /O2 /MD /DUNICODE /D_UNICODE ^
  src\loader.cpp /link /OUT:build\MsiEspLoader.exe /MANIFEST:EMBED "/MANIFESTUAC:level='requireAdministrator' uiAccess='false'" comctl32.lib user32.lib
if errorlevel 1 exit /b 1

echo Build complete: build\MsiEspLoader.exe and build\MsiEsp.dll
exit /b 0
