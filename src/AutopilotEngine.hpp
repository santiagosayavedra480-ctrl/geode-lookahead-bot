#pragma once
#include "VisionScanner.hpp"

enum class GameModeType {
    Cube,
    Ship,
    Ball,
    Ufo,
    Wave,
    Spider
};

struct InputDecision {
    bool shouldHold = false;
    bool tapEdge = false;
};

class AutopilotEngine {
public:
    static InputDecision decide(
        GameModeType mode,
        bool isGrounded,
        float speedMultiplier,
        const VisionFrame& frame
    );
};
