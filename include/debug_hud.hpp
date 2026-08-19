// debug_hud.hpp

#pragma once

#include <cstdint>

struct DebugStats
{
    float fpsTime = 0.0f;
    int fpsFrames = 0;
    int fps = 0;

    bool benchmarkMode = false;
    bool benchmarkToggleHeld = false;
};

struct GameState;
struct GamepadState;

void updateDebugStats(
    GameState& game,
    float deltaTime
);

void renderDebugHud(
    const GameState& game,
    uint32_t* framebuffer
);

void updateDebugControls(
    GameState& game,
    const GamepadState& input
);