#include <Arduino.h>

#include "framebuffer.hpp"
#include "game.hpp"
#include "graphics.hpp"
#include "lcd.hpp"
#include "player.hpp"
#include "renderer3d.hpp"
#include "sakura_input.hpp"


static GameState game;

static unsigned long previousMs = 0;


void setup()
{
    lcdInit();

    sakuraInputInit();

    generateWorld(
        game.world
    );

    // 今までのカメラ位置を維持
    game.player.x = 12.0f;
    game.player.y = 5.0f;
    game.player.z = 12.0f;

    game.player.yaw = 0.0f;
    game.player.pitch = 0.0f;

    game.renderSettings.renderDistanceChunks =
        1;

    previousMs = millis();
}


void loop()
{
    unsigned long currentMs =
        millis();

    float deltaTime =
        static_cast<float>(
            currentMs - previousMs
        ) * 0.001f;

    previousMs = currentMs;

    if (deltaTime > 0.25f) {
        deltaTime = 0.25f;
    }

    GamepadState input =
        readSakuraInput();

    // PC版と同じplayer更新処理
    updatePlayer(
        game,
        input,
        deltaTime
    );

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

    renderVoxelWorld(
        game.world,
        camera,
        game.renderSettings,
        framebuffer
    );

    lcdPresentFramebuffer2x(
        framebuffer
    );
}