#include <Arduino.h>
#include <cstdio>

#include "framebuffer.hpp"
#include "game.hpp"
#include "game_hud.hpp"
#include "debug_hud.hpp"
#include "lcd.hpp"
#include "sakura_input.hpp"
#include "graphics.hpp"


static unsigned long
lastRenderUs = 0;

static unsigned long
lastLcdUs = 0;

static unsigned long
lastWaitUs = 0;

static unsigned long
lastFrameUs = 0;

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

    // 通常ゲームHUD。R計測には含めない。
    renderGameHud(
        game,
        renderFramebuffer
    );

    // デバッグHUD。R計測には含めない。
    renderDebugHud(
        game,
        renderFramebuffer
    );


    // 1フレーム前の実測値を表示
    char timingText[32];

    std::snprintf(
        timingText,
        sizeof(timingText),
        "R:%lu LCD:%lu",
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
        "W:%lu F:%lu",
        lastWaitUs / 1000,
        lastFrameUs / 1000
    );


    drawText(
        renderFramebuffer,
        2,
        50,
        timingText,
        COLOR8_WHITE
    );


    // 前フレームのLCD転送について、
    // Render終了後に残っていた待ち時間だけ測る
    const unsigned long waitStartUs =
        micros();

    lcdWaitForPresentComplete();

    const unsigned long currentWaitUs =
        micros() - waitStartUs;


    // 今完了したLCD転送の
    // 実際の総所要時間
    const unsigned long currentLcdUs =
        lcdGetLastPresentUs();


    // 今描き終えたバッファを
    // 次のLCD表示側へ渡す
    Color8* temp =
        displayFramebuffer;

    displayFramebuffer =
        renderFramebuffer;

    renderFramebuffer =
        temp;


    // 次のLCD転送を開始。
    // DMAC利用時はFull / Interlacedともすぐreturnする。
    lcdPresentFramebuffer2x(
        displayFramebuffer
    );


    lastRenderUs =
        currentRenderUs;

    lastLcdUs =
        currentLcdUs;

    lastWaitUs =
        currentWaitUs;

    lastFrameUs =
        micros() - frameStartUs;
}
