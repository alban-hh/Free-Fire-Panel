#pragma once

#include <windows.h>

namespace menu {

bool InjectLibrary(DWORD processId, const wchar_t* dllPath, DWORD& errorCode, int& stage);

}
