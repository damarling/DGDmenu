#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include <string>
#include <vector>
#include "Hacks.hpp"

// One "- value +" row. Built by MenuPopup::addStepper.
struct StepRow {
    std::string label;
    float min = 0.f;
    float max = 1.f;
    float step = 1.f;
    float bigStep = 0.f;   // 0 = no big-step buttons
    int decimals = 0;
    std::vector<std::string> names; // optional: show a name instead of a number (index = value - min)
    std::function<float()> get;
    std::function<void(float)> set;
    float valueWidth = 46.f;
    cocos2d::CCLabelBMFont* valueLabel = nullptr;
};

// Shared base for all DGDmenu popups: sizes itself to the screen and offers
// helpers for toggles, steppers, buttons and labels.
class MenuPopup : public geode::Popup {
protected:
    cocos2d::CCNode* m_content = nullptr;  // everything added by the helpers lives here
    cocos2d::CCMenu* m_menu = nullptr;     // menu for the items added by the helpers
    std::vector<StepRow> m_rows;
    std::vector<std::function<void(bool)>> m_toggleSetters;

    bool initBase(float width, float height, char const* title);
    void resetContent();

    CCMenuItemToggler* addToggle(
        char const* text, bool value, std::function<void(bool)> setter,
        float labelX, float togglerX, float y, float maxLabelWidth
    );
    void addStepper(StepRow row, float labelX, float rightX, float y, float valueWidth);
    CCMenuItemSpriteExtra* addButton(
        char const* text, float scale, cocos2d::CCObject* target,
        cocos2d::SEL_MenuHandler handler, float x, float y
    );
    cocos2d::CCLabelBMFont* addLabel(
        char const* text, char const* font, float scale, float x, float y,
        float maxWidth, bool centered
    );

    void onToggleRow(cocos2d::CCObject* sender);
    void onStepRow(cocos2d::CCObject* sender);
    std::string formatRow(StepRow const& row) const;

public:
    // Shrinks a requested popup size so it always fits the current window.
    static cocos2d::CCSize fitSize(float width, float height);
    // Scales a label down (never up) so it is at most maxWidth wide.
    static void fitLabel(cocos2d::CCLabelBMFont* label, float maxWidth, float baseScale);
};

// ---- small builders so the popups stay short -------------------------------

inline std::function<void(bool)> boolSetter(bool hacks::State::* member) {
    return [member](bool v) {
        auto& s = hacks::state();
        s.*member = v;
        s.save();
    };
}

inline StepRow intRow(char const* label, int hacks::State::* member, int min, int max, int step, int big) {
    StepRow r;
    r.label = label;
    r.min = static_cast<float>(min);
    r.max = static_cast<float>(max);
    r.step = static_cast<float>(step);
    r.bigStep = static_cast<float>(big);
    r.decimals = 0;
    r.get = [member] { return static_cast<float>(hacks::state().*member); };
    r.set = [member](float v) {
        auto& s = hacks::state();
        s.*member = static_cast<int>(std::lround(v));
        s.save();
    };
    return r;
}

inline StepRow floatRow(char const* label, float hacks::State::* member, float min, float max, float step, float big, int decimals) {
    StepRow r;
    r.label = label;
    r.min = min;
    r.max = max;
    r.step = step;
    r.bigStep = big;
    r.decimals = decimals;
    r.get = [member] { return hacks::state().*member; };
    r.set = [member](float v) {
        auto& s = hacks::state();
        s.*member = v;
        s.save();
    };
    return r;
}
