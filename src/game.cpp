// game.cpp

#include <algorithm>

#include "game.hpp"
#include "graphics.hpp"

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime,
    uint32_t* framebuffer)
{
    deltaTime = std::min(deltaTime, 0.1f);
    game.playerX += input.moveX * PLAYER_SPEED * deltaTime;
    game.playerY += input.moveY * PLAYER_SPEED * deltaTime;

    game.playerX = std::clamp(
        game.playerX,
        0.0f,
        static_cast<float>(GAME_WIDTH - 4)
    );

    game.playerY = std::clamp(
        game.playerY,
        0.0f,
        static_cast<float>(GAME_HEIGHT - 4)
    );

    clearScreen(framebuffer, 0x202020);

    drawRect(
        framebuffer,
        static_cast<int>(game.playerX),
        static_cast<int>(game.playerY),
        4,
        4,
        0xFFFFFF
    );
}