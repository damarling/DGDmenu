#include "MenuPopup.hpp"
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

CCSize MenuPopup::fitSize(float width, float height) {
    auto win = CCDirector::get()->getWinSize();
    return {std::min(width, win.width - 20.f), std::min(height, win.height - 16.f)};
}

void MenuPopup::fitLabel(CCLabelBMFont* label, float maxWidth, float baseScale) {
    label->setScale(baseScale);
    if (maxWidth <= 0.f) return;
    float w = label->getContentSize().width * baseScale;
    if (w > maxWidth && w > 0.f) {
        label->setScale(baseScale * maxWidth / w);
    }
}

bool MenuPopup::initBase(float width, float height, char const* title) {
    auto size = fitSize(width, height);
    if (!Popup::init(size.width, size.height)) return false;
    this->setTitle(title);

    m_content = CCNode::create();
    m_content->setPosition({0.f, 0.f});
    m_mainLayer->addChild(m_content);

    m_menu = CCMenu::create();
    m_menu->setPosition({0.f, 0.f});
    m_content->addChild(m_menu);
    return true;
}

void MenuPopup::resetContent() {
    m_content->removeAllChildren();
    m_rows.clear();
    m_toggleSetters.clear();

    m_menu = CCMenu::create();
    m_menu->setPosition({0.f, 0.f});
    m_content->addChild(m_menu);
}

CCLabelBMFont* MenuPopup::addLabel(
    char const* text, char const* font, float scale, float x, float y,
    float maxWidth, bool centered
) {
    auto label = CCLabelBMFont::create(text, font);
    if (!centered) label->setAnchorPoint({0.f, 0.5f});
    label->setPosition({x, y});
    fitLabel(label, maxWidth, scale);
    m_content->addChild(label);
    return label;
}

CCMenuItemToggler* MenuPopup::addToggle(
    char const* text, bool value, std::function<void(bool)> setter,
    float labelX, float togglerX, float y, float maxLabelWidth
) {
    this->addLabel(text, "bigFont.fnt", 0.5f, labelX, y, maxLabelWidth, false);

    auto toggler = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(MenuPopup::onToggleRow), 0.65f
    );
    toggler->setTag(static_cast<int>(m_toggleSetters.size()));
    m_toggleSetters.push_back(std::move(setter));
    toggler->toggle(value);
    toggler->setPosition({togglerX, y});
    m_menu->addChild(toggler);
    return toggler;
}

void MenuPopup::onToggleRow(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    bool on = !toggler->isToggled(); // the callback fires before the state flips
    int idx = toggler->getTag();
    if (idx >= 0 && idx < static_cast<int>(m_toggleSetters.size()) && m_toggleSetters[idx]) {
        m_toggleSetters[idx](on);
    }
}

CCMenuItemSpriteExtra* MenuPopup::addButton(
    char const* text, float scale, CCObject* target, SEL_MenuHandler handler, float x, float y
) {
    auto spr = ButtonSprite::create(text);
    spr->setScale(scale);
    auto btn = CCMenuItemSpriteExtra::create(spr, target, handler);
    btn->setPosition({x, y});
    m_menu->addChild(btn);
    return btn;
}

std::string MenuPopup::formatRow(StepRow const& row) const {
    float v = row.get ? row.get() : row.min;
    if (!row.names.empty()) {
        int i = static_cast<int>(std::lround(v - row.min));
        i = std::clamp(i, 0, static_cast<int>(row.names.size()) - 1);
        return row.names[i];
    }
    return fmt::format("{:.{}f}", v, row.decimals);
}

void MenuPopup::addStepper(StepRow row, float labelX, float rightX, float y, float valueWidth) {
    int idx = static_cast<int>(m_rows.size());
    bool big = row.bigStep > 0.f;
    row.valueWidth = valueWidth;

    // Layout of the control cluster, right to left:  [--] [-] value [+] [++]
    float x = rightX - 11.f;
    float bigPlusX = x;
    if (big) x -= 22.f;
    float plusX = x;
    float valueX = plusX - 11.f - valueWidth / 2.f;
    float minusX = valueX - valueWidth / 2.f - 11.f;
    float bigMinusX = minusX - 22.f;
    float leftmost = (big ? bigMinusX : minusX) - 11.f;

    this->addLabel(row.label.c_str(), "bigFont.fnt", 0.4f, labelX, y, leftmost - labelX - 4.f, false);

    auto makeButton = [&](char const* text, int kind, float bx) {
        auto spr = ButtonSprite::create(text, "bigFont.fnt", "GJ_button_01.png", 0.8f);
        spr->setScale(0.38f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MenuPopup::onStepRow));
        btn->setTag(idx * 4 + kind);
        btn->setPosition({bx, y});
        m_menu->addChild(btn);
    };
    makeButton("-", 1, minusX);
    makeButton("+", 2, plusX);
    if (big) {
        makeButton("--", 0, bigMinusX);
        makeButton("++", 3, bigPlusX);
    }

    auto value = CCLabelBMFont::create(this->formatRow(row).c_str(), "bigFont.fnt");
    value->setPosition({valueX, y});
    fitLabel(value, valueWidth, 0.4f);
    m_content->addChild(value);
    row.valueLabel = value;

    m_rows.push_back(std::move(row));
}

void MenuPopup::onStepRow(CCObject* sender) {
    int tag = static_cast<CCNode*>(sender)->getTag();
    int idx = tag / 4;
    int kind = tag % 4;
    if (idx < 0 || idx >= static_cast<int>(m_rows.size())) return;

    auto& row = m_rows[idx];
    float delta = 0.f;
    switch (kind) {
        case 0: delta = -row.bigStep; break;
        case 1: delta = -row.step; break;
        case 2: delta = row.step; break;
        default: delta = row.bigStep; break;
    }

    float v = std::clamp(row.get() + delta, row.min, row.max);
    float p = std::pow(10.f, static_cast<float>(row.decimals));
    v = std::round(v * p) / p;
    row.set(v);

    row.valueLabel->setString(this->formatRow(row).c_str());
    fitLabel(row.valueLabel, row.valueWidth, 0.4f);
}
