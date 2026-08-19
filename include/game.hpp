// game.hpp

#pragma once

#include <cstdint>
#include "config.hpp"
#include "input.hpp"
#include "world.hpp"
#include "player.hpp"
#include "interaction.hpp"

enum class GameMode : uint8_t
{
    Survival,
    Creative
};

struct GameState
{
    World world{};

    GameMode mode = GameMode::Survival;

    PlayerState player{};
    InteractionState interaction{};

    float fpsTime = 0.0f;
    int fpsFrames = 0;
    int fps = 0;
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