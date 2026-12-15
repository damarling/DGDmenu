#include "HackButton.hpp"
#include "Hacks.hpp"
#include "ModMenu.hpp"
#include <Geode/ui/OverlayManager.hpp>

using namespace geode::prelude;

static CCPoint defaultPos() {
    auto win = CCDirector::get()->getWinSize();
    return {win.width - 36.f, 90.f};
}

// True while the pause menu or the end-of-level screen is showing.
static bool levelMenuOpen() {
    auto check = [](CCNode* node) -> bool {
        if (!node) return false;
        auto children = node->getChildren();
        if (!children) return false;
        CCObject* obj = nullptr;
        CCARRAY_FOREACH(children, obj) {
            if (typeinfo_cast<PauseLayer*>(obj) || typeinfo_cast<EndLevelLayer*>(obj)) return true;
        }
        return false;
    };
    if (check(CCDirector::get()->getRunningScene())) return true;
    return check(PlayLayer::get());
}

HackButton* HackButton::create() {
    auto ret = new HackButton();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool HackButton::init() {
    if (!CCLayer::init()) return false;

    this->setID("hack-button"_spr);
    this->setTouchEnabled(true);

    auto label = CCLabelBMFont::create("DGD", "bigFont.fnt");
    label->setScale(0.5f);
    auto spr = CircleButtonSprite::create(label, CircleBaseColor::Green, CircleBaseSize::Medium);
    spr->setCascadeOpacityEnabled(true);
    spr->setOpacity(210);
    spr->setPosition({0.f, 0.f});
    this->addChild(spr);
    m_body = spr;
    m_radius = spr->getContentSize().width * 0.5f;

    this->setScale(hacks::state().buttonScale);

    auto def = defaultPos();
    auto mod = Mod::get();
    CCPoint pos = {
        mod->getSavedValue<float>("btnX", def.x),
        mod->getSavedValue<float>("btnY", def.y)
    };
    this->setPosition(this->clampToScreen(pos));

    this->scheduleUpdate();
    return true;
}

void HackButton::applyScale() {
    this->setScale(hacks::state().buttonScale);
    this->setPosition(this->clampToScreen(this->getPosition()));
}

CCPoint HackButton::clampToScreen(CCPoint p) {
    auto win = CCDirector::get()->getWinSize();
    float r = m_radius * this->getScale() + 4.f;
    p.x = std::clamp(p.x, r, std::max(r, win.width - r));
    p.y = std::clamp(p.y, r, std::max(r, win.height - r));
    return p;
}

void HackButton::update(float) {
    auto& s = hacks::state();

    // Hidden while the menu is open, and (optionally) while playing a level.
    bool hide = ModMenu::isOpen();
    if (!hide && s.hideButtonInLevel && PlayLayer::get() && !levelMenuOpen()) hide = true;
    this->setVisible(!hide);

    // Keep it on screen if the window size changed.
    if (!m_dragging) {
        auto pos = this->getPosition();
        auto clamped = this->clampToScreen(pos);
        if (pos.x != clamped.x || pos.y != clamped.y) this->setPosition(clamped);
    }
}

void HackButton::registerWithTouchDispatcher() {
    // Very high priority so the button works above popups and gameplay.
    // It only swallows touches that land on the button itself.
    CCTouchDispatcher::get()->addTargetedDelegate(this, -2000, true);
}

bool HackButton::ccTouchBegan(CCTouch* touch, CCEvent*) {
    if (!this->isVisible()) return false;
    auto local = this->convertToNodeSpace(touch->getLocation());
    if (ccpLength(local) > m_radius) return false;

    m_pressed = true;
    m_dragging = false;
    m_touchStart = touch->getLocation();
    m_posStart = this->getPosition();
    m_body->stopAllActions();
    m_body->runAction(CCScaleTo::create(0.08f, 0.9f));
    return true;
}

void HackButton::ccTouchMoved(CCTouch* touch, CCEvent*) {
    if (!m_pressed) return;
    auto delta = ccpSub(touch->getLocation(), m_touchStart);
    if (!m_dragging && ccpLength(delta) > 8.f) m_dragging = true;
    if (m_dragging) {
        this->setPosition(this->clampToScreen(ccpAdd(m_posStart, delta)));
    }
}

void HackButton::release() {
    m_body->stopAllActions();
    m_body->runAction(CCScaleTo::create(0.08f, 1.f));
}

void HackButton::ccTouchEnded(CCTouch*, CCEvent*) {
    if (!m_pressed) return;
    m_pressed = false;
    this->release();

    if (m_dragging) {
        m_dragging = false;
        this->savePosition();
    } else {
        ModMenu::open();
    }
}

void HackButton::ccTouchCancelled(CCTouch*, CCEvent*) {
    if (!m_pressed) return;
    m_pressed = false;
    if (m_dragging) this->savePosition();
    m_dragging = false;
    this->release();
}

void HackButton::savePosition() {
    auto pos = this->getPosition();
    Mod::get()->setSavedValue("btnX", pos.x);
    Mod::get()->setSavedValue("btnY", pos.y);
}

void HackButton::install() {
    auto overlay = OverlayManager::get();
    if (!overlay || overlay->getChildByID("hack-button"_spr)) return;
    if (auto btn = HackButton::create()) overlay->addChild(btn, 10000);
}

void HackButton::refreshAll() {
    if (auto overlay = OverlayManager::get()) {
        if (auto node = overlay->getChildByID("hack-button"_spr)) {
            static_cast<HackButton*>(node)->applyScale();
        }
    }
}

void HackButton::resetPosition() {
    auto def = defaultPos();
    Mod::get()->setSavedValue("btnX", def.x);
    Mod::get()->setSavedValue("btnY", def.y);
    if (auto overlay = OverlayManager::get()) {
        if (auto node = overlay->getChildByID("hack-button"_spr)) {
            node->setPosition(def);
        }
    }
}
