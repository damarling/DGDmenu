#pragma once
#include "MenuPopup.hpp"

class JumpscareSettings : public MenuPopup {
protected:
    bool setupPopup();
    void onTest(cocos2d::CCObject* sender);

public:
    static JumpscareSettings* create();
};
