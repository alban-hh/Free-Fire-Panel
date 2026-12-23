#pragma once

#include "game.h"
#include "shared.h"

#include <Windows.h>

class Overlay {
public:
    Overlay() = default;
    ~Overlay();

    bool Create();
    void Destroy();
    void Render(const GameSnapshot& snapshot, const shared::Bridge& config);
    void Clear();
    void ProcessMessages();

private:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    void Paint();
    bool SyncToEmulator();
    void DrawPlayer(const GameSnapshot& snapshot, const PlayerState& player,
                    const shared::Bridge& config, int width, int height);
    void Line(Vec2 a, Vec2 b, COLORREF color, int thickness = 1);

    HWND window_{};
    HWND emulator_{};
    HDC buffer_{};
    HBITMAP bitmap_{};
    HBITMAP oldBitmap_{};
    HFONT font_{};
    int width_{};
    int height_{};
};
