#pragma once
#include <Geode/Geode.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace hacks {

// Separate Dual Icons: one entry per game mode.
// 0 cube, 1 ship, 2 ball, 3 ufo, 4 wave, 5 robot, 6 spider, 7 swing, 8 jetpack
constexpr int kDualModes = 9;
constexpr std::array<int, kDualModes> kDualMax = {485, 169, 118, 149, 96, 68, 69, 43, 8};
constexpr int kMaxColorId = 106;

constexpr int kJsImageCustom = 5; // 1-4 are built in, 5 = file from the config folder

inline float defaultButtonScale() {
#if defined(GEODE_IS_ANDROID) || defined(GEODE_IS_IOS)
    return 1.25f;
#else
    return 1.f;
#endif
}

struct State {
    // ---- Player
    bool noclip = false;
    bool speedEnabled = false;
    float speed = 1.f;

    // ---- Visual
    bool hitboxes = false;
    bool noDeathEffect = false;
    bool showHud = true;

    // ---- Fun: Jumpscare
    bool jumpscare = false;
    int jsChance = 100;      // percent
    int jsVolume = 70;       // percent
    float jsDuration = 1.2f; // seconds
    bool jsShake = true;
    int jsSound = 1;         // 0 off, 1 built-in, 2 custom file
    int jsImage = 1;         // 1-4 built-in, 5 custom file

    // ---- Fun: Separate Dual Icons
    bool dual = false;
    std::array<int, kDualModes> dualIcons = {1, 1, 1, 1, 1, 1, 1, 1, 1};
    bool dualColors = false;
    int dualColor1 = 2;
    int dualColor2 = 3;
    int dualGlowColor = 3;
    bool dualGlow = false;

    // ---- Menu
    bool safeMode = true;
    bool hideButtonInLevel = true;
    float buttonScale = defaultButtonScale();
    bool useButtonImage = false;
    std::string buttonImage;   // file name inside the mod's config folder

    // ---- runtime only (not saved)
    bool attemptTainted = false;
    int noclipHits = 0;

    void sanitize() {
        speed = std::clamp(speed, 0.05f, 10.f);
        jsChance = std::clamp(jsChance, 1, 100);
        jsVolume = std::clamp(jsVolume, 0, 100);
        jsDuration = std::clamp(jsDuration, 0.3f, 3.f);
        jsSound = std::clamp(jsSound, 0, 2);
        jsImage = std::clamp(jsImage, 1, kJsImageCustom);
        for (int i = 0; i < kDualModes; i++) {
            dualIcons[i] = std::clamp(dualIcons[i], 1, kDualMax[i]);
        }
        dualColor1 = std::clamp(dualColor1, 0, kMaxColorId);
        dualColor2 = std::clamp(dualColor2, 0, kMaxColorId);
        dualGlowColor = std::clamp(dualGlowColor, 0, kMaxColorId);
        buttonScale = std::clamp(buttonScale, 0.5f, 2.5f);
    }

    void load() {
        auto m = geode::Mod::get();
        noclip        = m->getSavedValue<bool>("noclip", false);
        speedEnabled  = m->getSavedValue<bool>("speedEnabled", false);
        speed         = m->getSavedValue<float>("speed", 1.f);
        hitboxes      = m->getSavedValue<bool>("hitboxes", false);
        noDeathEffect = m->getSavedValue<bool>("noDeathEffect", false);
        showHud       = m->getSavedValue<bool>("showHud", true);

        jumpscare  = m->getSavedValue<bool>("jumpscare", false);
        jsChance   = m->getSavedValue<int>("jsChance", 100);
        jsVolume   = m->getSavedValue<int>("jsVolume", 70);
        jsDuration = m->getSavedValue<float>("jsDuration", 1.2f);
        jsShake    = m->getSavedValue<bool>("jsShake", true);
        jsSound    = m->getSavedValue<int>("jsSound", 1);
        jsImage    = m->getSavedValue<int>("jsImage", 1);

        dual          = m->getSavedValue<bool>("dual", false);
        dualColors    = m->getSavedValue<bool>("dualColors", false);
        dualColor1    = m->getSavedValue<int>("dualColor1", 2);
        dualColor2    = m->getSavedValue<int>("dualColor2", 3);
        dualGlowColor = m->getSavedValue<int>("dualGlowColor", 3);
        dualGlow      = m->getSavedValue<bool>("dualGlow", false);
        for (int i = 0; i < kDualModes; i++) {
            auto key = fmt::format("dualIcon{}", i);
            dualIcons[i] = m->getSavedValue<int>(key.c_str(), 1);
        }

        safeMode          = m->getSavedValue<bool>("safeMode", true);
        hideButtonInLevel = m->getSavedValue<bool>("hideButtonInLevel", true);
        buttonScale       = m->getSavedValue<float>("buttonScale", defaultButtonScale());
        useButtonImage    = m->getSavedValue<bool>("useButtonImage", false);
        buttonImage       = m->getSavedValue<std::string>("buttonImage", std::string());

        sanitize();
    }

    void save() const {
        auto m = geode::Mod::get();
        m->setSavedValue("noclip", noclip);
        m->setSavedValue("speedEnabled", speedEnabled);
        m->setSavedValue("speed", speed);
        m->setSavedValue("hitboxes", hitboxes);
        m->setSavedValue("noDeathEffect", noDeathEffect);
        m->setSavedValue("showHud", showHud);

        m->setSavedValue("jumpscare", jumpscare);
        m->setSavedValue("jsChance", jsChance);
        m->setSavedValue("jsVolume", jsVolume);
        m->setSavedValue("jsDuration", jsDuration);
        m->setSavedValue("jsShake", jsShake);
        m->setSavedValue("jsSound", jsSound);
        m->setSavedValue("jsImage", jsImage);

        m->setSavedValue("dual", dual);
        m->setSavedValue("dualColors", dualColors);
        m->setSavedValue("dualColor1", dualColor1);
        m->setSavedValue("dualColor2", dualColor2);
        m->setSavedValue("dualGlowColor", dualGlowColor);
        m->setSavedValue("dualGlow", dualGlow);
        for (int i = 0; i < kDualModes; i++) {
            auto key = fmt::format("dualIcon{}", i);
            m->setSavedValue(key.c_str(), dualIcons[i]);
        }

        m->setSavedValue("safeMode", safeMode);
        m->setSavedValue("hideButtonInLevel", hideButtonInLevel);
        m->setSavedValue("buttonScale", buttonScale);
        m->setSavedValue("useButtonImage", useButtonImage);
        m->setSavedValue("buttonImage", buttonImage);
    }

    // true if any enabled option changes gameplay results
    bool cheating() const {
        return noclip || (speedEnabled && std::abs(speed - 1.f) > 0.001f);
    }
};

inline State& state() {
    static State s;
    return s;
}

} // namespace hacks
