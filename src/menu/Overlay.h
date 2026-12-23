#pragma once

#include <windows.h>
#include "shared/Shared.h"

namespace menu {

struct OverlayOptions {
    bool boxes = true;
    bool skeleton = true;
    bool names = true;
    bool health = true;
    bool team = false;
    int maxDistance = 350;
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
    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
    void UpdatePlacement(HWND menuWindow, bool enabled, HWND targetWindow, bool streamerMode);
    void Draw(HDC dc, int width, int height) const;
    void DrawPlayer(HDC dc, int width, int height, const ffx::PlayerSnapshot& player) const;

    HWND hwnd_ = nullptr;
    HFONT font_ = nullptr;
    bool shown_ = false;
    bool streamerMode_ = false;
    bool snapshotValid_ = false;
    ffx::SharedState snapshot_{};
    OverlayOptions options_{};
};

}
