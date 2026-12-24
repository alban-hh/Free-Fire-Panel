#include <shell/menu.hpp>

#include "menu/layout.hpp"

#include <algorithm>
#include <cmath>

namespace shell {

using namespace ui;

void Menu::window(Rect area) {
    fill(area, color::panel);
    if (theme.sidebar) {
        // ne dritare shume te gjere sidebari dhe faqja rrine bashke ne mes
        const float page = px(config::sidebarWidth + config::contentWidth + 56);
        const float side = std::floor(std::max(0.f, area.w - page) / 2) + px(config::sidebarWidth);
        sidebar({area.x, area.y, side, area.h});
        body({area.x + side, area.y, area.w - side, area.h}, 1);
    } else {
        tabs(0);
        body({area.x, area.y + tabHeight(), area.w, area.h - tabHeight()}, 1);
    }
}

}
