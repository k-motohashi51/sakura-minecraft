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
    Color8* framebuffer)
{
    clearScreen(
        framebuffer,
        COLOR8_BACKGROUND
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

    Color8 crosshairColor =
        game.interaction.target.valid
            ? COLOR8_YELLOW
            : COLOR8_WHITE;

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