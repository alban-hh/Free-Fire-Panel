#include "App.h"
#include "Injector.h"
#include "MenuIds.h"
#include "UiUtils.h"
#include "Version.h"

#include <algorithm>
#include <cwchar>
#include <mmsystem.h>

namespace {

constexpr wchar_t MENU_CLASS[] = L"FFExternalMenuWindow";

const wchar_t* StateName(uint32_t state) {
    switch (state) {
    case ffx::STATE_STARTING: return L"Starting";
    case ffx::STATE_WAITING_VM: return L"Waiting for VM handle";
    case ffx::STATE_SCANNING: return L"Scanning for libil2cpp.so";
    case ffx::STATE_IN_LOBBY: return L"In lobby";
    case ffx::STATE_IN_MATCH: return L"In match";
    case ffx::STATE_ERROR: return L"Reader error";
    default: return L"Unknown";
    }
}

bool ProcessPathForPid(DWORD pid, wchar_t path[MAX_PATH]) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    DWORD size = MAX_PATH;
    const bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != 0;
    CloseHandle(process);
    return ok;
}

BOOL CALLBACK FindGameWindowProc(HWND window, LPARAM parameter) {
    wchar_t title[256]{};
    GetWindowTextW(window, title, 256);
    if (_wcsicmp(title, L"MSI App Player") != 0 || !IsWindowVisible(window)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    wchar_t path[MAX_PATH]{};
    if (pid && ProcessPathForPid(pid, path)) {
        const wchar_t* name = std::wcsrchr(path, L'\\');
        if (name && _wcsicmp(name + 1, L"HD-Player.exe") == 0) {
            *reinterpret_cast<HWND*>(parameter) = window;
            return FALSE;
        }
    }
    return TRUE;
}

HWND FindGameWindow() {
    HWND result = nullptr;
    EnumWindows(FindGameWindowProc, reinterpret_cast<LPARAM>(&result));
    return result;
}

HFONT MakeFont(int height, int weight) {
    return CreateFontW(height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                       DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

}

namespace menu {

int App::Run(HINSTANCE instance, int showCommand) {
    instance_ = instance;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wchar_t modulePath[MAX_PATH]{};
    GetModuleFileNameW(instance, modulePath, MAX_PATH);
    if (wchar_t* slash = std::wcsrchr(modulePath, L'\\')) {
        slash[1] = L'\0';
        std::swprintf(readerDll_, MAX_PATH, L"%sFFReader.dll", modulePath);
    }

    CreateFonts();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = MENU_CLASS;
    if (!RegisterClassExW(&wc)) {
        MessageBoxW(nullptr, L"Could not register the menu window.", L"Bani Regedit", MB_ICONERROR);
        DestroyFonts();
        return 1;
    }

    RECT rect{0, 0, 480, 428};
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    const DWORD exStyle = WS_EX_APPWINDOW | WS_EX_TOPMOST;
    AdjustWindowRectEx(&rect, style, FALSE, exStyle);
    HWND window = CreateWindowExW(exStyle, MENU_CLASS, L"Bani Regedit v" MOD_VERSION_WSTRING,
                                  style, CW_USEDEFAULT, CW_USEDEFAULT,
                                  rect.right - rect.left, rect.bottom - rect.top,
                                  nullptr, nullptr, instance, this);
    if (!window) {
        MessageBoxW(nullptr, L"Could not create the menu window.", L"Bani Regedit", MB_ICONERROR);
        DestroyFonts();
        return 1;
    }

    RegisterHotKey(window, HOTKEY_TOGGLE_ESP, 0, VK_F8);
    ShowWindow(window, showCommand);
    UpdateWindow(window);
    const bool timerPeriodSet = timeBeginPeriod(1) == TIMERR_NOERROR;
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (timerPeriodSet) timeEndPeriod(1);
    DestroyFonts();
    return static_cast<int>(message.wParam);
}

void App::CreateFonts() {
    fontBody_ = MakeFont(-16, FW_NORMAL);
    fontHeader_ = MakeFont(-25, FW_SEMIBOLD);
    fontSmall_ = MakeFont(-13, FW_NORMAL);
}

void App::DestroyFonts() {
    if (fontBody_) DeleteObject(fontBody_);
    if (fontHeader_) DeleteObject(fontHeader_);
    if (fontSmall_) DeleteObject(fontSmall_);
    fontBody_ = fontHeader_ = fontSmall_ = nullptr;
}

void App::CreateMenuControls(HWND window) {
    auto add = [&](const wchar_t* cls, const wchar_t* text, DWORD style,
                   int x, int y, int w, int h, int id, HFONT font) {
        HWND control = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style,
                                       x, y, w, h, window,
                                       reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                       nullptr, nullptr);
        if (control && font) SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        return control;
    };

    add(L"STATIC", L"BANI REGEDIT  /  MSI PLAYER", SS_LEFT, 20, 14, 440, 32, IDC_HEADER, fontHeader_);
    add(L"STATIC", L"Free Fire 1.135.1  •  build 2019121489  •  arm32", SS_LEFT, 21, 48, 440, 20,
        IDC_SUBTITLE, fontSmall_);
    add(L"STATIC", L"Connecting...", SS_LEFT | SS_NOPREFIX | WS_BORDER, 20, 76, 440, 58, IDC_STATUS, fontBody_);
    add(L"BUTTON", L"Enable ESP (F8)", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 146, 190, 24, IDC_ENABLE, fontBody_);
    add(L"BUTTON", L"Boxes", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 146, 180, 24, IDC_BOX, fontBody_);
    add(L"BUTTON", L"Skeleton", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 174, 190, 24, IDC_SKELETON, fontBody_);
    add(L"BUTTON", L"Names", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 174, 180, 24, IDC_NAMES, fontBody_);
    add(L"BUTTON", L"Health", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 202, 190, 24, IDC_HEALTH, fontBody_);
    add(L"BUTTON", L"Show teammates", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 202, 180, 24, IDC_TEAM, fontBody_);
    add(L"BUTTON", L"Hide from screen capture", BS_AUTOCHECKBOX | WS_TABSTOP, 20, 230, 210, 24, IDC_STREAMER, fontBody_);
    add(L"BUTTON", L"Aimbot (auto)", BS_AUTOCHECKBOX | WS_TABSTOP, 250, 230, 180, 24, IDC_AIMBOT, fontBody_);
    add(L"STATIC", L"Max distance (m):", SS_LEFT, 20, 264, 120, 22, IDC_DIST_LABEL, fontBody_);
    add(L"EDIT", L"350", ES_NUMBER | ES_LEFT | WS_BORDER | ES_AUTOHSCROLL, 142, 261, 55, 24, IDC_DIST, fontBody_);
    add(L"STATIC", L"0 = all", SS_LEFT, 205, 264, 80, 22, IDC_DIST_HINT, fontSmall_);
    add(L"BUTTON", L"Reconnect / Inject", BS_PUSHBUTTON | WS_TABSTOP, 20, 298, 190, 30, IDC_RECONNECT, fontBody_);
    add(L"BUTTON", L"Quit", BS_PUSHBUTTON | WS_TABSTOP, 220, 298, 100, 30, IDC_QUIT, fontBody_);
    add(L"STATIC", L"Aimbot swaps all eligible enemy colliders to head; game aim assist does the rest.\r\n"
                   L"No anti-cheat bypass or detection guarantee.",
        SS_LEFT, 20, 342, 440, 44, IDC_FOOTER, fontSmall_);
    add(L"STATIC", L"", SS_LEFT, 20, 392, 440, 25, IDC_LIBLINE, fontSmall_);

    SetChecked(window, IDC_ENABLE, true);
    SetChecked(window, IDC_BOX, true);
    SetChecked(window, IDC_SKELETON, true);
    SetChecked(window, IDC_NAMES, true);
    SetChecked(window, IDC_HEALTH, true);
}

void App::ResetTargetConnection() {
    shared_.Close();
    snapshotValid_ = false;
    lastInjectionOk_ = false;
    lastInjectTick_ = 0;
}

void App::ConnectionTick() {
    HWND game = FindGameWindow();
    if (!game) {
        target_ = nullptr;
        targetPid_ = 0;
        ResetTargetConnection();
        return;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(game, &pid);
    if (pid != targetPid_) {
        ResetTargetConnection();
        targetPid_ = pid;
    }
    target_ = game;

    if (shared_.IsOpen() && snapshotValid_ && snapshot_.pid != 0 && snapshot_.pid != pid) {
        ResetTargetConnection();
        return;
    }
    if (!shared_.IsOpen()) {
        if (shared_.Open()) return;
        const uint64_t now = GetTickCount64();
        if (now - lastInjectTick_ >= 3000) {
            lastInjectTick_ = now;
            lastInjectionOk_ = InjectLibrary(pid, readerDll_, lastInjectError_, lastInjectStage_);
            shared_.Open();
        }
    }
}

void App::UpdateAimbotCommand() {
    bool active = shared_.IsOpen() && snapshotValid_ && snapshot_.state == ffx::STATE_IN_MATCH &&
                  snapshot_.playerCount > 0 && IsChecked(window_, IDC_ENABLE) &&
                  IsChecked(window_, IDC_AIMBOT) && target_ && IsWindow(target_);
    if (active) {
        DWORD foregroundPid = 0;
        GetWindowThreadProcessId(GetForegroundWindow(), &foregroundPid);
        active = foregroundPid == targetPid_;
    }
    shared_.SetAim(active);
}

void App::RenderTick() {
    ffx::SharedState next{};
    snapshotValid_ = shared_.Read(next);
    if (snapshotValid_ && next.state == ffx::STATE_IN_MATCH &&
        GetTickCount64() - next.heartbeatCounter > 3000) {
        snapshotValid_ = false;
    }
    if (snapshotValid_) snapshot_ = next;
    UpdateAimbotCommand();
    ++tickCount_;
    if (tickCount_ % 60 == 0) ConnectionTick();
    UpdateStatusText();
    UpdateOverlay();
}

void App::UpdateStatusText() {
    if (!window_) return;
    std::wstring text;
    if (!target_) {
        text = L"MSI Player (Pie64) not found.\nStart the emulator and Free Fire, then wait a second.";
    } else if (!shared_.IsOpen()) {
        wchar_t buffer[256]{};
        if (lastInjectTick_ == 0) {
            std::swprintf(buffer, 256, L"MSI Player PID %lu found.\nConnecting / injecting the reader...", targetPid_);
        } else if (lastInjectionOk_) {
            std::swprintf(buffer, 256, L"MSI Player PID %lu found.\nReader injected — waiting for shared state...", targetPid_);
        } else {
            std::swprintf(buffer, 256, L"MSI Player PID %lu found.\nInjection failed (stage %d, error %lu) — retrying.",
                          targetPid_, lastInjectStage_, lastInjectError_);
        }
        text = buffer;
    } else if (!snapshotValid_) {
        text = L"Reader connected. Waiting for a clean snapshot...";
    } else {
        wchar_t buffer[512]{};
        std::swprintf(buffer, 512, L"%s\n%s  •  %u enemies / %u players",
                      StateName(snapshot_.state), Utf8ToWide(snapshot_.status).c_str(),
                      snapshot_.enemyCount, snapshot_.playerCount);
        text = buffer;
        if (snapshot_.state == ffx::STATE_ERROR)
            text += L"  (code " + std::to_wstring(snapshot_.errorCode) + L")";
    }
    SetTextIfChanged(GetDlgItem(window_, IDC_STATUS), text);

    wchar_t libline[256]{};
    if (shared_.IsOpen() && snapshotValid_ && snapshot_.libil2cppBase) {
        std::swprintf(libline, 256, L"libil2cpp 0x%08llX   •   GameFacade 0x%08llX   •   CPU %u",
                      static_cast<unsigned long long>(snapshot_.libil2cppBase),
                      static_cast<unsigned long long>(snapshot_.gameFacade), snapshot_.cpuId);
    } else if (shared_.IsOpen()) {
        wcsncpy_s(libline, L"Reader connected — offsets: FF 1.135.1 / 2019121489 / arm32", _TRUNCATE);
    } else {
        wcsncpy_s(libline, L"Reader DLL: FFReader.dll  •  overlay: external Win32/GDI", _TRUNCATE);
    }
    SetTextIfChanged(GetDlgItem(window_, IDC_LIBLINE), libline);
}

void App::UpdateOverlay() {
    OverlayOptions options;
    options.boxes = IsChecked(window_, IDC_BOX);
    options.skeleton = IsChecked(window_, IDC_SKELETON);
    options.names = IsChecked(window_, IDC_NAMES);
    options.health = IsChecked(window_, IDC_HEALTH);
    options.team = IsChecked(window_, IDC_TEAM);
    options.maxDistance = std::min<int>(GetDlgItemInt(window_, IDC_DIST, nullptr, FALSE), 5000);
    shared_.SetMaxDistance(options.maxDistance);
    overlay_.Present(window_, IsChecked(window_, IDC_ENABLE), target_,
                     IsChecked(window_, IDC_STREAMER), snapshot_, snapshotValid_, options);
}

LRESULT App::HandleMessage(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE:
        window_ = window;
        CreateMenuControls(window);
        overlay_.Create(instance_, fontBody_);
        SetTimer(window, TIMER_RENDER, 8, nullptr);
        ConnectionTick();
        UpdateStatusText();
        UpdateOverlay();
        return 0;
    case WM_TIMER:
        if (wparam == TIMER_RENDER) RenderTick();
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case IDC_RECONNECT:
            ResetTargetConnection();
            ConnectionTick();
            UpdateStatusText();
            break;
        case IDC_QUIT:
            DestroyWindow(window);
            break;
        default:
            break;
        }
        return 0;
    case WM_HOTKEY:
        if (wparam == HOTKEY_TOGGLE_ESP) {
            SetChecked(window_, IDC_ENABLE, !IsChecked(window_, IDC_ENABLE));
            UpdateOverlay();
        }
        return 0;
    case WM_DESTROY:
        KillTimer(window, TIMER_RENDER);
        UnregisterHotKey(window, HOTKEY_TOGGLE_ESP);
        overlay_.Destroy();
        shared_.Close();
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}

LRESULT CALLBACK App::WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    auto* self = reinterpret_cast<App*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lparam);
        self = static_cast<App*>(create->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    return self ? self->HandleMessage(window, message, wparam, lparam)
                : DefWindowProcW(window, message, wparam, lparam);
}

}
