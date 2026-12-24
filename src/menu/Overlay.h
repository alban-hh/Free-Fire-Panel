#pragma once

#include <windows.h>
#include <string>
#include "shared/Shared.h"

namespace menu {

struct OverlayOptions {
    bool boxes = true;
    bool skeleton = true;
    bool names = true;
    bool health = true;
    bool team = false;
    bool lines = true;
    bool counter = true;
    int colorIndex = 0;
};

class Overlay {
public:
    ~Overlay();

    bool Create(HINSTANCE instance, HFONT font);
    void Destroy();
    void Present(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode,
                 const ffx::SharedState& snapshot, bool snapshotValid,
                 const OverlayOptions& options);

private:
    static constexpr int NAME_CACHE_SIZE = 96;

    struct CachedName {
        uint64_t address = 0;
        char utf8[ffx::NAME_LENGTH]{};
        std::wstring wide;
        SIZE size{0, 0};
    };

    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
    bool UpdatePlacement(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode);
    bool EnsureBackbuffer(int width, int height);
    void Draw(HDC dc, int width, int height);
    void DrawContent(HDC dc, int width, int height);
    void DrawPlayer(HDC dc, int width, int height, const ffx::PlayerSnapshot& player);
    const CachedName& GetCachedName(HDC dc, uint64_t address, const char* utf8);

    HWND hwnd_ = nullptr;
    HFONT font_ = nullptr;
    HFONT counterFont_ = nullptr;
    HDC backDc_ = nullptr;
    HBITMAP backBitmap_ = nullptr;
    HGDIOBJ backOriginalBitmap_ = nullptr;
    int backWidth_ = 0;
    int backHeight_ = 0;

    HPEN thinPens_[3]{};
    HPEN shadowPen_ = nullptr;
    HBRUSH colorBrushes_[3]{};
    HBRUSH blackBrush_ = nullptr;
    HBRUSH healthBackBrush_ = nullptr;
    HBRUSH healthBrush_ = nullptr;
    int appliedColorIndex_ = -1;

    bool shown_ = false;
    bool streamerMode_ = false;
    bool snapshotValid_ = false;
    ffx::SharedState snapshot_{};
    OverlayOptions options_{};

    CachedName nameCache_[NAME_CACHE_SIZE]{};
    int nextNameSlot_ = 0;
};

}
