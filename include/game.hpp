// game.hpp

#pragma once

#include <cstdint>
#include "config.hpp"
#include "input.hpp"
#include "world.hpp"

enum class GameMode : uint8_t
{
    Survival,
    Creative
};

struct BlockTarget
{
    bool valid = false;

    // 当たったブロック
    int x = 0;
    int y = 0;
    int z = 0;

    // その1つ手前のAir
    int placeX = 0;
    int placeY = 0;
    int placeZ = 0;
};

struct GameState
{
    World world{};

    GameMode mode = GameMode::Survival;

    float cameraX = 4.0f;
    float cameraY = 5.0f;
    float cameraZ = 4.0f;

    float velocityY = 0.0f;
    bool onGround = false;

    float yaw   = 0.0f;
    float pitch = 0.0f;

    BlockTarget target{};

    bool breakHeld = false; // 一瞬で壊しすぎて貫通するのを防ぐ
    bool placeHeld = false;
    bool jumpHeld = false;
    bool modeToggleHeld = false;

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