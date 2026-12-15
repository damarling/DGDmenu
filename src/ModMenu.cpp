#include "ModMenu.hpp"
#include "HackButton.hpp"
#include "JumpscareSettings.hpp"
#include "DualIconsSettings.hpp"

using namespace geode::prelude;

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

float ModMenu::rowY(int row) const {
    return m_size.height - 100.f - 30.f * static_cast<float>(row);
}

bool ModMenu::setupMenu() {
    if (!this->initBase(360.f, 290.f, "DGDmenu")) return false;
    s_instance = this;

    // ---- category tabs, sized to always fit the popup width
    char const* names[kTabCount] = {"Player", "Visual", "Fun", "Menu"};
    ButtonSprite* sprites[kTabCount] = {nullptr, nullptr, nullptr, nullptr};
    float rawTotal = 0.f;
    for (int i = 0; i < kTabCount; i++) {
        sprites[i] = ButtonSprite::create(names[i], "bigFont.fnt", "GJ_button_01.png", 0.8f);
        if (!sprites[i]) return false;
        rawTotal += sprites[i]->getContentSize().width;
    }
    float gap = 6.f;
    float avail = m_size.width - 24.f - gap * static_cast<float>(kTabCount - 1);
    float scale = std::min(0.6f, avail / rawTotal);
    float totalW = rawTotal * scale + gap * static_cast<float>(kTabCount - 1);
    float x = (m_size.width - totalW) / 2.f;
    m_tabY = m_size.height - 52.f;
    m_tabHeight = sprites[0]->getContentSize().height * scale;

    m_tabMenu = CCMenu::create();
    m_tabMenu->setPosition({0.f, 0.f});
    m_mainLayer->addChild(m_tabMenu);

    for (int i = 0; i < kTabCount; i++) {
        auto spr = sprites[i];
        spr->setScale(scale);
        float w = spr->getContentSize().width * scale;
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ModMenu::onTab));
        btn->setTag(i);
        btn->setPosition({x + w / 2.f, m_tabY});
        m_tabMenu->addChild(btn);
        m_tabCenters[i] = x + w / 2.f;
        m_tabWidths[i] = w;
        x += w + gap;
    }

    m_indicator = CCLayerColor::create(ccc4(255, 255, 255, 255), 10.f, 3.f);
    m_mainLayer->addChild(m_indicator);

    this->selectTab(std::clamp(s_lastTab, 0, kTabCount - 1));
    return true;
}

void ModMenu::onTab(CCObject* sender) {
    this->selectTab(static_cast<CCNode*>(sender)->getTag());
}

void ModMenu::selectTab(int tab) {
    m_tab = tab;
    s_lastTab = tab;

    m_indicator->setContentSize({m_tabWidths[tab], 3.f});
    m_indicator->setPosition({m_tabCenters[tab] - m_tabWidths[tab] / 2.f, m_tabY - m_tabHeight / 2.f - 7.f});

    this->resetContent();
    m_input = nullptr;

    switch (tab) {
        case 0: this->buildPlayerTab(); break;
        case 1: this->buildVisualTab(); break;
        case 2: this->buildFunTab(); break;
        default: this->buildMenuTab(); break;
    }
}

CCMenuItemSpriteExtra* ModMenu::addCog(float x, float y, SEL_MenuHandler handler) {
    CCNode* icon = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
    if (!icon) icon = ButtonSprite::create("Cfg");
    icon->setScale(0.35f);
    auto btn = CCMenuItemSpriteExtra::create(icon, this, handler);
    btn->setPosition({x, y});
    m_menu->addChild(btn);
    return btn;
}

// ------------------------------------------------------------------ tabs

void ModMenu::buildPlayerTab() {
    auto& s = hacks::state();
    float lx = 24.f;
    float tx = m_size.width - 40.f;
    float maxLabel = tx - 30.f - lx;

    this->addToggle("Speedhack", s.speedEnabled, boolSetter(&hacks::State::speedEnabled),
                    lx, tx, this->rowY(0), maxLabel);

    // exact speed + presets
    float y = this->rowY(1);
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
    m_content->addChild(m_input);

    int presets[] = {25, 50, 100, 200, 500}; // value x100
    float px = 140.f;
    for (int p : presets) {
        auto btn = this->addButton(
            fmt::format("{:g}x", p / 100.f).c_str(), 0.55f, this,
            menu_selector(ModMenu::onPreset), px, y
        );
        btn->setTag(p);
        px += 42.f;
    }

    this->addToggle("Noclip", s.noclip, boolSetter(&hacks::State::noclip),
                    lx, tx, this->rowY(2), maxLabel);
}

