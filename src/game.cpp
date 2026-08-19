// game.cpp

#include "game.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"
#include "player.hpp"
#include "interaction.hpp"
#include "debug_hud.hpp"


void gameInit(GameState& game)
{
    generateWorld(game.world);
}

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    updateDebugControls(
        game,
        input
    );

    if (!game.debug.benchmarkMode) {

        updatePlayer(
            game,
            input,
            deltaTime
        );

        updateBlockInteraction(
            game,
            input
        );
    }

    updateRenderSettings(
        game.renderSettings,
        input
    );

    updateDebugStats(
        game,
        deltaTime
    );
}

RenderStats gameRender(
    const GameState& game,
    uint32_t* framebuffer)
{
    clearScreen(
        framebuffer,
        0x202020
    );

    Camera3D camera{
        {
            game.player.x,
            game.player.y,
            game.player.z
        },
        game.player.yaw,
        game.player.pitch
    };

    RenderStats renderStats =
        renderVoxelWorld(
            game.world,
            camera,
            game.renderSettings,
            framebuffer
        );

    int centerX = GAME_WIDTH / 2;
    int centerY = GAME_HEIGHT / 2;

    // ブロックを狙っていれば黄色
    // 何もなければ白
    uint32_t crosshairColor =
        game.interaction.target.valid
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

    renderDebugHud(
        game,
        framebuffer
    );

    return renderStats;
}