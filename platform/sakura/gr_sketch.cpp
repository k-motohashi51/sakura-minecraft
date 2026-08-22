#include <Arduino.h>
#include <cstdio>

#include "framebuffer.hpp"
#include "game.hpp"
#include "lcd.hpp"
#include "sakura_input.hpp"
#include "graphics.hpp"


static unsigned long lastRenderUs = 0;
static unsigned long lastLcdUs = 0;
static unsigned long lastFrameUs = 0;

static GameState game;

static Color8* renderFramebuffer =
    framebuffer;

static Color8* displayFramebuffer =
    framebufferBack;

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
    const unsigned long frameStartUs =
        micros();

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


    // 3D描画時間
    const unsigned long renderStartUs =
        micros();

    gameRender(
        game,
        renderFramebuffer
    );

    const unsigned long currentRenderUs =
        micros() - renderStartUs;


    // 1フレーム前の実測値を表示
    char timingText[32];

    std::snprintf(
        timingText,
        sizeof(timingText),
        "R:%lums L:%lums",
        lastRenderUs / 1000,
        lastLcdUs / 1000
    );

    drawText(
        renderFramebuffer,
        2,
        42,
        timingText,
        COLOR8_WHITE
    );

    std::snprintf(
        timingText,
        sizeof(timingText),
        "FRAME:%lums",
        lastFrameUs / 1000
    );

    drawText(
        renderFramebuffer,
        2,
        50,
        timingText,
        COLOR8_WHITE
    );


    // 前フレームのLCD転送と今フレームの
    // 描画を重ね、buffer swap直前でだけ完了を待つ。
    const unsigned long lcdStartUs =
        micros();

    lcdWaitForPresentComplete();


    // 今描き終えたバッファを
    // LCD表示側へ渡す
    Color8* temp =
        displayFramebuffer;

    displayFramebuffer =
        renderFramebuffer;

    renderFramebuffer =
        temp;

    lcdPresentFramebuffer2x(
        displayFramebuffer
    );

    const unsigned long currentLcdUs =
        micros() - lcdStartUs;


    lastRenderUs =
        currentRenderUs;

    lastLcdUs =
        currentLcdUs;

    lastFrameUs =
        micros() - frameStartUs;
}
