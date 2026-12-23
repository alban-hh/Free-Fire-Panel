#include "shared.h"
#include "adb.h"

#include <Windows.h>
#include <CommCtrl.h>
#include <TlHelp32.h>

#include <algorithm>
#include <filesystem>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace {

constexpr int idStart = 100;
constexpr int idEnabled = 101;
constexpr int idBoxes = 102;
constexpr int idSkeleton = 103;
constexpr int idHealth = 104;
constexpr int idLines = 105;
constexpr int idVisible = 106;
constexpr int idDistance = 107;
constexpr int idHeartbeat = 200;

HWND g_window = nullptr;
HWND g_status = nullptr;
HWND g_distance = nullptr;
shared::Bridge* g_bridge = nullptr;
HANDLE g_mapping = nullptr;
bool g_busy = false;
bool g_injected = false;

void Status(const std::wstring& text) {
    if (g_status) SetWindowTextW(g_status, text.c_str());
}

DWORD FindProcess(const wchar_t* name) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W entry{sizeof(entry)};
    DWORD result = 0;
    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (_wcsicmp(entry.szExeFile, name) == 0) { result = entry.th32ProcessID; break; }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return result;
}

struct PipeSet {
    HANDLE inputRead{}, inputWrite{}, outputRead{}, outputWrite{};
    ~PipeSet() {
        for (HANDLE handle : {inputRead, inputWrite, outputRead, outputWrite}) if (handle) CloseHandle(handle);
    }
};

std::string ReadModuleMaps(const std::filesystem::path& adbPath) {
    PipeSet pipes;
    SECURITY_ATTRIBUTES security{sizeof(security), nullptr, TRUE};
    if (!CreatePipe(&pipes.outputRead, &pipes.outputWrite, &security, 0) ||
        !CreatePipe(&pipes.inputRead, &pipes.inputWrite, &security, 0)) return {};
    SetHandleInformation(pipes.outputRead, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(pipes.inputWrite, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW startup{sizeof(startup)};
    startup.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_HIDE;
    startup.hStdInput = pipes.inputRead;
    startup.hStdOutput = pipes.outputWrite;
    startup.hStdError = pipes.outputWrite;
    PROCESS_INFORMATION process{};

    std::wstring command = L"\"" + adbPath.wstring() +
        L"\" shell \"/boot/android/android/system/xbin/bstk/su\"";
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW,
                        nullptr, adbPath.parent_path().c_str(), &startup, &process)) return {};

    CloseHandle(process.hThread);
    const std::string input = "dumpsys package com.dts.freefireth | grep versionCode\n"
        "cat /proc/$(pidof com.dts.freefireth)/maps | grep libil2cpp.so\nexit\n";
    DWORD written = 0;
    WriteFile(pipes.inputWrite, input.data(), static_cast<DWORD>(input.size()), &written, nullptr);
    CloseHandle(pipes.inputWrite); pipes.inputWrite = nullptr;
    CloseHandle(pipes.outputWrite); pipes.outputWrite = nullptr;

    std::string output;
    std::thread reader([&] {
        char buffer[2048];
        DWORD read = 0;
        while (ReadFile(pipes.outputRead, buffer, sizeof(buffer), &read, nullptr) && read) {
            output.append(buffer, read);
            if (output.size() > 4 * 1024 * 1024) break;
        }
    });
    if (WaitForSingleObject(process.hProcess, 10000) != WAIT_OBJECT_0) TerminateProcess(process.hProcess, 1);
    reader.join();
    CloseHandle(process.hProcess);
    return output;
}

bool Inject(DWORD pid, const std::filesystem::path& dll, std::wstring& error) {
    HANDLE process = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION |
        PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ, FALSE, pid);
    if (!process) { error = L"OpenProcess failed. Run this loader as Administrator."; return false; }

    const std::wstring path = std::filesystem::absolute(dll).wstring();
    const SIZE_T bytes = (path.size() + 1) * sizeof(wchar_t);
    void* remote = VirtualAllocEx(process, nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!remote) { CloseHandle(process); error = L"VirtualAllocEx failed"; return false; }

    bool ok = WriteProcessMemory(process, remote, path.c_str(), bytes, nullptr) != 0;
    bool remoteBusy = false;
    if (ok) {
        const auto loadLibrary = reinterpret_cast<LPTHREAD_START_ROUTINE>(
            GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"));
        HANDLE thread = CreateRemoteThread(process, nullptr, 0, loadLibrary, remote, 0, nullptr);
        if (thread) {
            const DWORD wait = WaitForSingleObject(thread, 10000);
            if (wait == WAIT_OBJECT_0) {
                DWORD result = 0;
                ok = GetExitCodeThread(thread, &result) && result != STILL_ACTIVE && result != 0;
            } else {
                ok = false;
                remoteBusy = true; // never free a path LoadLibraryW may still be reading
            }
            CloseHandle(thread);
        } else ok = false;
    }
    if (!remoteBusy) VirtualFreeEx(process, remote, 0, MEM_RELEASE);
    CloseHandle(process);
    if (!ok) error = L"DLL injection failed. Check the game/emulator and DLL build.";
    return ok;
}

