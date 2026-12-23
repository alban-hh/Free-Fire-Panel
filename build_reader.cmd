@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist bin mkdir bin
cl /nologo /std:c++17 /EHsc /O2 /MD /LD /utf-8 /D_CRT_SECURE_NO_WARNINGS ^
  src\FFReader.cpp ^
  src\MinHook\src\hook.c ^
  src\MinHook\src\buffer.c ^
  src\MinHook\src\trampoline.c ^
  src\MinHook\src\HDE\hde32.c ^
  src\MinHook\src\HDE\hde64.c ^
  /I src /I src\MinHook\include /Fe:bin\FFReader.dll /Fo:bin\ ^
  /link /OUT:bin\FFReader.dll /MAP:bin\FFReader.map user32.lib
if errorlevel 1 exit /b %errorlevel%
echo Built bin\FFReader.dll
