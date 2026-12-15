#include "DualIconsSettings.hpp"

using namespace geode::prelude;

DualIconsSettings* DualIconsSettings::create() {
    auto ret = new DualIconsSettings();
    if (ret->setupPopup()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

static StepRow iconRow(char const* label, int mode) {
    StepRow r;
    r.label = label;
    r.min = 1.f;
    r.max = static_cast<float>(hacks::kDualMax[mode]);
    r.step = 1.f;
    r.bigStep = 10.f;
    r.decimals = 0;
    r.get = [mode] { return static_cast<float>(hacks::state().dualIcons[mode]); };
    r.set = [mode](float v) {
        auto& s = hacks::state();
        s.dualIcons[mode] = static_cast<int>(std::lround(v));
        s.save();
    };
    return r;
}

bool DualIconsSettings::setupPopup() {
    if (!this->initBase(380.f, 290.f, "Separate Dual Icons")) return false;

    // Two columns that adapt to the popup width.
    float margin = 14.f;
    float gap = 8.f;
    float colW = (m_size.width - margin * 2.f - gap) / 2.f;
    float leftX = margin;
    float rightX = margin + colW + gap;
    float vw = 30.f;
    float rowStep = 28.f;
    float top = m_size.height - 62.f;

    // Player 2's icon for each game mode.
    this->addStepper(iconRow("Cube", 0),   leftX,  leftX + colW,  top - rowStep * 0, vw);
    this->addStepper(iconRow("Ship", 1),   leftX,  leftX + colW,  top - rowStep * 1, vw);
    this->addStepper(iconRow("Ball", 2),   leftX,  leftX + colW,  top - rowStep * 2, vw);
    this->addStepper(iconRow("UFO", 3),    leftX,  leftX + colW,  top - rowStep * 3, vw);
    this->addStepper(iconRow("Wave", 4),   leftX,  leftX + colW,  top - rowStep * 4, vw);
    this->addStepper(iconRow("Robot", 5),  rightX, rightX + colW, top - rowStep * 0, vw);
    this->addStepper(iconRow("Spider", 6), rightX, rightX + colW, top - rowStep * 1, vw);
    this->addStepper(iconRow("Swing", 7),  rightX, rightX + colW, top - rowStep * 2, vw);
    this->addStepper(iconRow("Jetpack", 8), rightX, rightX + colW, top - rowStep * 3, vw);

    // Colours.
    float y1 = top - rowStep * 5 - 4.f;
    float y2 = y1 - rowStep;
    float y3 = y2 - rowStep;
    auto& s = hacks::state();

    this->addToggle("Custom Colors", s.dualColors, boolSetter(&hacks::State::dualColors),
                    leftX, leftX + colW - 14.f, y1, colW - 48.f);
    this->addToggle("Glow", s.dualGlow, boolSetter(&hacks::State::dualGlow),
                    rightX, rightX + colW - 14.f, y1, colW - 48.f);

    this->addStepper(intRow("Main", &hacks::State::dualColor1, 0, hacks::kMaxColorId, 1, 10),
                     leftX, leftX + colW, y2, vw);
    this->addStepper(intRow("Second", &hacks::State::dualColor2, 0, hacks::kMaxColorId, 1, 10),
                     rightX, rightX + colW, y2, vw);
    this->addStepper(intRow("Glow", &hacks::State::dualGlowColor, 0, hacks::kMaxColorId, 1, 10),
                     leftX, leftX + colW, y3, vw);

    this->addLabel("Applies when a level starts.", "chatFont.fnt", 0.45f,
                   rightX + colW / 2.f, y3, colW, true);
    return true;
}
