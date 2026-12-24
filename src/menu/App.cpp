#include "App.h"
#include "Injector.h"
#include "Version.h"

#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <backends/imgui_impl_dx11.h>
#include <shell/menu.hpp>

#include "ui/draw.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <dwmapi.h>
#include <mmsystem.h>
#include <string>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace {

constexpr wchar_t MENU_CLASS[] = L"BaniRegeditWindow";
constexpr UINT_PTR HOTKEY_TOGGLE_ESP = 1;
constexpr DWORD WINDOW_STYLE = WS_OVERLAPPEDWINDOW;

const char* StateNameUtf8(uint32_t state) {
    switch (state) {
    case ffx::STATE_STARTING: return "Starting reader";
    case ffx::STATE_WAITING_VM: return "Waiting for VM handle";
    case ffx::STATE_SCANNING: return "Scanning for libil2cpp.so";
    case ffx::STATE_IN_LOBBY: return "Lobby - waiting for a match";
    case ffx::STATE_IN_MATCH: return "In match";
    case ffx::STATE_ERROR: return "Reader error";
    default: return "Unknown";
    }
}

COLORREF ToColorRef(ImU32 color) {
    return RGB((color >> IM_COL32_R_SHIFT) & 0xff,
               (color >> IM_COL32_G_SHIFT) & 0xff,
               (color >> IM_COL32_B_SHIFT) & 0xff);
}

