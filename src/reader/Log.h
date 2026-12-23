#pragma once

#include <windows.h>

namespace reader {

void InitLog(HMODULE module);
void Logf(const char* format, ...);

}
