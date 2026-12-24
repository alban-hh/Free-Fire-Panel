#include "Overlay.h"
#include "UiUtils.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace {

constexpr COLORREF COLOR_TEAM = RGB(75, 235, 155);
constexpr COLORREF COLOR_KNOCKED = RGB(255, 190, 60);
constexpr COLORREF COLOR_SHADOW = RGB(0, 0, 0);
constexpr COLORREF COLOR_HEALTH = RGB(55, 225, 105);
constexpr COLORREF ESP_PRESETS[] = {
    RGB(255, 78, 92),  RGB(205, 95, 255), RGB(60, 215, 255),
    RGB(255, 210, 60), RGB(255, 140, 50), RGB(245, 245, 245),
};
constexpr wchar_t OVERLAY_CLASS[] = L"FFExternalOverlayWindow";

COLORREF EspColor(int index) {
    constexpr int count = static_cast<int>(sizeof(ESP_PRESETS) / sizeof(ESP_PRESETS[0]));
    return ESP_PRESETS[index >= 0 && index < count ? index : 0];
}

COLORREF ColorForIndex(int index) {
    if (index == 1) return COLOR_TEAM;
    if (index == 2) return COLOR_KNOCKED;
    return EspColor(0);
}

struct GameViewport {
    int width = 0;
    int height = 0;
    POINT origin{0, 0};
};

struct ViewportSearch {
    HWND best = nullptr;
    LONG bestArea = 0;
};

struct Segment {
    int x1, y1, x2, y2;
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

bool ProjectPoint(const float m[16], const ffx::Vec3& point, float halfWidth, float halfHeight,
                  float& x, float& y) {
    const float cx = point.x * m[0] + point.y * m[4] + point.z * m[8] + m[12];
    const float cy = point.x * m[1] + point.y * m[5] + point.z * m[9] + m[13];
    const float cw = point.x * m[3] + point.y * m[7] + point.z * m[11] + m[15];
    if (cw < 0.001f) return false;
    const float invW = 1.0f / cw;
    x = halfWidth + cx * invW * halfWidth;
    y = halfHeight - cy * invW * halfHeight;
    return std::isfinite(x) && std::isfinite(y) &&
           std::fabs(x) < 50000.0f && std::fabs(y) < 50000.0f;
}

bool IsZeroVec(const ffx::Vec3& v) {
    return std::fabs(v.x) < 0.0001f && std::fabs(v.y) < 0.0001f && std::fabs(v.z) < 0.0001f;
}

void DrawSegments(HDC dc, const Segment* segments, int count, HPEN shadowPen, HPEN colorPen) {
    if (count <= 0) return;
    HGDIOBJ oldPen = SelectObject(dc, shadowPen);
    for (int i = 0; i < count; ++i) {
        MoveToEx(dc, segments[i].x1, segments[i].y1, nullptr);
        LineTo(dc, segments[i].x2, segments[i].y2);
    }
    SelectObject(dc, colorPen);
    for (int i = 0; i < count; ++i) {
        MoveToEx(dc, segments[i].x1, segments[i].y1, nullptr);
        LineTo(dc, segments[i].x2, segments[i].y2);
    }
    SelectObject(dc, oldPen);
}

bool SameOptions(const menu::OverlayOptions& a, const menu::OverlayOptions& b) {
    return a.boxes == b.boxes && a.skeleton == b.skeleton && a.names == b.names &&
           a.health == b.health && a.team == b.team && a.lines == b.lines &&
           a.counter == b.counter && a.colorIndex == b.colorIndex;
}

}

