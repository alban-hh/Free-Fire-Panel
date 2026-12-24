#pragma once

#include <imgui.h>

namespace shell::config {

inline constexpr char brand[] = "Bani Regedit";
inline constexpr char game[] = "Free Fire";
inline constexpr bool showGame = true;
inline constexpr bool tabIcons = true;

inline constexpr float desktopWidth = 568;
inline constexpr float desktopRowPadding = 8;

inline constexpr float windowWidth = 780;
inline constexpr float windowHeight = 560;
inline constexpr float sidebarWidth = 200;
inline constexpr float contentWidth = 540;

namespace color {

inline constexpr auto accent = IM_COL32(138, 211, 255, 255);
inline constexpr auto hover = IM_COL32(181, 228, 255, 255);
inline constexpr auto tint = IM_COL32(57, 83, 100, 255);
inline constexpr auto selected = IM_COL32(40, 52, 60, 255);

inline constexpr auto panel = IM_COL32(29, 30, 33, 255);
inline constexpr auto surface = IM_COL32(39, 40, 44, 255);
inline constexpr auto header = IM_COL32(48, 50, 55, 255);
inline constexpr auto line = IM_COL32(58, 60, 65, 255);
inline constexpr auto border = IM_COL32(77, 80, 86, 255);
inline constexpr auto track = IM_COL32(50, 52, 57, 255);

inline constexpr auto text = IM_COL32(237, 239, 243, 255);
inline constexpr auto secondary = IM_COL32(181, 185, 193, 255);
inline constexpr auto white = IM_COL32_WHITE;

}

}
