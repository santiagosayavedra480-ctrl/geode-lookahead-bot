#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>

using namespace geode::prelude;

namespace {
    bool isJumpOrbObject(GameObject* obj) {
        if (!obj) {
            return false;
        }
        switch (obj->m_objectID) {
            case 84:
            case 141:
            case 142:
            case 1022:
            case 1333:
                return true;
            default:
                return obj->m_objectType == GameObjectType::YellowJumpPad;
        }
    }

    bool isHazardObject(GameObject* obj) {
        if (!obj) {
            return false;
        }
        switch (obj->m_objectID) {
            case 8:
            case 39:
            case 103:
            case 175:
                return true;
            default:
                return obj->m_objectType == GameObjectType::Hazard;
        }
    }
}

class $modify(BotPlayLayer, PlayLayer) {
    struct Fields {
        bool holdingJump = false;
        int holdTicks = 0;
    };

    void setJumpButton(bool down) {
        auto* base = static_cast<GJBaseGameLayer*>(this);
        base->handleButton(down, static_cast<int>(PlayerButton::Jump), true);
        m_fields->holdingJump = down;
        if (!down) {
            m_fields->holdTicks = 0;
        }
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto* mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            if (m_fields->holdingJump) {
                setJumpButton(false);
            }
            return;
        }

        auto* player = m_player1;
        if (!player) {
            return;
        }

        float lookaheadScale = static_cast<float>(
            mod->getSettingValue<double>("lookahead-scale")
        );
        float horizonX = player->getPositionX() + (140.0f * lookaheadScale);

        bool hazardAhead = false;
        bool orbAhead = false;

        if (m_objects) {
            for (auto* obj : CCArrayExt<GameObject*>(m_objects)) {
                if (!obj) {
                    continue;
                }
                float dx = obj->getPositionX() - player->getPositionX();
                if (dx < 0.0f || obj->getPositionX() > horizonX) {
                    continue;
                }
                float dy = std::fabs(obj->getPositionY() - player->getPositionY());
                if (dy > 90.0f) {
                    continue;
                }

                if (isJumpOrbObject(obj)) {
                    orbAhead = true;
                } else if (isHazardObject(obj)) {
                    hazardAhead = true;
                }
            }
        }

        if (m_fields->holdingJump) {
            m_fields->holdTicks++;
            if (m_fields->holdTicks >= 8 && !orbAhead) {
                setJumpButton(false);
            }
        }

        if ((hazardAhead || orbAhead) && !m_fields->holdingJump && player->m_isOnGround) {
            setJumpButton(true);
        }
    }
};
