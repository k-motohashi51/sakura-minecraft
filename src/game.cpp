// game.cpp

#include <algorithm>
#include <cmath>

#include "game.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"

static BlockTarget raycastBlock(
    const GameState& game)
{
    constexpr float MAX_DISTANCE = 6.0f;
    constexpr float STEP = 0.05f;

    float cosPitch = std::cos(game.pitch);

    float dirX =
        std::sin(game.yaw) * cosPitch;

    float dirY =
        -std::sin(game.pitch);

    float dirZ =
        std::cos(game.yaw) * cosPitch;

    int previousX = 0;
    int previousY = 0;
    int previousZ = 0;

    bool hasPreviousAir = false;

    for (float distance = STEP;
         distance <= MAX_DISTANCE;
         distance += STEP) {

        float px =
            game.cameraX +
            dirX * distance;

        float py =
            game.cameraY +
            dirY * distance;

        float pz =
            game.cameraZ +
            dirZ * distance;

        int blockX =
            static_cast<int>(
                std::floor(px + 0.5f)
            );

        int blockY =
            static_cast<int>(
                std::floor(py + 0.5f)
            );

        int blockZ =
            static_cast<int>(
                std::floor(pz + 0.5f)
            );

        BlockType block =
            getBlock(
                game.world,
                blockX,
                blockY,
                blockZ
            );

        if (isSolid(block)) {

            BlockTarget result{};

            result.valid = true;

            result.x = blockX;
            result.y = blockY;
            result.z = blockZ;

            if (hasPreviousAir) {
                result.placeX = previousX;
                result.placeY = previousY;
                result.placeZ = previousZ;
            } else {
                result.valid = false;
            }

            return result;
        }

        // 今いる場所はAirなので、
        // 次にブロックへ当たったときの設置候補にする
        previousX = blockX;
        previousY = blockY;
        previousZ = blockZ;

        hasPreviousAir = true;
    }

    return {};
}

void gameInit(GameState& game)
{
    generateWorld(game.world);
}

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    constexpr float LOOK_SPEED = 2.0f;
    constexpr float MOVE_SPEED = 3.0f;
    constexpr float MAX_PITCH = 1.3f;

    // 視点
    game.yaw +=
        input.lookX *
        LOOK_SPEED *
        deltaTime;

    game.pitch -=
        input.lookY *
        LOOK_SPEED *
        deltaTime;

    game.pitch = std::clamp(
        game.pitch,
        -MAX_PITCH,
        MAX_PITCH
    );

    // 移動方向
    float forwardX =
        std::sin(game.yaw);

    float forwardZ =
        std::cos(game.yaw);

    float rightX =
        std::cos(game.yaw);

    float rightZ =
        -std::sin(game.yaw);

    // 移動
    game.cameraX +=
        (
            forwardX * input.moveY +
            rightX   * input.moveX
        ) *
        MOVE_SPEED *
        deltaTime;

    game.cameraZ +=
        (
            forwardZ * input.moveY +
            rightZ   * input.moveX
        ) *
        MOVE_SPEED *
        deltaTime;

    // ブロック選択
    game.target =
        raycastBlock(game);
        
    // RT
    bool breakPressed =
        input.breakBlock &&
        !game.breakHeld;

    game.breakHeld =
        input.breakBlock;

    // LT
    bool placePressed =
        input.placeBlock &&
        !game.placeHeld;

    game.placeHeld =
        input.placeBlock;

    // 破壊
    if (breakPressed &&
        game.target.valid) {

        setBlock(
            game.world,
            game.target.x,
            game.target.y,
            game.target.z,
            BlockType::Air
        );

        game.target =
            raycastBlock(game);
    }

    // 設置
    if (placePressed &&
        game.target.valid) {

        setBlock(
            game.world,
            game.target.placeX,
            game.target.placeY,
            game.target.placeZ,
            BlockType::Grass
        );

        game.target =
            raycastBlock(game);
    }
}

void gameRender(
    const GameState& game,
    uint32_t* framebuffer)
{
    clearScreen(
        framebuffer,
        0x202020
    );

    Camera3D camera{
        {
            game.cameraX,
            game.cameraY,
            game.cameraZ
        },
        game.yaw,
        game.pitch
    };

    renderVoxelWorld(
        game.world,
        camera,
        framebuffer
    );

    int centerX = GAME_WIDTH / 2;
    int centerY = GAME_HEIGHT / 2;

    // ブロックを狙っていれば黄色
    // 何もなければ白
    uint32_t crosshairColor =
        game.target.valid
            ? 0xFFFF00
            : 0xFFFFFF;

    drawLine(
        framebuffer,
        centerX - 2,
        centerY,
        centerX + 2,
        centerY,
        crosshairColor
    );

    drawLine(
        framebuffer,
        centerX,
        centerY - 2,
        centerX,
        centerY + 2,
        crosshairColor
    );
}