void Start() {
    if (g_busy || g_injected) return;
    g_busy = true;
    EnableWindow(GetDlgItem(g_window, idStart), FALSE);
    Status(L"Looking for HD-Player.exe...");

    const DWORD pid = FindProcess(L"HD-Player.exe");
    if (!pid) { Status(L"MSI/BlueStacks is not running."); g_busy = false; EnableWindow(GetDlgItem(g_window, idStart), TRUE); return; }

    HANDLE query = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    wchar_t image[32768]{};
    DWORD imageSize = static_cast<DWORD>(std::size(image));
    const bool gotImage = query && QueryFullProcessImageNameW(query, 0, image, &imageSize);
    if (query) CloseHandle(query);
    if (!gotImage) { Status(L"Could not locate HD-Adb.exe."); g_busy = false; EnableWindow(GetDlgItem(g_window, idStart), TRUE); return; }

    const auto emulatorDir = std::filesystem::path(image).parent_path();
    Status(L"Reading libil2cpp.so base through BlueStacks ADB/root...");
    const std::string adbOutput = ReadModuleMaps(emulatorDir / L"HD-Adb.exe");
    if (!adb::HasExpectedBuild(adbOutput)) {
        Status(L"Game build is not Matrix build 2019121489. Injection blocked for safety.");
        g_busy = false; EnableWindow(GetDlgItem(g_window, idStart), TRUE); return;
    }
    const std::uint32_t base = adb::ParseModuleBase(adbOutput);
    if (!base) {
        Status(L"Need Free Fire Normal 32-bit, Android root, and libil2cpp.so in /lib/arm/.");
        g_busy = false; EnableWindow(GetDlgItem(g_window, idStart), TRUE); return;
    }

    wchar_t ownPath[32768]{};
    GetModuleFileNameW(nullptr, ownPath, static_cast<DWORD>(std::size(ownPath)));
    const auto dll = std::filesystem::path(ownPath).parent_path() / L"MsiEsp.dll";
    if (!std::filesystem::exists(dll)) { Status(L"MsiEsp.dll is missing next to the loader."); g_busy = false; EnableWindow(GetDlgItem(g_window, idStart), TRUE); return; }

    g_bridge->il2cppBase = base;
    g_bridge->stage = 0;
    g_bridge->readerReady = 0;
    g_bridge->heartbeatMs = GetTickCount64();
    Status(L"Injecting MsiEsp.dll...");
    std::wstring error;
    if (!Inject(pid, dll, error)) Status(error);
    else {
        g_injected = true;
        SetDlgItemTextW(g_window, idStart, L"Injected - close loader to stop ESP");
        EnableWindow(GetDlgItem(g_window, idStart), FALSE);
        Status(L"Injected. Waiting for the VM reader...");
    }
    g_busy = false;
    if (!g_injected) EnableWindow(GetDlgItem(g_window, idStart), TRUE);
}

HWND Check(int id, const wchar_t* text, int x, int y, bool checked = true) {
    HWND control = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
        x, y, 280, 26, g_window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    SendMessageW(control, BM_SETCHECK, checked ? BST_CHECKED : BST_UNCHECKED, 0);
    return control;
}

