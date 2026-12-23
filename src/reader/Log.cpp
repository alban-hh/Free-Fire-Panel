#include "Log.h"

#include <cstdarg>
#include <cwchar>
#include <cstdio>
#include <cstring>

namespace {

wchar_t g_logPath[MAX_PATH]{};

void AppendLine(const char* text) {
    HANDLE file = CreateFileW(g_logPath[0] ? g_logPath : L"ffreader.log",
                              FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(file, text, static_cast<DWORD>(std::strlen(text)), &written, nullptr);
    WriteFile(file, "\n", 1, &written, nullptr);
    CloseHandle(file);
}

}

namespace reader {

void InitLog(HMODULE module) {
    if (!GetModuleFileNameW(module, g_logPath, MAX_PATH)) {
        g_logPath[0] = 0;
        return;
    }
    wchar_t* slash = std::wcsrchr(g_logPath, L'\\');
    if (!slash) {
        g_logPath[0] = 0;
        return;
    }
    const size_t used = static_cast<size_t>(slash - g_logPath) + 1;
    const wchar_t suffix[] = L"ffreader.log";
    if (used + (sizeof(suffix) / sizeof(suffix[0])) > MAX_PATH) {
        g_logPath[0] = 0;
        return;
    }
    std::memcpy(g_logPath + used, suffix, sizeof(suffix));
}

void Logf(const char* format, ...) {
    char buffer[1536]{};
    int prefix = std::snprintf(buffer, sizeof(buffer), "[%llu] ",
                              static_cast<unsigned long long>(GetTickCount64()));
    if (prefix < 0) return;
    if (prefix >= static_cast<int>(sizeof(buffer))) prefix = sizeof(buffer) - 1;
    va_list args;
    va_start(args, format);
    std::vsnprintf(buffer + prefix, sizeof(buffer) - static_cast<size_t>(prefix), format, args);
    va_end(args);
    AppendLine(buffer);
}

}
