// game.cpp

#include "game.hpp"


void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime,
    uint32_t* framebuffer)
{
    game.playerX += input.moveX * PLAYER_SPEED * deltaTime;
    game.playerY += input.moveY * PLAYER_SPEED * deltaTime;

    for (int i = 0; i < GAME_WIDTH * GAME_HEIGHT; ++i) {
        framebuffer[i] = 0x202020;
    }

    int x = static_cast<int>(game.playerX);
    int y = static_cast<int>(game.playerY);

    if (x >= 0 && x < GAME_WIDTH &&
        y >= 0 && y < GAME_HEIGHT) {
        framebuffer[y * GAME_WIDTH + x] = 0xFFFFFF;
    }
}