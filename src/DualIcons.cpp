#include "DualIcons.hpp"
#include "Hacks.hpp"
#include <algorithm>

using namespace geode::prelude;

namespace dual {

bool active(PlayerObject* player) {
    return player && hacks::state().dual && player->isPlayer2();
}

bool colorsActive(PlayerObject* player) {
    return active(player) && hacks::state().dualColors;
}

static int iconId(int mode) {
    return std::clamp(hacks::state().dualIcons[mode], 1, hacks::kDualMax[mode]);
}

int frameFor(PlayerObject* player, int mode, int original) {
    if (!active(player)) return original;
    return iconId(mode);
}

ccColor3B color(int id) {
    return GameManager::get()->colorForIdx(std::clamp(id, 0, hacks::kMaxColorId));
}

void apply(PlayerObject* p) {
    if (!active(p)) return;
    auto& s = hacks::state();

    p->updatePlayerFrame(iconId(0));
    p->updatePlayerShipFrame(iconId(1));
    p->updatePlayerRollFrame(iconId(2));
    p->updatePlayerBirdFrame(iconId(3));
    p->updatePlayerDartFrame(iconId(4));
    if (p->m_robotSprite) p->updatePlayerRobotFrame(iconId(5));
    if (p->m_spiderSprite) p->updatePlayerSpiderFrame(iconId(6));
    p->updatePlayerSwingFrame(iconId(7));
    p->updatePlayerJetpackFrame(iconId(8));

    if (s.dualColors) {
        p->setColor(color(s.dualColor1));
        p->setSecondColor(color(s.dualColor2));
        p->m_hasGlow = s.dualGlow;
        p->enableCustomGlowColor(color(s.dualGlowColor));
        p->updatePlayerGlow();
        p->updateGlowColor();
    }
}

} // namespace dual
