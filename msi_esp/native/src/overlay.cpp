#include "overlay.h"

#include <cmath>
#include <string>

namespace {
constexpr wchar_t kOverlayClass[] = L"MsiEspOverlayWindow";
constexpr COLORREF kTransparent = RGB(0, 0, 0);
constexpr COLORREF kEnemy = RGB(255, 70, 70);
constexpr COLORREF kVisible = RGB(70, 255, 120);
constexpr COLORREF kBot = RGB(255, 190, 40);

struct EnumContext { DWORD pid; HWND result; LONG area; };
BOOL CALLBACK FindEmulatorWindow(HWND window, LPARAM parameter) {
    auto& context = *reinterpret_cast<EnumContext*>(parameter);
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (pid != context.pid || !IsWindowVisible(window) || GetWindow(window, GW_OWNER)) return TRUE;
    wchar_t title[64]{};
    if (!GetWindowTextW(window, title, 64) || _wcsicmp(title, L"MSI ESP") == 0) return TRUE;
    RECT rect{};
    GetClientRect(window, &rect);
    const LONG area = (rect.right - rect.left) * (rect.bottom - rect.top);
    if (area <= context.area) return TRUE;
    context.area = area;
    context.result = window;
    return TRUE;
}
} // namespace

Overlay::~Overlay() { Destroy(); }

LRESULT CALLBACK Overlay::WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        const auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
    }
    if (message == WM_PAINT) {
        auto* self = reinterpret_cast<Overlay*>(GetWindowLongPtrW(window, GWLP_USERDATA));
        if (self) self->Paint();
        return 0;
    }
    if (message == WM_ERASEBKGND) return 1;
    return DefWindowProcW(window, message, wParam, lParam);
}

bool Overlay::Create() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = &Overlay::WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kOverlayClass;
    RegisterClassExW(&wc);

    window_ = CreateWindowExW(WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                              WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        kOverlayClass, L"MSI ESP", WS_POPUP, 0, 0, 1, 1,
        nullptr, nullptr, GetModuleHandleW(nullptr), this);
    if (!window_) return false;
    SetLayeredWindowAttributes(window_, kTransparent, 255, LWA_COLORKEY);
    ShowWindow(window_, SW_SHOWNOACTIVATE);
    font_ = CreateFontW(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY, DEFAULT_PITCH, L"Arial");
    return true;
}

void Overlay::Destroy() {
    if (buffer_) {
        if (oldBitmap_) SelectObject(buffer_, oldBitmap_);
        if (bitmap_) DeleteObject(bitmap_);
        DeleteDC(buffer_);
    }
    if (font_) DeleteObject(font_);
    if (window_) DestroyWindow(window_);
    UnregisterClassW(kOverlayClass, GetModuleHandleW(nullptr));
    buffer_ = nullptr; bitmap_ = nullptr; oldBitmap_ = nullptr; font_ = nullptr; window_ = nullptr;
}

