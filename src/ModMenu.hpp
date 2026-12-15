#pragma once
#include "MenuPopup.hpp"

class ModMenu : public MenuPopup {
protected:
    static constexpr int kTabCount = 4;
    static inline ModMenu* s_instance = nullptr;
    static inline int s_lastTab = 0;

    geode::TextInput* m_input = nullptr;
    cocos2d::CCMenu* m_tabMenu = nullptr;
    cocos2d::CCLayerColor* m_indicator = nullptr;
    float m_tabCenters[kTabCount] = {0.f, 0.f, 0.f, 0.f};
    float m_tabWidths[kTabCount] = {0.f, 0.f, 0.f, 0.f};
    float m_tabY = 0.f;
    float m_tabHeight = 0.f;
    int m_tab = 0;

    bool setupMenu();
    void selectTab(int tab);
    float rowY(int row) const;
    CCMenuItemSpriteExtra* addCog(float x, float y, cocos2d::SEL_MenuHandler handler);

    void buildPlayerTab();
    void buildVisualTab();
    void buildFunTab();
    void buildMenuTab();

    void onTab(cocos2d::CCObject* sender);
    void onPreset(cocos2d::CCObject* sender);
    void onResetButton(cocos2d::CCObject* sender);
    void onOpenJumpscare(cocos2d::CCObject* sender);
    void onOpenDual(cocos2d::CCObject* sender);
    void onChooseImage(cocos2d::CCObject* sender);
    // Copies the picked picture into the config folder and makes it the button image.
    static void handlePickedImage(std::string const& source);

public:
    static ModMenu* create();
    static void open();      // opens the menu unless it is already open
    static bool isOpen();
    ~ModMenu() override;
};
