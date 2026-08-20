#include <Arduino.h>

#include "framebuffer.hpp"
#include "game.hpp"
#include "lcd.hpp"
#include "sakura_input.hpp"


static GameState game;

static unsigned long previousMs = 0;


void setup()
{
    Serial.begin(115200);

    lcdInit();

    sakuraInputInit();

    gameInit(
        game
    );

    // 実機テストで使ってきた中央付近の開始位置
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

    gameUpdate(
        game,
        input,
        deltaTime
    );

    gameRender(
        game,
        framebuffer
    );

    lcdPresentFramebuffer2x(
        framebuffer
    );
}