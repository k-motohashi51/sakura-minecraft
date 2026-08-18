// game.hpp

#pragma once

#include <cstdint>
#include "input.hpp"

constexpr int GAME_WIDTH = 160;
constexpr int GAME_HEIGHT = 120;

struct GameState
{
    float playerX = 80.0f;
    float playerY = 60.0f;
};

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    uint32_t* framebuffer
);