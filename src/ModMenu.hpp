#pragma once
#include <Geode/Geode.hpp>

class ModMenu : public geode::Popup {
protected:
    static inline ModMenu* s_instance = nullptr;

    geode::TextInput* m_input = nullptr;
    cocos2d::CCMenu* m_menu = nullptr;

    bool setupMenu();
    void addToggle(int tag, char const* text, bool value, float y);
    void onToggle(cocos2d::CCObject* sender);
    void onPreset(cocos2d::CCObject* sender);
    void onResetButton(cocos2d::CCObject* sender);

public:
    static ModMenu* create();
    static void open();      // opens the menu if it isn't already open
    static bool isOpen();
    ~ModMenu() override;
};
