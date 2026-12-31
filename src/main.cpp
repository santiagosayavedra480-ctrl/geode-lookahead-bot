#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "VisionScanner.hpp"
#include "AutopilotEngine.hpp"

using namespace geode::prelude;

namespace {
    bool isJumpOrbObject(GameObject* obj) {
        if (!obj) {
            return false;
        }
        // En bindings 2.2091 no existen YellowJumpOrb / BlueJumpOrb en GameObjectType;
        // filtramos por IDs conocidos de orbes en GD (amarillo=142, azul=84, rosa=141, verde=1022, negro=1333)
        // y mantenemos YellowJumpPad como respaldo seguro si el scanner lo clasifica ahí.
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
}

class $modify(BotPlayLayer, PlayLayer) {
    struct Fields {
        VisionScanner scanner;
        AutopilotEngine engine;
        bool holdingJump = false;
        int holdTicks = 0;
    };

    void pressJump() {
        auto* base = static_cast<GJBaseGameLayer*>(this);
        base->pushButton(PlayerButton::Jump, true);
        m_fields->holdingJump = true;
        m_fields->holdTicks = 0;
    }

    void releaseJump() {
        auto* base = static_cast<GJBaseGameLayer*>(this);
        base->releaseButton(PlayerButton::Jump, true);
        m_fields->holdingJump = false;
        m_fields->holdTicks = 0;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto* mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            if (m_fields->holdingJump) {
                releaseJump();
            }
            return;
        }

        float lookaheadScale = static_cast<float>(
            mod->getSettingValue<double>("lookahead-scale")
        );

        auto scanResult = m_fields->scanner.scan(this, lookaheadScale);

        bool orbAhead = false;
        if (scanResult.nearestObject) {
            orbAhead = isJumpOrbObject(scanResult.nearestObject);
        }

        auto decision = m_fields->engine.evaluate(this, scanResult, orbAhead);

        if (m_fields->holdingJump) {
            m_fields->holdTicks++;
            if (!decision.holdJump || m_fields->holdTicks >= decision.maxHoldTicks) {
                releaseJump();
            }
        }

        if (decision.shouldJump && !m_fields->holdingJump) {
            pressJump();
        }
    }
};
