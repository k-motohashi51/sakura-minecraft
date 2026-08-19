// game.cpp

#include <algorithm>

#include "game.hpp"
#include "graphics.hpp"

static bool isPixelSolid(const World& world, int pixelX, int pixelY);
static bool collidesWithWorld(const World& world, float x, float y);

void gameInit(GameState& game)
{
    generateWorld(game.world);
}

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    deltaTime = std::min(deltaTime, 0.1f);

    // ジャンプ
    if (input.jump && game.onGround) {
        game.velocityY = -JUMP_SPEED;
        game.onGround = false;
    }

    // 重力
    game.velocityY += GRAVITY * deltaTime;

    // X方向の移動
    float newX =
        game.playerX +
        input.moveX * PLAYER_SPEED * deltaTime;

    newX = std::clamp(
        newX,
        0.0f,
        static_cast<float>(GAME_WIDTH - PLAYER_SIZE)
    );

    if (!collidesWithWorld(
            game.world,
            newX,
            game.playerY)) {
        game.playerX = newX;
    }

    // Y方向の移動
    float newY =
        game.playerY +
        game.velocityY * deltaTime;

    newY = std::clamp(
        newY,
        0.0f,
        static_cast<float>(GAME_HEIGHT - PLAYER_SIZE)
    );

    game.onGround = false;

    if (!collidesWithWorld(
            game.world,
            game.playerX,
            newY)) {

        game.playerY = newY;

    } else {
        // 下向きに移動して衝突した = 地面
        if (game.velocityY > 0.0f) {
            game.onGround = true;
        }

        game.velocityY = 0.0f;
    }
}

void gameRender(
    const GameState& game,
    uint32_t* framebuffer)
{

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
                x * BLOCK_SIZE,
                y * BLOCK_SIZE,
                BLOCK_SIZE,
                BLOCK_SIZE,
                color
            );
        }
    }

    drawRect(
        framebuffer,
        static_cast<int>(game.playerX),
        static_cast<int>(game.playerY),
        PLAYER_SIZE,
        PLAYER_SIZE,
        0xFFFFFF
    );
}

static bool isPixelSolid(
    const World& world,
    int pixelX,
    int pixelY)
{
    int blockX = pixelX / BLOCK_SIZE;
    int blockY = pixelY / BLOCK_SIZE;

    BlockType block =
        getBlock(world, blockX, blockY);

    return isSolid(block);
}

static bool collidesWithWorld(
    const World& world,
    float x,
    float y)
{
    int left   = static_cast<int>(x);
    int right  = static_cast<int>(x) + PLAYER_SIZE - 1;
    int top    = static_cast<int>(y);
    int bottom = static_cast<int>(y) + PLAYER_SIZE - 1;

    return
        isPixelSolid(world, left,  top) ||
        isPixelSolid(world, right, top) ||
        isPixelSolid(world, left,  bottom) ||
        isPixelSolid(world, right, bottom);
}