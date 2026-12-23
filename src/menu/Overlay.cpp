#include "Overlay.h"
#include "UiUtils.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace {

constexpr COLORREF COLOR_ENEMY = RGB(255, 78, 92);
constexpr COLORREF COLOR_TEAM = RGB(75, 235, 155);
constexpr COLORREF COLOR_KNOCKED = RGB(255, 190, 60);
constexpr COLORREF COLOR_SHADOW = RGB(0, 0, 0);
constexpr wchar_t OVERLAY_CLASS[] = L"FFExternalOverlayWindow";

struct GameViewport {
    int width = 0;
    int height = 0;
    POINT origin{0, 0};
};

struct ViewportSearch {
    HWND best = nullptr;
    LONG bestArea = 0;
};

BOOL CALLBACK FindViewportProc(HWND window, LPARAM parameter) {
    if (!IsWindowVisible(window)) return TRUE;
    RECT client{};
    if (!GetClientRect(window, &client)) return TRUE;
    const LONG area = (client.right - client.left) * (client.bottom - client.top);
    auto* search = reinterpret_cast<ViewportSearch*>(parameter);
    if (area > search->bestArea) {
        search->bestArea = area;
        search->best = window;
    }
    return TRUE;
}

bool GetGameViewport(HWND targetWindow, GameViewport& viewport) {
    if (!targetWindow || !IsWindow(targetWindow)) return false;
    ViewportSearch search{};
    EnumChildWindows(targetWindow, FindViewportProc, reinterpret_cast<LPARAM>(&search));
    HWND window = search.best ? search.best : targetWindow;
    RECT client{};
    if (!GetClientRect(window, &client) || client.right < 100 || client.bottom < 100) return false;
    POINT origin{client.left, client.top};
    ClientToScreen(window, &origin);
    viewport.width = client.right - client.left;
    viewport.height = client.bottom - client.top;
    viewport.origin = origin;
    return true;
}

bool ProjectPoint(const float m[16], const ffx::Vec3& point, int width, int height, float& x, float& y) {
    const float cx = point.x * m[0] + point.y * m[4] + point.z * m[8] + m[12];
    const float cy = point.x * m[1] + point.y * m[5] + point.z * m[9] + m[13];
    const float cw = point.x * m[3] + point.y * m[7] + point.z * m[11] + m[15];
    if (cw < 0.001f) return false;
    x = static_cast<float>(width) * 0.5f + (cx / cw) * (static_cast<float>(width) * 0.5f);
    y = static_cast<float>(height) * 0.5f - (cy / cw) * (static_cast<float>(height) * 0.5f);
    return std::isfinite(x) && std::isfinite(y) &&
           std::fabs(x) < 50000.0f && std::fabs(y) < 50000.0f;
}

bool IsZeroVec(const ffx::Vec3& v) {
    return std::fabs(v.x) < 0.0001f && std::fabs(v.y) < 0.0001f && std::fabs(v.z) < 0.0001f;
}

void DrawSpan(HDC dc, int x1, int y1, int x2, int y2, COLORREF color, int thickness) {
    HPEN pen = CreatePen(PS_SOLID, thickness, color);
    HGDIOBJ old = SelectObject(dc, pen);
    MoveToEx(dc, x1, y1, nullptr);
    LineTo(dc, x2, y2);
    SelectObject(dc, old);
    DeleteObject(pen);
}

void DrawLine(HDC dc, float x1, float y1, float x2, float y2, COLORREF color) {
    const int ix1 = static_cast<int>(std::lround(x1));
    const int iy1 = static_cast<int>(std::lround(y1));
    const int ix2 = static_cast<int>(std::lround(x2));
    const int iy2 = static_cast<int>(std::lround(y2));
    DrawSpan(dc, ix1, iy1, ix2, iy2, COLOR_SHADOW, 5);
    DrawSpan(dc, ix1, iy1, ix2, iy2, color, 2);
}

}

namespace menu {

Overlay::~Overlay() {
    Destroy();
}

bool Overlay::Create(HINSTANCE instance, HFONT font) {
    font_ = font;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = OVERLAY_CLASS;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;

    hwnd_ = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
        OVERLAY_CLASS, L"", WS_POPUP, 0, 0, 100, 100,
        nullptr, nullptr, instance, this);
    if (!hwnd_) return false;
    SetLayeredWindowAttributes(hwnd_, RGB(0, 0, 0), 255, LWA_COLORKEY);
    return true;
}

void Overlay::Destroy() {
    if (hwnd_) {
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }
    shown_ = false;
}

