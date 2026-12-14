#pragma once
#include <Geode/Geode.hpp>
#include <algorithm>
#include <cmath>

namespace hacks {

struct State {
    // user options (saved)
    bool noclip = false;
    bool speedEnabled = false;
    float speed = 1.f;
    bool hitboxes = false;
    bool noDeathEffect = false;
    bool showHud = true;
    bool safeMode = true;

    // runtime only
    bool attemptTainted = false;
    int noclipHits = 0;

    void load() {
        auto m = geode::Mod::get();
        noclip       = m->getSavedValue<bool>("noclip", false);
        speedEnabled = m->getSavedValue<bool>("speedEnabled", false);
        speed        = m->getSavedValue<float>("speed", 1.f);
        hitboxes     = m->getSavedValue<bool>("hitboxes", false);
        noDeathEffect = m->getSavedValue<bool>("noDeathEffect", false);
        showHud      = m->getSavedValue<bool>("showHud", true);
        safeMode     = m->getSavedValue<bool>("safeMode", true);
        speed = std::clamp(speed, 0.05f, 10.f);
    }

    void save() const {
        auto m = geode::Mod::get();
        m->setSavedValue("noclip", noclip);
        m->setSavedValue("speedEnabled", speedEnabled);
        m->setSavedValue("speed", speed);
        m->setSavedValue("hitboxes", hitboxes);
        m->setSavedValue("noDeathEffect", noDeathEffect);
        m->setSavedValue("showHud", showHud);
        m->setSavedValue("safeMode", safeMode);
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
