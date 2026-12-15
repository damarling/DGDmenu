#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GJGameLevel.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/ui/OverlayManager.hpp>
#include <chrono>

#include "Hacks.hpp"
#include "HackButton.hpp"
#include "ModMenu.hpp"
#include "Jumpscare.hpp"
#include "DualIcons.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    hacks::state().load();
}

// OverlayManager wipes its children whenever textures reload
// (fullscreen toggle, texture quality change, ...), so re-add the button.
$on_game(TexturesLoaded) {
    HackButton::install();
}

// Fallback in case the event fired before the overlay existed at startup.
class $modify(HackMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        HackButton::install();
        return true;
    }
};

// ---------------------------------------------------------------- Speedhack
// Scales the time step the scheduler hands to the game while inside a level.
class $modify(HackScheduler, CCScheduler) {
    void update(float dt) {
        auto& s = hacks::state();
        if (s.speedEnabled && PlayLayer::get()) {
            dt *= s.speed;
        }
        CCScheduler::update(dt);
    }
};

// ---------------------------------------------------------------- PlayLayer
class $modify(HackPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* hud = nullptr;
        bool hitboxesShown = false;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        hacks::state().attemptTainted = hacks::state().cheating();
        hacks::state().noclipHits = 0;

        auto winSize = CCDirector::get()->getWinSize();
        auto hud = CCLabelBMFont::create("", "bigFont.fnt");
        hud->setScale(0.35f);
        hud->setAnchorPoint({0.f, 1.f});
        hud->setPosition({6.f, winSize.height - 6.f});
        hud->setOpacity(170);
        hud->setZOrder(1000);
        this->addChild(hud);
        m_fields->hud = hud;

        // Separate Dual Icons: give player 2 its own look.
        dual::apply(m_player2);
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        hacks::state().attemptTainted = hacks::state().cheating();
        hacks::state().noclipHits = 0;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        auto& s = hacks::state();
        // Let the anticheat spike through so the level behaves normally.
        if (s.noclip && object != m_anticheatSpike) {
            static std::chrono::steady_clock::time_point last{};
            auto now = std::chrono::steady_clock::now();
            if (now - last > std::chrono::milliseconds(250)) s.noclipHits++;
            last = now;
            return;
        }
        PlayLayer::destroyPlayer(player, object);

        // A real death happened.
        if (s.jumpscare) jumpscare::trigger();
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        auto& s = hacks::state();

        if (s.cheating()) s.attemptTainted = true;

        // Hitboxes
        if (m_debugDrawNode) {
            if (s.hitboxes) {
                m_debugDrawNode->setVisible(true);
                this->updateDebugDraw();
                m_fields->hitboxesShown = true;
            } else if (m_fields->hitboxesShown) {
                m_debugDrawNode->clear();
                m_debugDrawNode->setVisible(false);
                m_fields->hitboxesShown = false;
            }
        }

        // Status overlay
        if (auto hud = m_fields->hud) {
            std::string t;
            if (s.showHud) {
                if (s.speedEnabled) t += fmt::format("Speed: {:.2f}x\n", s.speed);
                if (s.noclip) t += fmt::format("Noclip: ON ({} hits)\n", s.noclipHits);
                if (s.safeMode && s.attemptTainted) t += "Safe Mode: this run won't save\n";
            }
            hud->setString(t.c_str());
            hud->setVisible(!t.empty());
        }
    }

    void levelComplete() {
        auto& s = hacks::state();
        if (s.safeMode && s.attemptTainted) {
            Notification::create(
                "Safe Mode: cheats were used, completion not saved",
                NotificationIcon::Warning
            )->show();
            Loader::get()->queueInMainThread([] {
                if (auto pl = PlayLayer::get()) pl->onQuit();
            });
            return;
        }
        PlayLayer::levelComplete();
    }
};

// ------------------------------------------------------ PlayerObject hooks
class $modify(HackPlayerObject, PlayerObject) {
    void playDeathEffect() {
        if (hacks::state().noDeathEffect) return;
        PlayerObject::playDeathEffect();
    }

    // ---- Separate Dual Icons: swap the icon id when player 2 asks for a frame.
    void updatePlayerFrame(int frame) {
        PlayerObject::updatePlayerFrame(dual::frameFor(this, 0, frame));
    }
    void updatePlayerShipFrame(int frame) {
        PlayerObject::updatePlayerShipFrame(dual::frameFor(this, 1, frame));
    }
    void updatePlayerRollFrame(int frame) {
        PlayerObject::updatePlayerRollFrame(dual::frameFor(this, 2, frame));
    }
    void updatePlayerBirdFrame(int frame) {
        PlayerObject::updatePlayerBirdFrame(dual::frameFor(this, 3, frame));
    }
    void updatePlayerDartFrame(int frame) {
        PlayerObject::updatePlayerDartFrame(dual::frameFor(this, 4, frame));
    }
    void updatePlayerSwingFrame(int frame) {
        PlayerObject::updatePlayerSwingFrame(dual::frameFor(this, 7, frame));
    }
    void updatePlayerJetpackFrame(int frame) {
        PlayerObject::updatePlayerJetpackFrame(dual::frameFor(this, 8, frame));
    }

    // Robot and spider frames can't be hooked on every platform, so they are
    // re-applied right after the mode switches on.
    void toggleRobotMode(bool enable, bool noEffects) {
        PlayerObject::toggleRobotMode(enable, noEffects);
        if (enable && dual::active(this) && m_robotSprite) {
            this->updatePlayerRobotFrame(dual::frameFor(this, 5, 1));
        }
    }
    void toggleSpiderMode(bool enable, bool noEffects) {
        PlayerObject::toggleSpiderMode(enable, noEffects);
        if (enable && dual::active(this) && m_spiderSprite) {
            this->updatePlayerSpiderFrame(dual::frameFor(this, 6, 1));
        }
    }

    // ---- Separate Dual Icons: custom colours for player 2.
    void setColor(ccColor3B const& color) {
        if (dual::colorsActive(this)) {
            PlayerObject::setColor(dual::color(hacks::state().dualColor1));
        } else {
            PlayerObject::setColor(color);
        }
    }
    void setSecondColor(ccColor3B const& color) {
        if (dual::colorsActive(this)) {
            PlayerObject::setSecondColor(dual::color(hacks::state().dualColor2));
        } else {
            PlayerObject::setSecondColor(color);
        }
    }

    // Entering dual mode copies player 1's look onto player 2; undo that.
    void copyAttributes(PlayerObject* player) {
        PlayerObject::copyAttributes(player);
        if (dual::active(this)) dual::apply(this);
    }
};

// -------------------------------------------------------------- Safe Mode
// Prevents cheated attempts from being written to the save file.
class $modify(HackGJGameLevel, GJGameLevel) {
    void savePercentage(int percent, bool isPracticeMode, int clicks, int attempts, bool isChallenge) {
        auto& s = hacks::state();
        if (s.safeMode && s.attemptTainted) return;
        GJGameLevel::savePercentage(percent, isPracticeMode, clicks, attempts, isChallenge);
    }
};
