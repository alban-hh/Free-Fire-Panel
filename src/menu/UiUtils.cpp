#include "UiUtils.h"

namespace menu {

bool IsChecked(HWND parent, int id) {
    return parent && SendMessageW(GetDlgItem(parent, id), BM_GETCHECK, 0, 0) == BST_CHECKED;
}

void SetChecked(HWND parent, int id, bool checked) {
    if (parent) SendMessageW(GetDlgItem(parent, id), BM_SETCHECK, checked ? BST_CHECKED : BST_UNCHECKED, 0);
}

void SetTextIfChanged(HWND control, const std::wstring& text) {
    if (!control) return;
    wchar_t current[2048]{};
    GetWindowTextW(control, current, 2048);
    if (text != current) SetWindowTextW(control, text.c_str());
}

std::wstring Utf8ToWide(const char* text) {
    if (!text || !text[0]) return L"";
    const int size = MultiByteToWideChar(CP_UTF8, 0, text, -1, nullptr, 0);
    if (size <= 1) return L"";
    std::wstring result(static_cast<size_t>(size), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text, -1, result.data(), size);
    result.resize(static_cast<size_t>(size - 1));
    return result;
}

}
