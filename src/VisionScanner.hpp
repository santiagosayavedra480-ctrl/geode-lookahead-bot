#pragma once
#include <vector>

enum class EntityKind {
    Hazard,
    Solid,
    YellowOrb,
    BlueOrb,
    Pad,
    SpeedPortal,
    ModePortal
};

struct ScannedEntity {
    EntityKind kind;
    float x;
    float y;
    float width;
    float height;
};

struct VisionFrame {
    float playerX = 0.f;
    float playerY = 0.f;
    float rangeX = 320.f;
    float nearestHazardDist = 99999.f;
    float nearestHazardY = 0.f;
    float corridorTop = 99999.f;
    float corridorBottom = -99999.f;
    bool hasOrbAhead = false;
    float orbX = 0.f;
    float orbY = 0.f;
    std::vector<ScannedEntity> entities;
};

class VisionScanner {
public:
    static VisionFrame scanWindow(
        float playerX,
        float playerY,
        float speedMultiplier,
        float screenWidth,
        float lookaheadScreens,
        const std::vector<ScannedEntity>& levelObjects
    );
};
