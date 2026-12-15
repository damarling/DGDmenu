#pragma once
#include <Geode/Geode.hpp>

// A floating button that lives in Geode's OverlayManager, so it shows on
// every screen (menus, level browser, editor, in-game...). Tap to open the
// menu, drag to move it. Its position, size and picture are saved between sessions.
class HackButton : public cocos2d::CCLayer {
protected:
    cocos2d::CCNode* m_body = nullptr;   // holds the visible picture
    cocos2d::CCPoint m_touchStart;
    cocos2d::CCPoint m_posStart;
    float m_halfW = 22.f;
    float m_halfH = 22.f;
    bool m_pressed = false;
    bool m_dragging = false;

    bool init() override;
    void update(float dt) override;
    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

    cocos2d::CCPoint clampToScreen(cocos2d::CCPoint p);
    void buildBody();
    void release();
    void savePosition();

public:
    static HackButton* create();
    // Adds the button to the overlay if it isn't there yet.
    static void install();
    // Moves the button back to its default spot.
    static void resetPosition();
    // Re-applies the saved size and picture.
    static void refreshAll();
    void applyAppearance();
};