namespace menu {

Overlay::~Overlay() {
    Destroy();
}

bool Overlay::Create(HINSTANCE instance, HFONT font) {
    font_ = font;
    counterFont_ = CreateFontW(-20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                               DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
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

    for (int i = 0; i < 3; ++i) {
        thinPens_[i] = CreatePen(PS_SOLID, 2, i == 0 ? EspColor(0) : ColorForIndex(i));
        colorBrushes_[i] = CreateSolidBrush(i == 0 ? EspColor(0) : ColorForIndex(i));
    }
    shadowPen_ = CreatePen(PS_SOLID, 5, COLOR_SHADOW);
    blackBrush_ = CreateSolidBrush(RGB(0, 0, 0));
    healthBackBrush_ = CreateSolidBrush(RGB(20, 20, 20));
    healthBrush_ = CreateSolidBrush(COLOR_HEALTH);
    return true;
}

void Overlay::Destroy() {
    if (hwnd_) {
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }
    if (backDc_) {
        if (backOriginalBitmap_) SelectObject(backDc_, backOriginalBitmap_);
        DeleteDC(backDc_);
        backDc_ = nullptr;
    }
    if (backBitmap_) {
        DeleteObject(backBitmap_);
        backBitmap_ = nullptr;
    }
    backOriginalBitmap_ = nullptr;
    backWidth_ = backHeight_ = 0;
    shown_ = false;

    for (int i = 0; i < 3; ++i) {
        if (thinPens_[i]) DeleteObject(thinPens_[i]);
        if (colorBrushes_[i]) DeleteObject(colorBrushes_[i]);
        thinPens_[i] = nullptr;
        colorBrushes_[i] = nullptr;
    }
    if (shadowPen_) DeleteObject(shadowPen_);
    if (blackBrush_) DeleteObject(blackBrush_);
    if (healthBackBrush_) DeleteObject(healthBackBrush_);
    if (healthBrush_) DeleteObject(healthBrush_);
    if (counterFont_) DeleteObject(counterFont_);
    counterFont_ = nullptr;
    shadowPen_ = nullptr;
    blackBrush_ = nullptr;
    healthBackBrush_ = nullptr;
    healthBrush_ = nullptr;
    appliedColorIndex_ = -1;
}

void Overlay::Present(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode,
                      const ffx::SharedState& snapshot, bool snapshotValid,
                      const OverlayOptions& options) {
    const bool contentChanged = snapshot_.frameCounter != snapshot.frameCounter ||
                                snapshot_.state != snapshot.state ||
                                snapshot_.playerCount != snapshot.playerCount ||
                                snapshotValid_ != snapshotValid;
    const bool optionsChanged = !SameOptions(options_, options);
    snapshot_ = snapshot;
    snapshotValid_ = snapshotValid;
    options_ = options;
    const bool placementChanged = UpdatePlacement(menuWindow, enabled, targetWindow, streamerMode);
    if (shown_ && (contentChanged || optionsChanged || placementChanged))
        InvalidateRect(hwnd_, nullptr, FALSE);
}

bool Overlay::UpdatePlacement(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode) {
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
            return true;
        }
        return false;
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
    }
    return changed;
}

bool Overlay::EnsureBackbuffer(int width, int height) {
    if (backDc_ && backBitmap_ && backWidth_ == width && backHeight_ == height) return true;
    if (!backDc_) backDc_ = CreateCompatibleDC(nullptr);
    if (!backDc_) return false;

    HDC screen = GetDC(nullptr);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, width, height);
    if (screen) ReleaseDC(nullptr, screen);
    if (!bitmap) return false;

    if (backOriginalBitmap_) SelectObject(backDc_, backOriginalBitmap_);
    if (backBitmap_) DeleteObject(backBitmap_);
    backBitmap_ = bitmap;
    backOriginalBitmap_ = SelectObject(backDc_, backBitmap_);
    backWidth_ = width;
    backHeight_ = height;
    return true;
}

void Overlay::Draw(HDC dc, int width, int height) {
    if (EnsureBackbuffer(width, height)) {
        DrawContent(backDc_, width, height);
        BitBlt(dc, 0, 0, width, height, backDc_, 0, 0, SRCCOPY);
    } else {
        DrawContent(dc, width, height);
    }
}

