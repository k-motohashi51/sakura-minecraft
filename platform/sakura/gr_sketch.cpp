#include <Arduino.h>

#include "framebuffer.hpp"
#include "game.hpp"
#include "game_hud.hpp"
#include "lcd.hpp"
#include "memory_stats.hpp"
#include "sakura_input.hpp"
#include "runtime_ui.hpp"


static RuntimeUiPerformanceMetrics
performanceMetrics{};

static RuntimeUiState
runtimeUiState{};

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

    // setup完了後からstack最大量を監視
    memoryStatsInitStackHighWater();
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

    const int renderDistanceBefore =
        game.renderSettings.renderDistanceChunks;

    GamepadState input =
        readSakuraInput();

    const bool uiConsumesInput =
        runtimeUiUpdate(
            runtimeUiState,
            game,
            input
        );

    if (!uiConsumesInput) {
        gameUpdate(
            game,
            input,
            deltaTime
        );
    }

    if (
        game.renderSettings.renderDistanceChunks !=
        renderDistanceBefore
    ) {
        runtimeUiStartPerformanceWarmup(
            runtimeUiState
        );

        performanceMetrics.valid =
            false;
    }


    // 3D描画時間
    const unsigned long renderStartUs =
        micros();

    gameRender(
        game,
        renderFramebuffer
    );

    const unsigned long currentRenderUs =
        micros() - renderStartUs;

    if (!runtimeUiState.settingsOpen) {
        renderGameHud(
            game,
            renderFramebuffer
        );
    }

    runtimeUiRender(
        runtimeUiState,
        game,
        renderFramebuffer,
        performanceMetrics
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


    const unsigned long currentFrameUs =
        micros() - frameStartUs;

    if (
        runtimeUiAcceptPerformanceSample(
            runtimeUiState
        )
    ) {
        performanceMetrics.renderUs =
            currentRenderUs;

        performanceMetrics.lcdUs =
            currentLcdUs;

        performanceMetrics.waitUs =
            currentWaitUs;

        performanceMetrics.frameUs =
            currentFrameUs;

        performanceMetrics.valid =
            true;
    } else {
        performanceMetrics.valid =
            false;
    }
}
