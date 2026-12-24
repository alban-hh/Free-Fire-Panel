# Menu & UI notes

## Shell integration (`alban-hh/imgui-menu` updated PC version)
- Vendored only needed files into `third_party/imgui-menu` and ImGui `v1.91.9b` into `third_party/imgui` (full ImGui examples/backends committed — fine).
- Removed login, profiles, dropdown/radio/text_field, extra pages. `src/menu/pages.cpp` inside vendored shell replaced with stub `Menu::Menu(bool) {}` or pages provided by `App` via `shellMenu.addPage`.
- Fonts: `third_party/imgui-menu/generated/font_data.hpp` arrays must be **non-const** `static unsigned char` (required by `AddFontFromMemoryTTF`).
- Build uses `/bigobj`, `/DUNICODE /D_UNICODE /DNOMINMAX`, libs `user32 gdi32 psapi advapi winmm d3d11 dxgi d3dcompiler dwmapi`. Manifest embedded via `mt` after link with `/MANIFEST:NO` (elevated UAC manifest, FileDescription `Bani Regedit`).
- Layout mode: `shell::LayoutMode::Window` -> real native `WS_OVERLAPPEDWINDOW` window (not inside a container). Dark title bar via `DwmSetWindowAttribute` in `MatchTitleBar`.
- Menu brand/title: `Bani Regedit vX.Y.Z - Free Fire` (`src/menu/Version.h` drives `FFMenu.rc` VERSIONINFO too). Pages: `ESP` (eye icon), `Aimbot` (aim icon).

## Bugs fixed in menu
1. **Aimbot/ESP froze when menu minimized**: loop did `if (IsIconic(window_)) { WaitMessage(); continue; }` BEFORE `RenderTick()` -> `UpdateAimbotCommand` stopped updating `aim.requestTick`, reader dropped command after 500 ms, ESP stopped refreshing. Fixed: run `RenderTick()` every >=8 ms BEFORE the minimize check (`Sleep(10)` when minimized, skip only `RenderFrame`).
2. **Menu wouldn't go behind other windows/tabs (user had to minimize)**: shell `options.alwaysOnTop` defaulted to `true` (`App::ApplyWindowOptions` kept setting `HWND_TOPMOST`), AND `Overlay::UpdatePlacement` called `SetWindowPos(menuWindow, HWND_TOPMOST, ...)` whenever overlay moved/resized. Fixed in v1.4.1: `alwaysOnTop = false` default and removed overlay's forced `HWND_TOPMOST` on menu window.
3. **Overlay GDI windows**: overlay is separate `WS_POPUP` layered window (`OVERLAY_CLASS`) positioned over game's largest visible child window (`GetGameViewport`). Uses color-key transparency `RGB(0,0,0)` with black backbuffer (`SRCCOPY`), `WDA_EXCLUDEFROMCAPTURE` optional, `WS_EX_TRANSPARENT | WS_EX_NOACTIVATE` so clicks pass through.
4. **Screenshots for checking UI**: `PrintWindow` gives a blank/white image for D3D11 flip-model swapchains. Use `SetForegroundWindow` + `Graphics.CopyFromScreen` on window rect. Note `(Get-Process BaniRegedit).MainWindowHandle` can point at overlay window if menu minimized — use window title `'Bani Regedit'` via EnumWindows.

## Controls extensions
- Added `Controls::swatches(const char* title, int& selected)` in `third_party/imgui-menu/src/ui/controls.cpp` (6 color boxes, white border on selected, `hit` via `InvisibleButton`, uses shell `row()` layout).
- `Controls::row(height)` returns padded rect; keep added rows consistent with existing page height (~560px window) or rely on shell scroll.