void Overlay::Present(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode,
                      const ffx::SharedState& snapshot, bool snapshotValid,
                      const OverlayOptions& options) {
    snapshot_ = snapshot;
    snapshotValid_ = snapshotValid;
    options_ = options;
    UpdatePlacement(menuWindow, enabled, targetWindow, streamerMode);
    if (shown_) InvalidateRect(hwnd_, nullptr, FALSE);
}

void Overlay::UpdatePlacement(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode) {
    if (hwnd_ && streamerMode != streamerMode_) {
        SetWindowDisplayAffinity(hwnd_, streamerMode ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE);
        streamerMode_ = streamerMode;
    }

    const bool targetUsable = targetWindow && IsWindow(targetWindow) &&
                              IsWindowVisible(targetWindow) && !IsIconic(targetWindow);
    const bool inMatch = snapshotValid_ && snapshot_.state == ffx::STATE_IN_MATCH;
    GameViewport viewport;
    if (!enabled || !inMatch || !targetUsable || !GetGameViewport(targetWindow, viewport)) {
        if (shown_) {
            ShowWindow(hwnd_, SW_HIDE);
            shown_ = false;
        }
        return;
    }

    RECT current{};
    const bool changed = !shown_ || !GetWindowRect(hwnd_, &current) ||
                         current.left != viewport.origin.x || current.top != viewport.origin.y ||
                         current.right - current.left != viewport.width ||
                         current.bottom - current.top != viewport.height;
    if (changed) {
        SetWindowPos(hwnd_, HWND_TOPMOST, viewport.origin.x, viewport.origin.y,
                     viewport.width, viewport.height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        shown_ = true;
        if (menuWindow && IsWindowVisible(menuWindow))
            SetWindowPos(menuWindow, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

void Overlay::Draw(HDC dc, int width, int height) const {
    RECT all{0, 0, width, height};
    HBRUSH black = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(dc, &all, black);
    DeleteObject(black);
    if (!snapshotValid_ || snapshot_.state != ffx::STATE_IN_MATCH || snapshot_.playerCount == 0)
        return;

    HFONT oldFont = static_cast<HFONT>(SelectObject(dc, font_));
    SetBkMode(dc, TRANSPARENT);
    const int count = std::min<int>(snapshot_.playerCount, ffx::MAX_PLAYERS);
    for (int i = 0; i < count; ++i) DrawPlayer(dc, width, height, snapshot_.players[i]);
    SelectObject(dc, oldFont);
}

void Overlay::DrawPlayer(HDC dc, int width, int height, const ffx::PlayerSnapshot& player) const {
    using namespace ffx;
    if ((player.flags & FLAG_TEAMMATE) && !options_.team) return;
    if (player.flags & FLAG_DEAD) return;
    if (options_.maxDistance > 0 && player.distance > static_cast<float>(options_.maxDistance)) return;

    const COLORREF color = (player.flags & FLAG_TEAMMATE) ? COLOR_TEAM :
                           (player.flags & FLAG_KNOCKED) ? COLOR_KNOCKED : COLOR_ENEMY;
    float sx[MAX_BONE_POINTS]{}, sy[MAX_BONE_POINTS]{};
    bool valid[MAX_BONE_POINTS]{};
    for (int b = 0; b < MAX_BONE_POINTS; ++b) {
        if (!IsZeroVec(player.bones[b]))
            valid[b] = ProjectPoint(snapshot_.view, player.bones[b], width, height, sx[b], sy[b]);
    }
    if (!valid[BONE_HEAD]) return;

    float top = sy[BONE_HEAD], bottom = top;
    for (int b = BONE_KNEE_A; b <= BONE_HAND_WEAPON; ++b)
        if (valid[b]) bottom = std::max(bottom, sy[b]);
    if (valid[BONE_HIPS]) bottom = std::max(bottom, sy[BONE_HIPS]);
    if (bottom < top + 8.0f) return;

    const float boxHeight = bottom - top;
    const float boxWidth = boxHeight * 0.48f;
    const float left = sx[BONE_HEAD] - boxWidth * 0.5f;
    const float right = sx[BONE_HEAD] + boxWidth * 0.5f;
    const float topY = top, bottomY = bottom;
    if (right < -32 || left > width + 32 || bottomY < -32 || topY > height + 32) return;

    if (options_.skeleton && (player.flags & FLAG_SKELETON_VALID)) {
        auto segment = [&](int a, int b) {
            if (valid[a] && valid[b]) DrawLine(dc, sx[a], sy[a], sx[b], sy[b], color);
        };
        const Vec3& shoulderA = player.bones[BONE_SHOULDER_A];
        const Vec3& shoulderB = player.bones[BONE_SHOULDER_B];
        const Vec3& hips = player.bones[BONE_HIPS];
        if (valid[BONE_SHOULDER_A] && valid[BONE_SHOULDER_B] && valid[BONE_HIPS]) {
            const Vec3 neck{(shoulderA.x + shoulderB.x) * 0.5f,
                            (shoulderA.y + shoulderB.y) * 0.5f,
                            (shoulderA.z + shoulderB.z) * 0.5f};
            const Vec3 side{(shoulderB.x - shoulderA.x) * 0.3f,
                            (shoulderB.y - shoulderA.y) * 0.3f,
                            (shoulderB.z - shoulderA.z) * 0.3f};
            const Vec3 hipA{hips.x - side.x, hips.y - side.y, hips.z - side.z};
            const Vec3 hipB{hips.x + side.x, hips.y + side.y, hips.z + side.z};
            float nx = 0, ny = 0, hax = 0, hay = 0, hbx = 0, hby = 0;
            if (ProjectPoint(snapshot_.view, neck, width, height, nx, ny) &&
                ProjectPoint(snapshot_.view, hipA, width, height, hax, hay) &&
                ProjectPoint(snapshot_.view, hipB, width, height, hbx, hby)) {
                DrawLine(dc, sx[BONE_HEAD], sy[BONE_HEAD], nx, ny, color);
                DrawLine(dc, nx, ny, sx[BONE_HIPS], sy[BONE_HIPS], color);
                DrawLine(dc, nx, ny, sx[BONE_SHOULDER_A], sy[BONE_SHOULDER_A], color);
                DrawLine(dc, nx, ny, sx[BONE_SHOULDER_B], sy[BONE_SHOULDER_B], color);
                segment(BONE_SHOULDER_A, BONE_ELBOW_A);
                segment(BONE_ELBOW_A, BONE_HAND_A);
                segment(BONE_SHOULDER_B, BONE_ELBOW_B);
                segment(BONE_ELBOW_B, BONE_HAND_B);
                DrawLine(dc, sx[BONE_HIPS], sy[BONE_HIPS], hax, hay, color);
                DrawLine(dc, sx[BONE_HIPS], sy[BONE_HIPS], hbx, hby, color);
                if (valid[BONE_KNEE_A]) DrawLine(dc, hax, hay, sx[BONE_KNEE_A], sy[BONE_KNEE_A], color);
                if (valid[BONE_KNEE_B]) DrawLine(dc, hbx, hby, sx[BONE_KNEE_B], sy[BONE_KNEE_B], color);
                segment(BONE_KNEE_A, BONE_FOOT_A);
                segment(BONE_KNEE_B, BONE_FOOT_B);
            }
        }
    }

    if (options_.boxes) {
        HPEN pen = CreatePen(PS_SOLID, 2, color);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
        Rectangle(dc, static_cast<int>(left), static_cast<int>(topY),
                  static_cast<int>(right), static_cast<int>(bottomY));
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(pen);
    }

    if (options_.health && player.health > 0) {
        const int barX = static_cast<int>(left) - 8;
        const int barTop = static_cast<int>(topY);
        const int barBottom = static_cast<int>(bottomY);
        const int barHeight = std::max(1, barBottom - barTop);
        RECT back{barX, barTop, barX + 4, barBottom};
        RECT fill{barX, barBottom, barX + 4, barBottom};
        const float ratio = std::min(1.0f, std::max(0.0f, static_cast<float>(player.health) / 200.0f));
        fill.top = barBottom - static_cast<int>(std::lround(barHeight * ratio));
        SetBkColor(dc, RGB(20, 20, 20));
        ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &back, L"", 0, nullptr);
        SetBkColor(dc, color);
        ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &fill, L"", 0, nullptr);
    }

    const std::wstring name = options_.names ? Utf8ToWide(player.name) : L"";
    if (!name.empty()) {
        SIZE textSize{};
        GetTextExtentPoint32W(dc, name.c_str(), static_cast<int>(name.size()), &textSize);
        const int textX = static_cast<int>((left + right) * 0.5f) - textSize.cx / 2;
        const int textY = static_cast<int>(topY) - textSize.cy - 4;
        SetTextColor(dc, RGB(0, 0, 0));
        TextOutW(dc, textX + 1, textY + 1, name.c_str(), static_cast<int>(name.size()));
        SetTextColor(dc, color);
        TextOutW(dc, textX, textY, name.c_str(), static_cast<int>(name.size()));
    }
}

LRESULT CALLBACK Overlay::WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    auto* self = reinterpret_cast<Overlay*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lparam);
        self = static_cast<Overlay*>(create->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    switch (message) {
    case WM_NCHITTEST: return HTTRANSPARENT;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(window, &paint);
        RECT rect{};
        GetClientRect(window, &rect);
        if (self && rect.right > 0 && rect.bottom > 0) self->Draw(dc, rect.right, rect.bottom);
        EndPaint(window, &paint);
        return 0;
    }
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}

}
