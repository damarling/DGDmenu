#pragma once
#include <Geode/Geode.hpp>

// "Separate Dual Icons": gives the second player its own icons and colours.
namespace dual {
    // True if this is player 2 and the hack is enabled.
    bool active(PlayerObject* player);
    // True if this is player 2 and the custom colours are enabled as well.
    bool colorsActive(PlayerObject* player);
    // Icon id player 2 should use for `mode` (0 cube ... 8 jetpack); `original` if not active.
    int frameFor(PlayerObject* player, int mode, int original);
    // GD colour for a colour id.
    cocos2d::ccColor3B color(int id);
    // Applies all of player 2's icons/colours to the given player.
    void apply(PlayerObject* player);
}
