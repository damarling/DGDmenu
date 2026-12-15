#include "HackButton.hpp"
#include "Hacks.hpp"
#include "ModMenu.hpp"
#include <Geode/ui/OverlayManager.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>

using namespace geode::prelude;

static CCPoint defaultPos() {
    auto win = CCDirector::get()->getWinSize();
    return {win.width - 36.f, 90.f};
}

// True while the pause menu or the end-of-level screen is showing.
static bool levelMenuOpen() {
    auto check = [](CCNode* node) -> bool {
        if (!node) return false;
        for (CCNode* child : node->getChildrenExt()) {
            if (typeinfo_cast<PauseLayer*>(child) || typeinfo_cast<EndLevelLayer*>(child)) return true;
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

    m_body = CCNode::create();
    m_body->setPosition({0.f, 0.f});
    this->addChild(m_body);
    this->buildBody();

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

// (Re)creates the visible picture: the user's image if one is set, otherwise
// the default green circle.
void HackButton::buildBody() {
    m_body->removeAllChildren();
    auto& s = hacks::state();

    CCNode* inner = nullptr;
    float halfW = 22.f;
    float halfH = 22.f;

    if (s.useButtonImage && !s.buttonImage.empty()) {
        // getConfigDir() is an asp::fs::Path in Geode 6, so go through .string()
        std::filesystem::path path = std::filesystem::path(Mod::get()->getConfigDir().string()) / s.buttonImage;
        std::error_code ec;
        if (std::filesystem::exists(path, ec)) {
            if (auto spr = CCSprite::create(path.string().c_str())) {
                auto size = spr->getContentSize();
                float longest = std::max(size.width, size.height);
                if (longest > 0.f) {
                    float scale = 44.f / longest; // longest side = 44 points
                    spr->setScale(scale);
                    halfW = size.width * scale / 2.f;
                    halfH = size.height * scale / 2.f;
                    inner = spr;
                }
            }
        }
    }

    if (!inner) {
        auto label = CCLabelBMFont::create("DGD", "bigFont.fnt");
        label->setScale(0.5f);
        auto spr = CircleButtonSprite::create(label, CircleBaseColor::Green, CircleBaseSize::Medium);
        spr->setCascadeOpacityEnabled(true);
        spr->setOpacity(210);
        halfW = halfH = spr->getContentSize().width * 0.5f;
        inner = spr;
    }

    inner->setPosition({0.f, 0.f});
    m_body->addChild(inner);
    m_halfW = halfW;
    m_halfH = halfH;
}

void HackButton::applyAppearance() {
    this->buildBody();
    this->setScale(hacks::state().buttonScale);
    this->setPosition(this->clampToScreen(this->getPosition()));
}

CCPoint HackButton::clampToScreen(CCPoint p) {
    auto win = CCDirector::get()->getWinSize();
    float sc = this->getScale();
    float rx = m_halfW * sc + 4.f;
    float ry = m_halfH * sc + 4.f;
    p.x = std::clamp(p.x, rx, std::max(rx, win.width - rx));
    p.y = std::clamp(p.y, ry, std::max(ry, win.height - ry));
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
    if (std::fabs(local.x) > m_halfW || std::fabs(local.y) > m_halfH) return false;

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
            static_cast<HackButton*>(node)->applyAppearance();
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
