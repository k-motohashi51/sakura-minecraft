// game.hpp

#pragma once

#include <cstdint>
#include "config.hpp"
#include "input.hpp"
#include "world.hpp"

struct GameState
{
    World world{};

    float playerX = 80.0f;
    float playerY = 60.0f;
};

void gameInit(GameState& game);

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime,
    uint32_t* framebuffer
);