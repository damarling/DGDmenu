#include "ModMenu.hpp"
#include "HackButton.hpp"
#include "Hacks.hpp"

using namespace geode::prelude;

namespace {
    enum ToggleTag {
        TagSpeed = 1, TagNoclip, TagHitboxes, TagDeathFx, TagHud, TagSafe
    };
}

ModMenu* ModMenu::create() {
    auto ret = new ModMenu();
    if (ret->setupMenu()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void ModMenu::open() {
    if (s_instance) return;
    if (auto menu = ModMenu::create()) menu->show();
}

bool ModMenu::isOpen() { return s_instance != nullptr; }

ModMenu::~ModMenu() {
    if (s_instance == this) s_instance = nullptr;
}

void ModMenu::addToggle(int tag, char const* text, bool value, float y) {
    auto label = CCLabelBMFont::create(text, "bigFont.fnt");
    label->setScale(0.5f);
    label->setAnchorPoint({0.f, 0.5f});
    label->setPosition({28.f, y});
    m_mainLayer->addChild(label);

    auto toggler = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(ModMenu::onToggle), 0.65f
    );
    toggler->setTag(tag);
    toggler->toggle(value);
    toggler->setPosition({m_size.width - 40.f, y});
    m_menu->addChild(toggler);
}

bool ModMenu::setupMenu() {
    if (!Popup::init(340.f, 330.f)) return false;
    s_instance = this;

    this->setTitle("DGDmenu");
    auto& s = hacks::state();

    m_menu = CCMenu::create();
    m_menu->setPosition({0.f, 0.f});
    m_mainLayer->addChild(m_menu);

    float y = m_size.height - 55.f;

    // --- Speedhack ---
    this->addToggle(TagSpeed, "Speedhack", s.speedEnabled, y);
    y -= 32.f;

    m_input = TextInput::create(70.f, "Speed", "bigFont.fnt");
    m_input->setCommonFilter(CommonFilter::Float);
    m_input->setNumericMode(true);
    m_input->setMaxCharCount(6);
    m_input->setString(fmt::format("{:.2f}", s.speed));
    m_input->setCallback([](std::string const& str) {
        auto res = utils::numFromString<float>(str);
        if (res.isOk()) {
            auto& st = hacks::state();
            st.speed = std::clamp(res.unwrap(), 0.05f, 10.f);
            st.save();
        }
    });
    m_input->setPosition({62.f, y});
    m_mainLayer->addChild(m_input);

    int presets[] = {25, 50, 100, 200, 500}; // value x100
    float px = 135.f;
    for (int p : presets) {
        auto spr = ButtonSprite::create(fmt::format("{:g}x", p / 100.f).c_str());
        spr->setScale(0.55f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ModMenu::onPreset));
        btn->setTag(p);
        btn->setPosition({px, y});
        m_menu->addChild(btn);
        px += 42.f;
    }
    y -= 32.f;

    // --- Toggles ---
    this->addToggle(TagNoclip,   "Noclip",          s.noclip,        y); y -= 32.f;
    this->addToggle(TagHitboxes, "Show Hitboxes",   s.hitboxes,      y); y -= 32.f;
    this->addToggle(TagDeathFx,  "No Death Effect", s.noDeathEffect, y); y -= 32.f;
    this->addToggle(TagHud,      "Status Overlay",  s.showHud,       y); y -= 32.f;
    this->addToggle(TagSafe,     "Safe Mode",       s.safeMode,      y);

    auto note = CCLabelBMFont::create(
        "Safe Mode stops runs that used cheats from saving progress.", "chatFont.fnt"
    );
    note->setScale(0.5f);
    note->setOpacity(160);
    note->setPosition({m_size.width / 2.f, 52.f});
    m_mainLayer->addChild(note);

    auto resetSpr = ButtonSprite::create("Reset Button Position");
    resetSpr->setScale(0.5f);
    auto resetBtn = CCMenuItemSpriteExtra::create(resetSpr, this, menu_selector(ModMenu::onResetButton));
    resetBtn->setPosition({m_size.width / 2.f, 26.f});
    m_menu->addChild(resetBtn);

    return true;
}

void ModMenu::onToggle(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    bool on = !toggler->isToggled(); // callback fires before the state flips
    auto& s = hacks::state();

    switch (toggler->getTag()) {
        case TagSpeed:   s.speedEnabled = on; break;
        case TagNoclip:  s.noclip = on; break;
        case TagHitboxes: s.hitboxes = on; break;
        case TagDeathFx: s.noDeathEffect = on; break;
        case TagHud:     s.showHud = on; break;
        case TagSafe:    s.safeMode = on; break;
        default: break;
    }
    s.save();
}

void ModMenu::onPreset(CCObject* sender) {
    float v = static_cast<CCNode*>(sender)->getTag() / 100.f;
    auto& s = hacks::state();
    s.speed = std::clamp(v, 0.05f, 10.f);
    s.save();
    m_input->setString(fmt::format("{:.2f}", s.speed));
}

void ModMenu::onResetButton(CCObject*) {
    HackButton::resetPosition();
}
