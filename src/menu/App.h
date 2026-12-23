#pragma once

#include <windows.h>
#include "Overlay.h"
#include "SharedClient.h"

namespace menu {

class App {
public:
    int Run(HINSTANCE instance, int showCommand);

private:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
    LRESULT HandleMessage(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
    void CreateMenuControls(HWND window);
    void CreateFonts();
    void DestroyFonts();

    void RenderTick();
    void ConnectionTick();
    void UpdateAimbotCommand();
    void UpdateStatusText();
    void UpdateOverlay();
    void ResetTargetConnection();

    HINSTANCE instance_ = nullptr;
    HWND window_ = nullptr;
    HFONT fontBody_ = nullptr;
    HFONT fontHeader_ = nullptr;
    HFONT fontSmall_ = nullptr;
    Overlay overlay_;
    SharedClient shared_;
    HWND target_ = nullptr;
    DWORD targetPid_ = 0;
    uint64_t lastInjectTick_ = 0;
    uint64_t tickCount_ = 0;
    bool snapshotValid_ = false;
    bool lastInjectionOk_ = false;
    DWORD lastInjectError_ = 0;
    int lastInjectStage_ = 0;
    wchar_t readerDll_[MAX_PATH]{};
    ffx::SharedState snapshot_{};
};

}