void ModMenu::buildVisualTab() {
    auto& s = hacks::state();
    float lx = 24.f;
    float tx = m_size.width - 40.f;
    float maxLabel = tx - 30.f - lx;

    this->addToggle("Show Hitboxes", s.hitboxes, boolSetter(&hacks::State::hitboxes),
                    lx, tx, this->rowY(0), maxLabel);
    this->addToggle("No Death Effect", s.noDeathEffect, boolSetter(&hacks::State::noDeathEffect),
                    lx, tx, this->rowY(1), maxLabel);
    this->addToggle("Status Overlay", s.showHud, boolSetter(&hacks::State::showHud),
                    lx, tx, this->rowY(2), maxLabel);
}

void ModMenu::buildFunTab() {
    auto& s = hacks::state();
    float lx = 24.f;
    float tx = m_size.width - 40.f;
    float cogX = tx - 40.f;
    float maxLabel = cogX - 24.f - lx;

    // hacks with extra options get a cogwheel
    this->addToggle("Jumpscare", s.jumpscare, boolSetter(&hacks::State::jumpscare),
                    lx, tx, this->rowY(0), maxLabel);
    this->addCog(cogX, this->rowY(0), menu_selector(ModMenu::onOpenJumpscare));

    this->addToggle("Separate Dual Icons", s.dual, boolSetter(&hacks::State::dual),
                    lx, tx, this->rowY(1), maxLabel);
    this->addCog(cogX, this->rowY(1), menu_selector(ModMenu::onOpenDual));
}

void ModMenu::buildMenuTab() {
    auto& s = hacks::state();
    float lx = 24.f;
    float tx = m_size.width - 40.f;
    float maxLabel = tx - 30.f - lx;

    this->addToggle("Safe Mode", s.safeMode, boolSetter(&hacks::State::safeMode),
                    lx, tx, this->rowY(0), maxLabel);
    this->addToggle("Hide Button In Levels", s.hideButtonInLevel,
                    boolSetter(&hacks::State::hideButtonInLevel), lx, tx, this->rowY(1), maxLabel);

    StepRow size;
    size.label = "Button Size";
    size.min = 0.5f;
    size.max = 2.5f;
    size.step = 0.1f;
    size.bigStep = 0.5f;
    size.decimals = 1;
    size.get = [] { return hacks::state().buttonScale; };
    size.set = [](float v) {
        auto& st = hacks::state();
        st.buttonScale = v;
        st.save();
        HackButton::refreshAll();
    };
    this->addStepper(std::move(size), lx, m_size.width - 24.f, this->rowY(2), 46.f);

    this->addButton("Reset Button Position", 0.5f, this, menu_selector(ModMenu::onResetButton),
                    m_size.width / 2.f, this->rowY(3));

    this->addLabel("Safe Mode stops runs that used cheats from saving progress.",
                   "chatFont.fnt", 0.5f, m_size.width / 2.f, this->rowY(4) + 4.f,
                   m_size.width - 30.f, true);
}

// ------------------------------------------------------------- callbacks

void ModMenu::onPreset(CCObject* sender) {
    float v = static_cast<CCNode*>(sender)->getTag() / 100.f;
    auto& s = hacks::state();
    s.speed = std::clamp(v, 0.05f, 10.f);
    s.save();
    if (m_input) m_input->setString(fmt::format("{:.2f}", s.speed));
}

void ModMenu::onResetButton(CCObject*) {
    HackButton::resetPosition();
}

void ModMenu::onOpenJumpscare(CCObject*) {
    if (auto popup = JumpscareSettings::create()) popup->show();
}

void ModMenu::onOpenDual(CCObject*) {
    if (auto popup = DualIconsSettings::create()) popup->show();
}
