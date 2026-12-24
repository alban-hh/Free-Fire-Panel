#pragma once

#include <shell/config.hpp>

namespace shell {

struct Options {
    bool tabIcons = config::tabIcons;
    bool showGame = config::showGame;
    bool lockPosition = false;
    bool alwaysOnTop = true;
    float menuScale = 100;
    float opacity = 100;
};

}
