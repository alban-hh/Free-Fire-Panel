#pragma once

#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

#include "Overlay.h"
#include "SharedClient.h"

namespace shell {
class Menu;
namespace ui {
class Controls;
}
}

namespace menu {

class App {
public:
    App() = default;
    ~App() = default;
    int Run(HINSTANCE instance, int showCommand);

private:
    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
    LRESULT HandleMessage(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

    bool InitGraphics(HWND window);
    bool CreateRenderTarget();
    void RescaleFonts(UINT dpi);
    void ApplyWindowOptions(shell::Menu& shellMenu);
    bool RenderFrame(shell::Menu& shellMenu);

    void RenderTick();
    void ConnectionTick();
    void UpdateAimbotCommand();
    void UpdateOverlay();
    void DrawEspPage(shell::ui::Controls& ui);
    void DrawAimbotPage(shell::ui::Controls& ui);
    void ResetTargetConnection();

    HINSTANCE instance_ = nullptr;
    HWND window_ = nullptr;
    UINT dpi_ = 96;
    bool graphicsReady_ = false;
    bool topmostApplied_ = false;
    bool appliedTopmost_ = false;
    shell::Menu* menuPtr_ = nullptr;

    Microsoft::WRL::ComPtr<ID3D11Device> device_;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context_;
    Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain_;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> targetView_;
    LONG renderWidth_ = 0;
    LONG renderHeight_ = 0;

    HFONT overlayFont_ = nullptr;
    Overlay overlay_;
    SharedClient shared_;
    HWND target_ = nullptr;
    DWORD targetPid_ = 0;
    uint64_t lastInjectTick_ = 0;
    DWORD injectedPid_ = 0;
    uint64_t tickCount_ = 0;
    bool snapshotValid_ = false;
    bool lastInjectionOk_ = false;
    DWORD lastInjectError_ = 0;
    int lastInjectStage_ = 0;
    wchar_t readerDll_[MAX_PATH]{};
    ffx::SharedState snapshot_{};

    bool espEnabled_ = true;
    bool boxes_ = true;
    bool skeleton_ = true;
    bool names_ = true;
    bool health_ = true;
    bool team_ = false;
    bool lines_ = true;
    bool counter_ = true;
    bool streamer_ = false;
    bool aimbot_ = false;
    float maxDistance_ = 350.0f;
};

}
