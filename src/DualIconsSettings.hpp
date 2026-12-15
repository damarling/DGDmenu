#pragma once
#include "MenuPopup.hpp"

class DualIconsSettings : public MenuPopup {
protected:
    bool setupPopup();

public:
    static DualIconsSettings* create();
};