void SaveControls() {
    g_bridge->espEnabled = SendDlgItemMessageW(g_window, idEnabled, BM_GETCHECK, 0, 0) == BST_CHECKED;
    g_bridge->boxes = SendDlgItemMessageW(g_window, idBoxes, BM_GETCHECK, 0, 0) == BST_CHECKED;
    g_bridge->skeleton = SendDlgItemMessageW(g_window, idSkeleton, BM_GETCHECK, 0, 0) == BST_CHECKED;
    g_bridge->healthBars = SendDlgItemMessageW(g_window, idHealth, BM_GETCHECK, 0, 0) == BST_CHECKED;
    g_bridge->snaplines = SendDlgItemMessageW(g_window, idLines, BM_GETCHECK, 0, 0) == BST_CHECKED;
    g_bridge->visibleOnly = SendDlgItemMessageW(g_window, idVisible, BM_GETCHECK, 0, 0) == BST_CHECKED;
    g_bridge->maxDistance = static_cast<float>(SendMessageW(g_distance, TBM_GETPOS, 0, 0));
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_COMMAND) {
        const int id = LOWORD(wParam);
        if (id == idStart) Start();
        else if (HIWORD(wParam) == BN_CLICKED || HIWORD(wParam) == CBN_SELCHANGE) SaveControls();
    } else if (message == WM_HSCROLL) {
        SaveControls();
    } else if (message == WM_TIMER && wParam == idHeartbeat) {
        g_bridge->heartbeatMs = GetTickCount64();
        if (g_bridge->stage == shared::stageReading) {
            Status(L"ESP active | players read: " + std::to_wstring(g_bridge->playersRead));
        } else if (g_bridge->stage == shared::stageError) Status(L"VM reader failed. Check BlueStacks version and restart it.");
    } else if (message == WM_DESTROY) {
        g_bridge->exitRequested = 1;
        PostQuitMessage(0);
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    INITCOMMONCONTROLSEX common{sizeof(common), ICC_BAR_CLASSES};
    InitCommonControlsEx(&common);

    g_mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
        sizeof(shared::Bridge), shared::kBridgeName);
    if (!g_mapping || GetLastError() == ERROR_ALREADY_EXISTS) {
        MessageBoxW(nullptr, L"The ESP loader is already running.", L"MSI ESP", MB_ICONERROR);
        return 1;
    }
    g_bridge = static_cast<shared::Bridge*>(MapViewOfFile(g_mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(shared::Bridge)));
    if (!g_bridge) return 1;
    *g_bridge = {};
    g_bridge->magic = shared::kMagic;
    g_bridge->version = shared::kVersion;
    g_bridge->profile = shared::kProfileNormal32;
    g_bridge->espEnabled = g_bridge->boxes = g_bridge->skeleton = g_bridge->healthBars = 1;
    g_bridge->maxDistance = 200.f;
    g_bridge->heartbeatMs = GetTickCount64();

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"MsiEspLoaderWindow";
    RegisterClassExW(&wc);
    g_window = CreateWindowExW(0, wc.lpszClassName, L"MSI External Menu - Matrix Style",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 430, 470, nullptr, nullptr, instance, nullptr);

    CreateWindowExW(0, L"STATIC", L"Free Fire Normal 32-bit | build 2019121489",
        WS_CHILD | WS_VISIBLE, 20, 16, 370, 24, g_window, nullptr, nullptr, nullptr);
    CreateWindowExW(0, L"BUTTON", L"Find game + inject ESP DLL", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        20, 48, 370, 36, g_window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(idStart)), nullptr, nullptr);
    Check(idEnabled, L"Enable ESP", 20, 100);
    Check(idBoxes, L"Boxes", 20, 132);
    Check(idSkeleton, L"Skeleton", 20, 164);
    Check(idHealth, L"Health bars", 20, 196);
    Check(idLines, L"Snaplines", 20, 228, false);
    Check(idVisible, L"Visible enemies only", 20, 260, false);
    CreateWindowExW(0, L"STATIC", L"Maximum distance (50-300)",
        WS_CHILD | WS_VISIBLE, 20, 298, 370, 22, g_window, nullptr, nullptr, nullptr);
    g_distance = CreateWindowExW(0, TRACKBAR_CLASSW, L"", WS_CHILD | WS_VISIBLE | TBS_HORZ,
        20, 324, 370, 32, g_window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(idDistance)), nullptr, nullptr);
    SendMessageW(g_distance, TBM_SETRANGE, TRUE, MAKELONG(50, 300));
    SendMessageW(g_distance, TBM_SETPOS, TRUE, 200);
    g_status = CreateWindowExW(0, L"STATIC", L"Open Free Fire in a match, then inject.",
        WS_CHILD | WS_VISIBLE | SS_LEFT, 20, 368, 370, 42, g_window, nullptr, nullptr, nullptr);

    ShowWindow(g_window, show);
    SetTimer(g_window, idHeartbeat, 500, nullptr);
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    UnmapViewOfFile(g_bridge);
    CloseHandle(g_mapping);
    return 0;
}
