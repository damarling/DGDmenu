#include "JumpscareSettings.hpp"
#include "Jumpscare.hpp"

using namespace geode::prelude;

JumpscareSettings* JumpscareSettings::create() {
    auto ret = new JumpscareSettings();
    if (ret->setupPopup()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool JumpscareSettings::setupPopup() {
    if (!this->initBase(340.f, 300.f, "Jumpscare Settings")) return false;

    float lx = 22.f;
    float rx = m_size.width - 22.f;
    float y = m_size.height - 62.f;
    float step = 30.f;
    float vw = 54.f;

    this->addStepper(intRow("Chance %", &hacks::State::jsChance, 1, 100, 5, 25), lx, rx, y, vw);
    y -= step;
    this->addStepper(intRow("Volume %", &hacks::State::jsVolume, 0, 100, 5, 20), lx, rx, y, vw);
    y -= step;
    this->addStepper(floatRow("Length (s)", &hacks::State::jsDuration, 0.3f, 3.f, 0.1f, 0.5f, 1), lx, rx, y, vw);
    y -= step;

    auto image = intRow("Image", &hacks::State::jsImage, 1, hacks::kJsImageCustom, 1, 0);
    image.names = {"Face", "Eyes", "Ghost", "Skull", "Custom"};
    this->addStepper(std::move(image), lx, rx, y, vw);
    y -= step;

    auto sound = intRow("Sound", &hacks::State::jsSound, 0, 2, 1, 0);
    sound.names = {"Off", "Built-in", "Custom"};
    this->addStepper(std::move(sound), lx, rx, y, vw);
    y -= step;

    this->addToggle("Screen Shake", hacks::state().jsShake, boolSetter(&hacks::State::jsShake),
                    lx, rx - 18.f, y, m_size.width - 120.f);
    y -= step + 2.f;

    this->addButton("Test Jumpscare", 0.6f, this, menu_selector(JumpscareSettings::onTest),
                    m_size.width / 2.f, y);

    this->addLabel(
        "Custom: put jumpscare.png / jumpscare_sound.ogg in this mod's config folder.",
        "chatFont.fnt", 0.45f, m_size.width / 2.f, 20.f, m_size.width - 24.f, true
    );
    return true;
}

void JumpscareSettings::onTest(CCObject*) {
    jumpscare::trigger(true);
}
