// game.cpp

#include <algorithm>

#include "game.hpp"
#include "graphics.hpp"

void gameInit(GameState& game)
{
    generateWorld(game.world);
}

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

    // blockの画面表示
    for (int y = 0; y < WORLD_HEIGHT; ++y) {
        for (int x = 0; x < WORLD_WIDTH; ++x) {
            BlockType block = getBlock(game.world, x, y);

            uint32_t color;

            switch (block) {
            case BlockType::Grass:
                color = 0x40A040;
                break;

            case BlockType::Dirt:
                color = 0x805020;
                break;

            case BlockType::Stone:
                color = 0x808080;
                break;

            case BlockType::Air:
            default:
                continue;
            }

            drawRect(
                framebuffer,
                x * 8,
                y * 8,
                8,
                8,
                color
            );
        }
    }

    drawRect(
        framebuffer,
        static_cast<int>(game.playerX),
        static_cast<int>(game.playerY),
        4,
        4,
        0xFFFFFF
    );
}