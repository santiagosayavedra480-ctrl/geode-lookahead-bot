#include "AutopilotEngine.hpp"
#include <algorithm>

InputDecision AutopilotEngine::decide(
    GameModeType mode,
    bool isGrounded,
    float speedMultiplier,
    const VisionFrame& frame
) {
    InputDecision out{};
    const float reactionDist = 52.f * std::clamp(speedMultiplier, 0.7f, 1.5f);

    switch (mode) {
        case GameModeType::Cube: {
            if (isGrounded && frame.nearestHazardDist < reactionDist) {
                out.tapEdge = true;
                out.shouldHold = true;
            } else if (frame.hasOrbAhead && (frame.orbX - frame.playerX) < 36.f && frame.nearestHazardDist < reactionDist * 1.4f) {
                out.tapEdge = true;
            }
            break;
        }
        case GameModeType::Ship:
        case GameModeType::Ufo: {
            float targetY = frame.playerY;
            if (frame.corridorTop < 90000.f && frame.corridorBottom > -90000.f) {
                targetY = (frame.corridorTop + frame.corridorBottom) * 0.5f;
            } else if (frame.nearestHazardDist < reactionDist * 1.8f) {
                targetY = (frame.nearestHazardY > frame.playerY) ? frame.playerY - 40.f : frame.playerY + 40.f;
            }
            out.shouldHold = (frame.playerY < targetY - 4.f);
            out.tapEdge = (mode == GameModeType::Ufo) && out.shouldHold && isGrounded;
            break;
        }
        case GameModeType::Wave: {
            float distToTop = frame.corridorTop - frame.playerY;
            float distToBottom = frame.playerY - frame.corridorBottom;
            out.shouldHold = (distToTop > distToBottom + 6.f) && (frame.nearestHazardDist < reactionDist * 2.2f);
            break;
        }
        case GameModeType::Ball:
        case GameModeType::Spider: {
            if (frame.nearestHazardDist < reactionDist) {
                out.tapEdge = true;
            }
            break;
        }
    }

    return out;
}
