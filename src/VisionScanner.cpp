#include "VisionScanner.hpp"
#include <algorithm>

VisionFrame VisionScanner::scanWindow(
    float playerX,
    float playerY,
    float speedMultiplier,
    float screenWidth,
    float lookaheadScreens,
    const std::vector<ScannedEntity>& levelObjects
) {
    VisionFrame frame;
    frame.playerX = playerX;
    frame.playerY = playerY;
    frame.rangeX = screenWidth * lookaheadScreens * std::clamp(speedMultiplier, 0.7f, 1.6f);

    const float maxX = playerX + frame.rangeX;

    for (const auto& obj : levelObjects) {
        if (obj.x < playerX - 24.f || obj.x > maxX) {
            continue;
        }

        frame.entities.push_back(obj);

        if (obj.kind == EntityKind::Hazard) {
            float dist = obj.x - playerX;
            if (dist >= 0.f && dist < frame.nearestHazardDist) {
                frame.nearestHazardDist = dist;
                frame.nearestHazardY = obj.y;
            }
            if (obj.y > playerY && obj.y < frame.corridorTop) {
                frame.corridorTop = obj.y;
            }
            if (obj.y <= playerY && obj.y > frame.corridorBottom) {
                frame.corridorBottom = obj.y;
            }
        } else if (obj.kind == EntityKind::YellowOrb || obj.kind == EntityKind::BlueOrb) {
            if (!frame.hasOrbAhead || obj.x < frame.orbX) {
                frame.hasOrbAhead = true;
                frame.orbX = obj.x;
                frame.orbY = obj.y;
            }
        }
    }

    return frame;
}
