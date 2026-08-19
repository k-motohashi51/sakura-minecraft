// game.cpp

#include <cstdio>

#include "game.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"
#include "player.hpp"
#include "interaction.hpp"


void gameInit(GameState& game)
{
    generateWorld(game.world);
}

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    updatePlayer(game, input, deltaTime);

    updateBlockInteraction(game, input);

    // fps表示用
    game.fpsTime += deltaTime;
    ++game.fpsFrames;

    if (game.fpsTime >= 0.5f) {

        game.fps =
            static_cast<int>(
                game.fpsFrames /
                game.fpsTime +
                0.5f
            );

        game.fpsTime = 0.0f;
        game.fpsFrames = 0;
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

    char buffer[64];

    // モード表示
    const char* modeText =
        game.mode == GameMode::Creative
            ? "MODE:CREATIVE"
            : "MODE:SURVIVAL";

    drawText(
        framebuffer,
        2,
        2,
        modeText,
        0xFFFFFF
    );

    // 座標表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "X:%.1f Y:%.1f Z:%.1f",
        static_cast<double>(game.cameraX),
        static_cast<double>(game.cameraY),
        static_cast<double>(game.cameraZ)
    );

    drawText(
        framebuffer,
        2,
        10,
        buffer,
        0xFFFFFF
    );

    // FPS表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "FPS:%d",
        game.fps
    );

    drawText(
        framebuffer,
        2,
        18,
        buffer,
        0xFFFFFF
    );
}