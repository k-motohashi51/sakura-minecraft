// game.hpp

#pragma once

#include <cstdint>
#include "config.hpp"
#include "input.hpp"
#include "world.hpp"

struct GameState
{
    World world{};

    float cameraX = 4.0f;
    float cameraY = 5.0f;
    float cameraZ = -4.0f;

    float yaw   = 0.0f;
    float pitch = 0.0f;
};

void gameInit(GameState& game);

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime
);

void gameRender(
    const GameState& game,
    uint32_t* framebuffer
);