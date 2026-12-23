@echo off
setlocal
cd /d "%~dp0"

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b %errorlevel%

if exist build rd /s /q build
if not exist bin mkdir bin
mkdir build

rc /nologo /i src\menu /fo build\FFMenu.res src\menu\FFMenu.rc
if errorlevel 1 exit /b %errorlevel%

cl /nologo /std:c++17 /EHsc /O2 /MT /W3 /utf-8 /DUNICODE /D_UNICODE /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS ^
  src\menu\main.cpp src\menu\App.cpp src\menu\Injector.cpp src\menu\Overlay.cpp ^
  src\menu\SharedClient.cpp src\menu\UiUtils.cpp build\FFMenu.res ^
  /I src /Fo:build\ /Fe:bin\BaniRegedit.exe ^
  /link /SUBSYSTEM:WINDOWS /OUT:bin\BaniRegedit.exe /MANIFEST:NO ^
  user32.lib gdi32.lib psapi.lib advapi32.lib winmm.lib
if errorlevel 1 exit /b %errorlevel%

mt /nologo /manifest src\menu\FFMenu.manifest /outputresource:bin\BaniRegedit.exe;1
if errorlevel 1 exit /b %errorlevel%

cl /nologo /std:c++17 /EHsc /O2 /MD /W3 /LD /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /D_CRT_SECURE_NO_WARNINGS ^
  src\reader\dllmain.cpp src\reader\Worker.cpp src\reader\Memory.cpp src\reader\GameReader.cpp ^
  src\reader\SharedWriter.cpp src\reader\Aimbot.cpp src\reader\Log.cpp ^
  src\MinHook\src\hook.c src\MinHook\src\buffer.c src\MinHook\src\trampoline.c ^
  src\MinHook\src\HDE\hde32.c src\MinHook\src\HDE\hde64.c ^
  /I src /I src\MinHook\include /Fo:build\ /Fe:bin\FFReader.dll ^
  /link /OUT:bin\FFReader.dll user32.lib
if errorlevel 1 exit /b %errorlevel%

cl /nologo /std:c++17 /EHsc /O2 /MT /W3 /LD /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN ^
  src\menu\BridgeDll.cpp /Fo:build\BridgeDll.obj /Fe:bin\FFBridge.dll ^
  /link /OUT:bin\FFBridge.dll /MANIFEST:NO
if errorlevel 1 exit /b %errorlevel%

echo Built bin\BaniRegedit.exe, bin\FFReader.dll and bin\FFBridge.dll