bool Overlay::SyncToEmulator() {
    if (!IsWindow(emulator_)) {
        EnumContext context{GetCurrentProcessId(), nullptr, 0};
        EnumWindows(&FindEmulatorWindow, reinterpret_cast<LPARAM>(&context));
        emulator_ = context.result;
    }
    if (!emulator_ || IsIconic(emulator_)) return false;

    RECT client{};
    GetClientRect(emulator_, &client);
    POINT topLeft{client.left, client.top};
    ClientToScreen(emulator_, &topLeft);
    const int width = client.right - client.left;
    const int height = client.bottom - client.top;
    if (width < 32 || height < 32) return false;

    if (width != width_ || height != height_) {
        if (buffer_) {
            if (oldBitmap_) SelectObject(buffer_, oldBitmap_);
            if (bitmap_) DeleteObject(bitmap_);
            DeleteDC(buffer_);
        }
        HDC screen = GetDC(nullptr);
        buffer_ = CreateCompatibleDC(screen);
        bitmap_ = CreateCompatibleBitmap(screen, width, height);
        ReleaseDC(nullptr, screen);
        oldBitmap_ = static_cast<HBITMAP>(SelectObject(buffer_, bitmap_));
        width_ = width; height_ = height;
    }
    SetWindowPos(window_, HWND_TOPMOST, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return true;
}

void Overlay::Line(Vec2 a, Vec2 b, COLORREF color, int thickness) {
    HPEN pen = CreatePen(PS_SOLID, thickness, color);
    HPEN old = static_cast<HPEN>(SelectObject(buffer_, pen));
    MoveToEx(buffer_, static_cast<int>(a.x), static_cast<int>(a.y), nullptr);
    LineTo(buffer_, static_cast<int>(b.x), static_cast<int>(b.y));
    SelectObject(buffer_, old);
    DeleteObject(pen);
}

void Overlay::DrawPlayer(const GameSnapshot& snapshot, const PlayerState& p,
                         const shared::Bridge& config, int width, int height) {
    if (p.dead || (config.visibleOnly && !p.visible)) return;
    if (IsZero(p.bones[Head]) || IsZero(p.bones[Root])) return;
    if (!IsZero(snapshot.localRoot) && Distance(snapshot.localRoot, p.bones[Root]) > config.maxDistance) return;

    const COLORREF color = p.bot ? kBot : (p.visible ? kVisible : kEnemy);
    Vec2 head{}, root{};
    if (!WorldToScreen(snapshot.view, p.bones[Head], width, height, head) ||
        !WorldToScreen(snapshot.view, p.bones[Root], width, height, root)) return;

    if (config.boxes) {
        const float boxHeight = std::fabs(root.y - head.y) * 1.15f;
        if (boxHeight > 3.f && boxHeight < height * 2.f) {
            const float boxWidth = boxHeight * 0.52f;
            const float left = head.x - boxWidth * 0.5f;
            const float top = (std::min)(head.y, root.y) - boxHeight * 0.05f;
            RECT outline{static_cast<LONG>(left), static_cast<LONG>(top),
                         static_cast<LONG>(left + boxWidth), static_cast<LONG>(top + boxHeight)};
            HBRUSH brush = CreateSolidBrush(color);
            FrameRect(buffer_, &outline, brush);
            DeleteObject(brush);

            if (config.healthBars && p.health > 0) {
                const int barX = static_cast<int>(left) - 5;
                const int barTop = static_cast<int>(top);
                const int barHeight = static_cast<int>(boxHeight);
                RECT back{barX - 1, barTop, barX + 2, barTop + barHeight};
                HBRUSH black = CreateSolidBrush(RGB(0, 0, 0));
                FillRect(buffer_, &back, black); DeleteObject(black);
                const int current = barHeight * std::clamp(p.health, 0, 100) / 100;
                RECT bar{barX, barTop + barHeight - current, barX + 1, barTop + barHeight};
                HBRUSH health = CreateSolidBrush(RGB(50, 230, 70));
                FillRect(buffer_, &bar, health); DeleteObject(health);
            }
        }
    }

    if (config.skeleton) {
        Vec2 neck{}, hip{}, ls{}, rs{}, le{}, re{}, lh{}, rh{}, la{}, ra{}, lt{}, rt{};
        const Vec3 neckWorld = (p.bones[LeftShoulder] + p.bones[RightShoulder]) * 0.5f;
        if (WorldToScreen(snapshot.view, neckWorld, width, height, neck) &&
            WorldToScreen(snapshot.view, p.bones[Hip], width, height, hip)) {
            Line(head, neck, color, 2); Line(neck, hip, color, 2);
            const std::array<std::pair<Bone, Bone>, 6> limbs = {{
                {LeftShoulder, LeftElbow}, {LeftElbow, LeftHand},
                {RightShoulder, RightElbow}, {RightElbow, RightHand},
                {LeftAnkle, LeftToe}, {RightAnkle, RightToe}
            }};
            for (const auto& [from, to] : limbs) {
                Vec2 a{}, b{};
                if (WorldToScreen(snapshot.view, p.bones[from], width, height, a) &&
                    WorldToScreen(snapshot.view, p.bones[to], width, height, b)) Line(a, b, color, 2);
            }
            const std::array<std::pair<Vec2, Bone>, 4> joins = {{
                {neck, LeftShoulder}, {neck, RightShoulder}, {hip, LeftAnkle}, {hip, RightAnkle}
            }};
            for (const auto& [from, bone] : joins) {
                Vec2 to{};
                if (WorldToScreen(snapshot.view, p.bones[bone], width, height, to)) Line(from, to, color, 2);
            }
        }
    }

    if (config.snaplines) Line({width * 0.5f, static_cast<float>(height)}, head, color);
}

void Overlay::Clear() {
    if (buffer_) {
        HBRUSH black = CreateSolidBrush(kTransparent);
        RECT all{0, 0, width_, height_};
        FillRect(buffer_, &all, black);
        DeleteObject(black);
    }
    if (window_) ShowWindow(window_, SW_HIDE);
}

void Overlay::Render(const GameSnapshot& snapshot, const shared::Bridge& config) {
    if (!SyncToEmulator()) { Clear(); return; }
    HBRUSH black = CreateSolidBrush(kTransparent);
    RECT all{0, 0, width_, height_};
    FillRect(buffer_, &all, black);
    DeleteObject(black);
    for (const auto& player : snapshot.players) DrawPlayer(snapshot, player, config, width_, height_);
    InvalidateRect(window_, nullptr, FALSE);
    UpdateWindow(window_);
}

void Overlay::Paint() {
    PAINTSTRUCT paint{};
    HDC target = BeginPaint(window_, &paint);
    if (buffer_) BitBlt(target, 0, 0, width_, height_, buffer_, 0, 0, SRCCOPY);
    EndPaint(window_, &paint);
}

void Overlay::ProcessMessages() {
    MSG message{};
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}
