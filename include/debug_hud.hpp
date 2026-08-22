// debug_hud.hpp

#pragma once

#include "color8.hpp"

struct DebugStats
{
    float fpsTime = 0.0f;
    int fpsFrames = 0;
    int fps = 0;

    bool benchmarkMode = false;
};

struct GameState;

void updateDebugStats(
    GameState& game,
    float deltaTime
);

void renderDebugHud(
    const GameState& game,
    Color8* framebuffer
);

void setBenchmarkMode(
    GameState& game,
    bool enabled
);
