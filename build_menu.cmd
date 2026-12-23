@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist bin mkdir bin
rc /nologo /fo bin\FFMenu.res src\FFMenu.rc
if errorlevel 1 exit /b %errorlevel%
cl /nologo /std:c++17 /EHsc /O2 /MT /utf-8 /D_CRT_SECURE_NO_WARNINGS ^
  src\FFMenu.cpp bin\FFMenu.res /I src /Fe:bin\FFMenu.exe /Fo:bin\ ^
  /link /SUBSYSTEM:WINDOWS /OUT:bin\FFMenu.exe /MANIFEST:NO ^
  user32.lib gdi32.lib psapi.lib advapi32.lib
if errorlevel 1 exit /b %errorlevel%
echo Built bin\FFMenu.exe