void MatchTitleBar(HWND window) {
    constexpr DWORD darkMode = 20, borderColor = 34, captionColor = 35, textColor = 36;
    namespace config = shell::config;
    const ImVec4 header = ImGui::ColorConvertU32ToFloat4(config::color::header);
    const BOOL dark = 0.299f * header.x + 0.587f * header.y + 0.114f * header.z < 0.5f;
    const COLORREF border = ToColorRef(config::color::line);
    const COLORREF caption = ToColorRef(config::color::header);
    const COLORREF text = ToColorRef(config::color::text);
    DwmSetWindowAttribute(window, darkMode, &dark, sizeof(dark));
    DwmSetWindowAttribute(window, borderColor, &border, sizeof(border));
    DwmSetWindowAttribute(window, captionColor, &caption, sizeof(caption));
    DwmSetWindowAttribute(window, textColor, &text, sizeof(text));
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

void DrawBanner(const char* text, ImU32 textColor) {
    using namespace shell::ui;
    const float inset = theme.sidebar ? px(28) : px(18);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const float available = ImGui::GetContentRegionAvail().x;
    const float spanW = std::min(available - 2 * inset, px(shell::config::contentWidth));
    const bool centered = theme.window && !theme.sidebar;
    const float x = pos.x + (centered ? std::floor((available - spanW) / 2) : inset);
    const float rowH = std::floor(px(40, 46));
    fill({x, pos.y + px(4), spanW, rowH - px(10)}, color::surface, 5);
    labelClipped(theme.body, text, x + px(12), pos.y + rowH / 2 - px(2), spanW - px(24), textColor);
    ImGui::Dummy({available, rowH});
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

    const wchar_t title[] = L"Bani Regedit v" MOD_VERSION_WSTRING L" - Free Fire";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = CreateSolidBrush(ToColorRef(shell::config::color::panel));
    wc.lpszClassName = MENU_CLASS;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        MessageBoxW(nullptr, L"Could not register the menu window.", L"Bani Regedit", MB_ICONERROR);
        DeleteObject(wc.hbrBackground);
        return 1;
    }

    window_ = CreateWindowExW(WS_EX_APPWINDOW, MENU_CLASS, title, WINDOW_STYLE,
                              CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                              nullptr, nullptr, instance, this);
    if (!window_) {
        MessageBoxW(nullptr, L"Could not create the menu window.", L"Bani Regedit", MB_ICONERROR);
        UnregisterClassW(MENU_CLASS, instance);
        DeleteObject(wc.hbrBackground);
        return 1;
    }

    dpi_ = GetDpiForWindow(window_);
    MatchTitleBar(window_);
    {
        const float scale = static_cast<float>(dpi_) / 96.f;
        RECT bounds{0, 0, static_cast<LONG>(shell::config::windowWidth * scale + 0.5f),
                    static_cast<LONG>(shell::config::windowHeight * scale + 0.5f)};
        AdjustWindowRectExForDpi(&bounds, WINDOW_STYLE, FALSE, 0, dpi_);
        SetWindowPos(window_, nullptr, 0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    if (!InitGraphics(window_)) {
        MessageBoxW(nullptr, L"Could not create the Direct3D 11 renderer.", L"Bani Regedit", MB_ICONERROR);
        DestroyWindow(window_);
        UnregisterClassW(MENU_CLASS, instance);
        DeleteObject(wc.hbrBackground);
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    shell::setup(static_cast<float>(dpi_) / 96.f, shell::LayoutMode::Window);
    const bool platformInit = ImGui_ImplWin32_Init(window_);
    const bool dxInit = platformInit && ImGui_ImplDX11_Init(device_.Get(), context_.Get());
    if (!dxInit) {
        MessageBoxW(nullptr, L"Could not initialize ImGui.", L"Bani Regedit", MB_ICONERROR);
        if (platformInit) ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        device_.Reset();
        context_.Reset();
        swapChain_.Reset();
        targetView_.Reset();
        DestroyWindow(window_);
        UnregisterClassW(MENU_CLASS, instance);
        DeleteObject(wc.hbrBackground);
        return 1;
    }

    overlayFont_ = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                               DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    overlay_.Create(instance_, overlayFont_);
    RegisterHotKey(window_, HOTKEY_TOGGLE_ESP, 0, VK_F8);

    shell::Menu shellMenu(false);
    shellMenu.addPage("ESP", [this](shell::ui::Controls& ui, shell::Menu&) { DrawEspPage(ui); },
                      shell::ui::icon::eye);
    shellMenu.addPage("Aimbot", [this](shell::ui::Controls& ui, shell::Menu&) { DrawAimbotPage(ui); },
                      shell::ui::icon::aim);

    menuPtr_ = &shellMenu;
    graphicsReady_ = true;
    ShowWindow(window_, showCommand);
    UpdateWindow(window_);
    ConnectionTick();
    UpdateOverlay();

    const bool timerPeriodSet = timeBeginPeriod(1) == TIMERR_NOERROR;
    uint64_t lastLogicTick = 0;
    MSG message{};
    bool running = true;
    while (running) {
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (!running) break;

        const uint64_t now = GetTickCount64();
        if (now - lastLogicTick >= 8) {
            lastLogicTick = now;
            RenderTick();
        }
        if (IsIconic(window_)) {
            Sleep(10);
            continue;
        }
        if (menuPtr_) RenderFrame(*menuPtr_);
    }
    if (timerPeriodSet) timeEndPeriod(1);

    graphicsReady_ = false;
    menuPtr_ = nullptr;
    UnregisterHotKey(window_, HOTKEY_TOGGLE_ESP);
    overlay_.Destroy();
    shared_.Close();
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    targetView_.Reset();
    swapChain_.Reset();
    context_.Reset();
    device_.Reset();
    if (overlayFont_) DeleteObject(overlayFont_);
    if (IsWindow(window_)) DestroyWindow(window_);
    UnregisterClassW(MENU_CLASS, instance);
    DeleteObject(wc.hbrBackground);
    return 0;
}

bool App::InitGraphics(HWND window) {
    DXGI_SWAP_CHAIN_DESC desc{};
    desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.OutputWindow = window;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    auto createDevice = [&](D3D_DRIVER_TYPE driver) {
        return D3D11CreateDeviceAndSwapChain(nullptr, driver, nullptr, 0, nullptr, 0,
                                             D3D11_SDK_VERSION, &desc, &swapChain_,
                                             &device_, nullptr, &context_);
    };
    if (FAILED(createDevice(D3D_DRIVER_TYPE_HARDWARE)) &&
        FAILED(createDevice(D3D_DRIVER_TYPE_WARP))) {
        return false;
    }
    return CreateRenderTarget();
}

bool App::CreateRenderTarget() {
    Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
    if (FAILED(swapChain_->GetBuffer(0, IID_PPV_ARGS(&backBuffer))) || !backBuffer) return false;
    return SUCCEEDED(device_->CreateRenderTargetView(backBuffer.Get(), nullptr, &targetView_));
}

void App::RescaleFonts(UINT dpi) {
    dpi_ = dpi;
    ImGui::GetIO().Fonts->Clear();
    shell::setup(static_cast<float>(dpi) / 96.f, shell::LayoutMode::Window);
    ImGui_ImplDX11_InvalidateDeviceObjects();
}

void App::ApplyWindowOptions(shell::Menu& shellMenu) {
    if (topmostApplied_ != shellMenu.options.alwaysOnTop || !appliedTopmost_) {
        topmostApplied_ = shellMenu.options.alwaysOnTop;
        appliedTopmost_ = true;
        SetWindowPos(window_, topmostApplied_ ? HWND_TOPMOST : HWND_NOTOPMOST,
                     0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

bool App::RenderFrame(shell::Menu& shellMenu) {
    RECT client{};
    GetClientRect(window_, &client);
    const LONG width = client.right - client.left;
    const LONG height = client.bottom - client.top;
    if (width < 10 || height < 10) return true;

    if (width != renderWidth_ || height != renderHeight_) {
        context_->OMSetRenderTargets(0, nullptr, nullptr);
        targetView_.Reset();
        if (FAILED(swapChain_->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0))) return false;
        renderWidth_ = width;
        renderHeight_ = height;
        if (!CreateRenderTarget()) return false;
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    shellMenu.draw();
    ImGui::Render();

    const ImVec4 panel = ImGui::ColorConvertU32ToFloat4(shell::config::color::panel);
    const float background[4] = {panel.x, panel.y, panel.z, 1.f};
    context_->OMSetRenderTargets(1, targetView_.GetAddressOf(), nullptr);
    context_->ClearRenderTargetView(targetView_.Get(), background);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    const HRESULT result = swapChain_->Present(1, 0);
    ApplyWindowOptions(shellMenu);
    return SUCCEEDED(result);
}

void App::ResetTargetConnection() {
    shared_.Close();
    snapshotValid_ = false;
    snapshot_ = {};
    lastInjectionOk_ = false;
    lastInjectTick_ = 0;
    injectedPid_ = 0;
}

void App::ConnectionTick() {
    HWND game = FindGameWindow();
    if (!game || !IsWindow(game)) {
        target_ = nullptr;
        targetPid_ = 0;
        ResetTargetConnection();
        return;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(game, &pid);
    if (!pid) {
        target_ = nullptr;
        targetPid_ = 0;
        ResetTargetConnection();
        return;
    }
    if (pid != targetPid_) {
        ResetTargetConnection();
        targetPid_ = pid;
    }
    target_ = game;

    if (shared_.IsOpen()) {
        ffx::SharedState state{};
        if (!shared_.Read(state) || (state.pid != 0 && state.pid != pid)) {
            ResetTargetConnection();
            return;
        }
        return;
    }

    const uint64_t now = GetTickCount64();
    const uint64_t cooldown = injectedPid_ == pid ? 12000 : 3000;
    if (now - lastInjectTick_ >= cooldown) {
        lastInjectTick_ = now;
        lastInjectionOk_ = InjectLibrary(pid, readerDll_, lastInjectError_, lastInjectStage_);
        if (lastInjectionOk_) injectedPid_ = pid;
        shared_.Open();
    }
}

void App::UpdateAimbotCommand() {
    bool active = shared_.IsOpen() && snapshotValid_ && snapshot_.pid == targetPid_ &&
                  snapshot_.state == ffx::STATE_IN_MATCH && snapshot_.playerCount > 0 &&
                  espEnabled_ && aimbot_ && target_ && IsWindow(target_) &&
                  IsWindowVisible(target_) && !IsIconic(target_);
    if (active) {
        DWORD foregroundPid = 0;
        GetWindowThreadProcessId(GetForegroundWindow(), &foregroundPid);
        active = foregroundPid == targetPid_ || foregroundPid == GetCurrentProcessId();
    }
    shared_.SetAim(active);
}

void App::RenderTick() {
    ffx::SharedState next{};
    snapshotValid_ = shared_.IsOpen() && shared_.Read(next);
    if (snapshotValid_) {
        const uint64_t now = GetTickCount64();
        const uint64_t hbAge = now >= next.heartbeatCounter ? now - next.heartbeatCounter : 0;
        if (next.pid == 0 || next.pid != targetPid_ || hbAge > 3000) snapshotValid_ = false;
    }
    if (snapshotValid_) snapshot_ = next;
    UpdateAimbotCommand();
    ++tickCount_;
    if (tickCount_ % 30 == 0) ConnectionTick();
    UpdateOverlay();
}

void App::UpdateOverlay() {
    OverlayOptions options;
    options.boxes = boxes_;
    options.skeleton = skeleton_;
    options.names = names_;
    options.health = health_;
    options.team = team_;
    options.lines = lines_;
    options.counter = counter_;
    options.maxDistance = std::min<int>(static_cast<int>(maxDistance_), 5000);
    if (snapshotValid_) shared_.SetMaxDistance(options.maxDistance);
    overlay_.Present(window_, espEnabled_, target_, streamer_, snapshot_, snapshotValid_, options);
}

void App::DrawEspPage(shell::ui::Controls& ui) {
    using namespace shell::ui;
    char status[256];
    ImU32 statusColor = color::secondary;
    if (!target_) {
        std::snprintf(status, sizeof(status), "MSI Player not found - start the emulator");
    } else if (!shared_.IsOpen()) {
        if (lastInjectTick_ == 0) {
            std::snprintf(status, sizeof(status), "Connecting to reader...");
        } else if (lastInjectionOk_) {
            std::snprintf(status, sizeof(status), "Reader injected - waiting for shared state...");
        } else {
            std::snprintf(status, sizeof(status), "Injection failed (stage %d, err %lu) - retrying",
                          lastInjectStage_, static_cast<unsigned long>(lastInjectError_));
        }
    } else if (!snapshotValid_) {
        std::snprintf(status, sizeof(status), "Reader not responding - waiting for heartbeat...");
        statusColor = IM_COL32(255, 190, 60, 255);
    } else if (snapshot_.state == ffx::STATE_IN_MATCH) {
        std::snprintf(status, sizeof(status), "In match  |  %u enemies / %u players",
                      snapshot_.enemyCount, snapshot_.playerCount);
        statusColor = color::accent;
    } else if (snapshot_.state == ffx::STATE_ERROR) {
        std::snprintf(status, sizeof(status), "Reader error (code %u)", snapshot_.errorCode);
        statusColor = IM_COL32(255, 120, 120, 255);
    } else {
        snapshot_.status[sizeof(snapshot_.status) - 1] = '\0';
        std::snprintf(status, sizeof(status), "%s",
                      snapshot_.status[0] ? snapshot_.status : StateNameUtf8(snapshot_.state));
    }
    DrawBanner(status, statusColor);

    ui.toggle("Enable ESP (F8)", espEnabled_);
    ui.checks({{"Boxes", &boxes_}, {"Skeleton", &skeleton_}});
    ui.checks({{"Names", &names_}, {"Health", &health_}});
    ui.checks({{"Snaplines", &lines_}, {"Counter", &counter_}});
    ui.toggle("Show teammates", team_);
    ui.toggle("Hide from screen capture", streamer_);
    ui.slider("Max distance (0 = all)", maxDistance_, 0.f, 1000.f, 10.f, "%.0f m");
}

void App::DrawAimbotPage(shell::ui::Controls& ui) {
    using namespace shell::ui;
    ui.toggle("Aimbot (auto)", aimbot_);
    DrawBanner("Auto head lock when ESP is on and game is focused", color::secondary);

    ui.section("Connection");
    char info[256];
    if (shared_.IsOpen() && snapshotValid_ && snapshot_.libil2cppBase) {
        std::snprintf(info, sizeof(info), "libil2cpp 0x%08llX  |  GameFacade 0x%08llX  |  CPU %u",
                      static_cast<unsigned long long>(snapshot_.libil2cppBase),
                      static_cast<unsigned long long>(snapshot_.gameFacade), snapshot_.cpuId);
    } else {
        std::snprintf(info, sizeof(info), "%s",
                      shared_.IsOpen() ? StateNameUtf8(snapshot_.state) : "Reader not connected");
    }
    DrawBanner(info, color::secondary);
    if (ui.button("Reconnect / Inject")) {
        ResetTargetConnection();
        ConnectionTick();
    }
}

LRESULT App::HandleMessage(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_SIZE:
        if (graphicsReady_ && menuPtr_ && wparam != SIZE_MINIMIZED) RenderFrame(*menuPtr_);
        return 0;
    case WM_GETMINMAXINFO:
        if (graphicsReady_) {
            const float scale = static_cast<float>(dpi_) / 96.f;
            RECT bounds{0, 0, static_cast<LONG>(420 * scale + 0.5f), static_cast<LONG>(360 * scale + 0.5f)};
            AdjustWindowRectExForDpi(&bounds, WINDOW_STYLE, FALSE, 0, dpi_);
            reinterpret_cast<MINMAXINFO*>(lparam)->ptMinTrackSize =
                {bounds.right - bounds.left, bounds.bottom - bounds.top};
        }
        return 0;
    case WM_DPICHANGED: {
        if (graphicsReady_) RescaleFonts(HIWORD(wparam));
        const auto& bounds = *reinterpret_cast<const RECT*>(lparam);
        SetWindowPos(window, nullptr, bounds.left, bounds.top, bounds.right - bounds.left,
                     bounds.bottom - bounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_HOTKEY:
        if (wparam == HOTKEY_TOGGLE_ESP) {
            espEnabled_ = !espEnabled_;
            UpdateOverlay();
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        break;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

LRESULT CALLBACK App::WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(window, message, wparam, lparam))
        return 1;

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
