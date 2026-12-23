#pragma once

#include <windows.h>
#include <string>

namespace menu {

bool IsChecked(HWND parent, int id);
void SetChecked(HWND parent, int id, bool checked);
void SetTextIfChanged(HWND control, const std::wstring& text);
std::wstring Utf8ToWide(const char* text);

}