void Overlay::DrawContent(HDC dc, int width, int height) {
    if (appliedColorIndex_ != options_.colorIndex) {
        if (thinPens_[0]) DeleteObject(thinPens_[0]);
        if (colorBrushes_[0]) DeleteObject(colorBrushes_[0]);
        thinPens_[0] = CreatePen(PS_SOLID, 2, EspColor(options_.colorIndex));
        colorBrushes_[0] = CreateSolidBrush(EspColor(options_.colorIndex));
        appliedColorIndex_ = options_.colorIndex;
    }
    RECT all{0, 0, width, height};
    FillRect(dc, &all, blackBrush_);
    if (!snapshotValid_ || snapshot_.state != ffx::STATE_IN_MATCH) return;

    HGDIOBJ oldFont = SelectObject(dc, font_);
    SetBkMode(dc, TRANSPARENT);
    const int count = std::min<int>(snapshot_.playerCount, ffx::MAX_PLAYERS);
    int totalEnemies = 0;
    for (int i = 0; i < count; ++i) {
        const auto& p = snapshot_.players[i];
        if ((p.flags & ffx::FLAG_TEAMMATE) == 0 && (p.flags & ffx::FLAG_DEAD) == 0 &&
            !IsZeroVec(p.bones[ffx::BONE_HEAD]) && p.distance <= 200.0f)
            ++totalEnemies;
        DrawPlayer(dc, width, height, p);
    }

    if (options_.counter) {
        HGDIOBJ oldFontObj = SelectObject(dc, counterFont_ ? counterFont_ : font_);
        wchar_t text[32]{};
        swprintf_s(text, L"Enemies: %d", totalEnemies);
        SIZE size{};
        GetTextExtentPoint32W(dc, text, static_cast<int>(wcslen(text)), &size);
        const int x = width / 2 - size.cx / 2;
        const int y = 12;
        SetTextColor(dc, COLOR_SHADOW);
        for (int dx = -2; dx <= 2; ++dx)
            for (int dy = -2; dy <= 2; ++dy)
                if (dx || dy) TextOutW(dc, x + dx, y + dy, text, static_cast<int>(wcslen(text)));
        SetTextColor(dc, RGB(255, 255, 255));
        TextOutW(dc, x, y, text, static_cast<int>(wcslen(text)));
        SelectObject(dc, oldFontObj);
    }
    SelectObject(dc, oldFont);
}

const Overlay::CachedName& Overlay::GetCachedName(HDC dc, uint64_t address, const char* utf8) {
    int slot = -1, freeSlot = -1;
    for (int i = 0; i < NAME_CACHE_SIZE; ++i) {
        if (nameCache_[i].address == address) {
            if (std::strcmp(nameCache_[i].utf8, utf8) == 0) return nameCache_[i];
            slot = i;
            break;
        }
        if (!nameCache_[i].address && freeSlot < 0) freeSlot = i;
    }
    if (slot < 0) slot = freeSlot >= 0 ? freeSlot : (nextNameSlot_++ % NAME_CACHE_SIZE);

    CachedName& entry = nameCache_[slot];
    entry.address = address;
    entry.utf8[0] = 0;
    strncpy_s(entry.utf8, utf8, _TRUNCATE);
    entry.wide = Utf8ToWide(entry.utf8);
    GetTextExtentPoint32W(dc, entry.wide.c_str(), static_cast<int>(entry.wide.size()), &entry.size);
    return entry;
}

