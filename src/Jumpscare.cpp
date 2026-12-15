#include "Jumpscare.hpp"
#include "Hacks.hpp"
#include <Geode/ui/OverlayManager.hpp>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <random>
#include <string>

using namespace geode::prelude;

namespace {

// Geode 6 returns an asp::fs::Path from getConfigDir() (older versions return a
// std::filesystem::path). Both have .string(), so build a std path from that.
std::filesystem::path configFile(std::string const& name) {
    return std::filesystem::path(Mod::get()->getConfigDir().string()) / name;
}

// Full-screen node. It uses real time (not the game's scheduler speed), so the
// speedhack can't stretch or shrink the jumpscare.
class JumpscareNode : public CCNode {
protected:
    std::chrono::steady_clock::time_point m_start;
    float m_duration = 1.2f;
    bool m_shake = true;
    CCSprite* m_sprite = nullptr;
    CCPoint m_basePos;
    float m_baseScale = 1.f;

    bool setup(CCSprite* sprite, float duration, bool shake) {
        if (!CCNode::init()) return false;

        auto win = CCDirector::get()->getWinSize();
        auto bg = CCLayerColor::create(ccc4(0, 0, 0, 255), win.width, win.height);
        this->addChild(bg);

        if (sprite) {
            auto size = sprite->getContentSize();
            if (size.width > 0.f && size.height > 0.f) {
                m_baseScale = std::max(win.width / size.width, win.height / size.height);
            }
            m_basePos = CCPoint(win.width / 2.f, win.height / 2.f);
            sprite->setPosition(m_basePos);
            sprite->setScale(m_baseScale * 1.1f);
            this->addChild(sprite);
            m_sprite = sprite;
        }

        m_duration = duration;
        m_shake = shake;
        m_start = std::chrono::steady_clock::now();
        this->scheduleUpdate();
        return true;
    }

public:
    static JumpscareNode* create(CCSprite* sprite, float duration, bool shake) {
        auto ret = new JumpscareNode();
        if (ret->setup(sprite, duration, shake)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void update(float) override {
        float t = std::chrono::duration<float>(std::chrono::steady_clock::now() - m_start).count();
        if (t >= m_duration) {
            this->retain();
            this->removeFromParentAndCleanup(true);
            this->autorelease();
            return;
        }
        if (m_sprite) {
            float p = t / m_duration;
            m_sprite->setScale(m_baseScale * (1.1f + 0.25f * p));
            if (m_shake) {
                float dx = (std::rand() % 2001 - 1000) / 1000.f * 7.f;
                float dy = (std::rand() % 2001 - 1000) / 1000.f * 7.f;
                m_sprite->setPosition({m_basePos.x + dx, m_basePos.y + dy});
            }
        }
    }
};

CCSprite* loadImage(int id) {
    if (id == hacks::kJsImageCustom) {
        std::error_code ec;
        auto path = configFile("jumpscare.png");
        if (std::filesystem::exists(path, ec)) {
            if (auto spr = CCSprite::create(path.string().c_str())) return spr;
        }
        id = 1; // custom file missing -> fall back to the first built-in image
    }
    CCSprite* spr = nullptr;
    switch (id) {
        case 2:  spr = CCSprite::create(std::string("jumpscare2.png"_spr).c_str()); break;
        case 3:  spr = CCSprite::create(std::string("jumpscare3.png"_spr).c_str()); break;
        case 4:  spr = CCSprite::create(std::string("jumpscare4.png"_spr).c_str()); break;
        default: spr = CCSprite::create(std::string("jumpscare1.png"_spr).c_str()); break;
    }
    return spr; // may be null; the node then just shows black
}

void playSound() {
    auto& s = hacks::state();
    if (s.jsSound == 0) return;

    float volume = std::clamp(static_cast<float>(s.jsVolume) / 100.f, 0.f, 1.f);
    auto engine = FMODAudioEngine::get();
    if (!engine) return;

    if (s.jsSound == 2) {
        std::error_code ec;
        for (char const* ext : {"ogg", "mp3", "wav"}) {
            auto path = configFile(std::string("jumpscare_sound.") + ext);
            if (std::filesystem::exists(path, ec)) {
                engine->playEffect(path.string(), 1.f, 0.f, volume);
                return;
            }
        }
        // no custom file found -> use the built-in sound
    }
    engine->playEffect(std::string("jumpscare.wav"_spr), 1.f, 0.f, volume);
}

} // namespace

namespace jumpscare {

void trigger(bool force) {
    auto& s = hacks::state();
    if (!force) {
        if (!s.jumpscare) return;
        if (s.jsChance < 100) {
            static std::mt19937 rng{std::random_device{}()};
            int roll = std::uniform_int_distribution<int>(1, 100)(rng);
            if (roll > s.jsChance) return;
        }
    }

    // Both players can die on the same frame; only show one jumpscare per second.
    static std::chrono::steady_clock::time_point last{};
    auto now = std::chrono::steady_clock::now();
    if (now - last < std::chrono::milliseconds(1000)) return;
    last = now;

    auto overlay = OverlayManager::get();
    if (!overlay) return;

    auto node = JumpscareNode::create(loadImage(s.jsImage), s.jsDuration, s.jsShake);
    if (!node) return;
    overlay->addChild(node, 20000);
    playSound();
}

} // namespace jumpscare
