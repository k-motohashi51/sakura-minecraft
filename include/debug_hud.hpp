// debug_hud.hpp

#pragma once

#include <cstdint>

struct GameState;

void updateDebugStats(
    GameState& game,
    float deltaTime
);

void renderDebugHud(
    const GameState& game,
    uint32_t* framebuffer
);