void Overlay::DrawPlayer(HDC dc, int width, int height, const ffx::PlayerSnapshot& player) {
    using namespace ffx;
    if ((player.flags & FLAG_TEAMMATE) && !options_.team) return;
    if (player.flags & FLAG_DEAD) return;

    const int colorIndex = (player.flags & FLAG_TEAMMATE) ? 1 : (player.flags & FLAG_KNOCKED) ? 2 : 0;
    float sx[MAX_BONE_POINTS]{}, sy[MAX_BONE_POINTS]{};
    bool valid[MAX_BONE_POINTS]{};
    const float halfWidth = static_cast<float>(width) * 0.5f;
    const float halfHeight = static_cast<float>(height) * 0.5f;
    for (int b = 0; b < MAX_BONE_POINTS; ++b) {
        if (!IsZeroVec(player.bones[b]))
            valid[b] = ProjectPoint(snapshot_.view, player.bones[b], halfWidth, halfHeight, sx[b], sy[b]);
    }
    if (!valid[BONE_HEAD]) return;

    float top = sy[BONE_HEAD], bottom = top;
    for (int b : {BONE_HIPS, BONE_KNEE_A, BONE_KNEE_B, BONE_FOOT_A, BONE_FOOT_B})
        if (valid[b]) bottom = std::max(bottom, sy[b]);
    if (bottom < top + 4.0f) return;

    const float boxHeight = bottom - top;
    const float boxWidth = boxHeight * 0.48f;
    const float left = sx[BONE_HEAD] - boxWidth * 0.5f;
    const float right = sx[BONE_HEAD] + boxWidth * 0.5f;
    const float topY = top, bottomY = bottom;
    if (right < -32 || left > width + 32 || bottomY < -32 || topY > height + 32) return;

    if (options_.lines && !(player.flags & FLAG_TEAMMATE)) {
        const float lineEndX = std::min<float>(static_cast<float>(width) - 2,
                                     std::max<float>(2, (left + right) * 0.5f));
        const float lineEndY = std::min<float>(static_cast<float>(height) - 2, std::max<float>(0, topY));
        Segment line{static_cast<int>(halfWidth), 0,
                     static_cast<int>(lineEndX), static_cast<int>(lineEndY)};
        DrawSegments(dc, &line, 1, shadowPen_, thinPens_[0]);
    }

    if (options_.skeleton) {
        Segment segments[20]{};
        int segmentCount = 0;
        auto add = [&](float x1, float y1, float x2, float y2) {
            if (segmentCount < 20)
                segments[segmentCount++] = {static_cast<int>(std::lround(x1)),
                                            static_cast<int>(std::lround(y1)),
                                            static_cast<int>(std::lround(x2)),
                                            static_cast<int>(std::lround(y2))};
        };
        auto boneSegment = [&](int a, int b) {
            if (valid[a] && valid[b]) add(sx[a], sy[a], sx[b], sy[b]);
        };

        const int spineTop = valid[BONE_NECK] ? BONE_NECK : BONE_HEAD;
        if (valid[BONE_NECK]) boneSegment(BONE_HEAD, BONE_NECK);
        boneSegment(spineTop, BONE_HIPS);
        boneSegment(BONE_SHOULDER_A, spineTop);
        boneSegment(BONE_SHOULDER_B, spineTop);
        boneSegment(BONE_SHOULDER_A, BONE_ELBOW_A);
        boneSegment(BONE_ELBOW_A, BONE_HAND_A);
        boneSegment(BONE_SHOULDER_B, BONE_ELBOW_B);
        boneSegment(BONE_ELBOW_B, BONE_HAND_B);
        boneSegment(BONE_HIPS, BONE_KNEE_A);
        boneSegment(BONE_KNEE_A, BONE_FOOT_A);
        boneSegment(BONE_HIPS, BONE_KNEE_B);
        boneSegment(BONE_KNEE_B, BONE_FOOT_B);
        DrawSegments(dc, segments, segmentCount, shadowPen_, thinPens_[colorIndex]);
    }

    if (options_.boxes) {
        HGDIOBJ oldPen = SelectObject(dc, thinPens_[colorIndex]);
        HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
        Rectangle(dc, static_cast<int>(left), static_cast<int>(topY),
                  static_cast<int>(right), static_cast<int>(bottomY));
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
    }

    if (options_.health && player.health > 0) {
        const int barX = static_cast<int>(left) - 8;
        const int barTop = static_cast<int>(topY);
        const int barBottom = static_cast<int>(bottomY);
        const int barHeight = std::max(1, barBottom - barTop);
        const float ratio = std::min(1.0f, std::max(0.0f, static_cast<float>(player.health) / 200.0f));
        RECT back{barX, barTop, barX + 4, barBottom};
        RECT fill{barX, barBottom - static_cast<int>(std::lround(barHeight * ratio)), barX + 4, barBottom};
        FillRect(dc, &back, healthBackBrush_);
        FillRect(dc, &fill, healthBrush_);
    }

    if (options_.names && player.name[0]) {
        const CachedName& cached = GetCachedName(dc, player.address, player.name);
        if (!cached.wide.empty()) {
            const int textX = static_cast<int>((left + right) * 0.5f) - cached.size.cx / 2;
            const int textY = static_cast<int>(topY) - cached.size.cy - 4;
            SetTextColor(dc, RGB(0, 0, 0));
            TextOutW(dc, textX + 1, textY + 1, cached.wide.c_str(), static_cast<int>(cached.wide.size()));
            SetTextColor(dc, colorIndex == 0 ? EspColor(options_.colorIndex) : ColorForIndex(colorIndex));
            TextOutW(dc, textX, textY, cached.wide.c_str(), static_cast<int>(cached.wide.size()));
        }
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
