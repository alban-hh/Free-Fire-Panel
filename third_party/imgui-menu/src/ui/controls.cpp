#include "ui/controls.hpp"

#include <cmath>
#include <cstdio>

namespace shell::ui {

Controls::Controls(bool swiping, float spacing)
    : swiping(swiping), spacing(spacing), inset(theme.sidebar ? px(28) : px(12, 18)) {}

float Controls::span() const {
    const float w = ImGui::GetContentRegionAvail().x - 2 * inset;
    return theme.window ? std::min(w, px(config::contentWidth)) : w;
}

Rect Controls::row(float height) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float available = ImGui::GetContentRegionAvail().x;
    const float h = std::floor(px(height, height + config::desktopRowPadding) * spacing);
    ImGui::Dummy({available, h});
    // pa sidebar rreshtat rrine ne mes te dritares se gjere
    const float w = span();
    const bool centered = theme.window && !theme.sidebar;
    return {pos.x + (centered ? std::floor((available - w) / 2) : inset), pos.y, w, h};
}

void Controls::swatches(const char* title, int& selected) {
    static const ImU32 kColors[] = {
        IM_COL32(255, 78, 92, 255),  IM_COL32(205, 95, 255, 255),
        IM_COL32(60, 215, 255, 255), IM_COL32(255, 210, 60, 255),
        IM_COL32(255, 140, 50, 255), IM_COL32(245, 245, 245, 255),
    };
    constexpr int kCount = static_cast<int>(sizeof(kColors) / sizeof(kColors[0]));
    if (selected < 0 || selected >= kCount) selected = 0;

    auto r = row(40);
    label(theme.body, title, r.x, r.center(), color::text);

    const float swatchW = px(46), gap = px(10), boxH = px(26);
    float x = r.right() - kCount * swatchW - (kCount - 1) * gap;
    for (int i = 0; i < kCount; ++i) {
        Rect box{x, r.center() - boxH * 0.5f, swatchW, boxH};
        char id[16]{};
        std::snprintf(id, sizeof(id), "##sw%d", i);
        const bool pressed = hit({box.x, r.y, box.w, r.h}, id);
        fill(box, kColors[i], 5);
        if (i == selected)
            ImGui::GetWindowDrawList()->AddRect({box.x - px(2), box.y - px(2)},
                                                {box.right() + px(2), box.y + box.h + px(2)},
                                                color::text, px(7), 0, px(2));
        if (pressed && !swiping) selected = i;
        x += swatchW + gap;
    }
}

}
