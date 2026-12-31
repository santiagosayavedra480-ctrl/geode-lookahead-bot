#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "VisionScanner.hpp"
#include "AutopilotEngine.hpp"

using namespace geode::prelude;

class $modify(BotPlayLayer, PlayLayer) {
    struct Fields {
        bool wasHolding = false;
        std::vector<ScannedEntity> cachedObjects;
        bool objectsIndexed = false;
    };

    void indexLevelObjects() {
        auto fields = m_fields.self();
        fields->cachedObjects.clear();

        if (!m_objects) return;
        for (auto* obj : CCArrayExt<GameObject*>(m_objects)) {
            if (!obj) continue;

            ScannedEntity item{};
            item.x = obj->getPositionX();
            item.y = obj->getPositionY();
            item.width = 30.f;
            item.height = 30.f;

            if (obj->m_objectType == GameObjectType::Hazard) {
                item.kind = EntityKind::Hazard;
                fields->cachedObjects.push_back(item);
            } else if (obj->m_objectType == GameObjectType::YellowJumpPad || obj->m_objectType == GameObjectType::PinkJumpPad) {
                item.kind = EntityKind::Pad;
                fields->cachedObjects.push_back(item);
            } else if (obj->m_objectType == GameObjectType::YellowJumpOrb) {
                item.kind = EntityKind::YellowOrb;
                fields->cachedObjects.push_back(item);
            } else if (obj->m_objectType == GameObjectType::BlueJumpOrb) {
                item.kind = EntityKind::BlueOrb;
                fields->cachedObjects.push_back(item);
            } else if (obj->m_objectType == GameObjectType::Solid) {
                item.kind = EntityKind::Solid;
                fields->cachedObjects.push_back(item);
            }
        }
        fields->objectsIndexed = true;
    }

    GameModeType detectMode(PlayerObject* p) {
        if (!p) return GameModeType::Cube;
        if (p->m_isShip) return GameModeType::Ship;
        if (p->m_isBall) return GameModeType::Ball;
        if (p->m_isBird) return GameModeType::Ufo;
        if (p->m_isDart) return GameModeType::Wave;
        if (p->m_isSpider) return GameModeType::Spider;
        return GameModeType::Cube;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            if (m_fields->wasHolding && m_player1) {
                this->releaseButton(static_cast<int>(PlayerButton::Jump), true);
                m_fields->wasHolding = false;
            }
            return;
        }

        if (!m_fields->objectsIndexed) {
            indexLevelObjects();
        }

        if (!m_player1) return;

        if (mod->getSettingValue<bool>("safe-mode")) {
            m_isTestMode = true;
        }

        const float playerX = m_player1->getPositionX();
        const float playerY = m_player1->getPositionY();
        const float speedMult = m_player1->m_playerSpeed > 0.f ? m_player1->m_playerSpeed : 1.f;
        const float lookahead = static_cast<float>(mod->getSettingValue<double>("lookahead-scale"));
        const float winWidth = CCDirector::sharedDirector()->getWinSize().width;

        auto frame = VisionScanner::scanWindow(
            playerX,
            playerY,
            speedMult,
            winWidth,
            lookahead,
            m_fields->cachedObjects
        );

        const auto mode = detectMode(m_player1);
        const bool isGrounded = m_player1->m_isOnGround;
        const auto decision = AutopilotEngine::decide(mode, isGrounded, speedMult, frame);

        if (decision.tapEdge || (decision.shouldHold && !m_fields->wasHolding)) {
            this->pushButton(static_cast<int>(PlayerButton::Jump), true);
            m_fields->wasHolding = true;
        } else if (!decision.shouldHold && m_fields->wasHolding) {
            this->releaseButton(static_cast<int>(PlayerButton::Jump), true);
            m_fields->wasHolding = false;
        }
    }
};
