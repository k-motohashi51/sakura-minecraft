#include <SDL3/SDL.h>

#include <cstdint>
#include <cstdio>

#include "color8.hpp"
#include "game.hpp"
#include "game_hud.hpp"
#include "debug_hud.hpp"
#include "sdl_input.hpp"
#include "benchmark_logger.hpp"

constexpr int WIDTH  = GAME_WIDTH;
constexpr int HEIGHT = GAME_HEIGHT;

static Color8 framebuffer[
    WIDTH * HEIGHT
];

// SDL表示専用。
// GR-SAKURAには存在しないバッファ。
static uint32_t displayBuffer[
    WIDTH * HEIGHT
];

int main()
{
    // SDL初期化
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        std::printf("SDL init error: %s\n", SDL_GetError());
        return 1;
    }

    // ウィンドウ作成
    SDL_Window* window =
        SDL_CreateWindow(
            "GR-SAKURA Emulator",
            640,
            480,
            0
        );

    if (!window) {
        std::printf("Window error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Renderer作成
    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, nullptr);
    
    if (!renderer) {
        std::printf("Renderer error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // 160x120 framebuffer用Texture
    SDL_Texture* texture =
        SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_XRGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            WIDTH,
            HEIGHT
        );

    if (!texture) {
        std::printf("Texture error: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }


    // ゲームパッドを1台開く
    SDL_Gamepad* gamepad = nullptr;

    int gamepadCount = 0;
    SDL_JoystickID* gamepadIds =
        SDL_GetGamepads(&gamepadCount);

    if (gamepadIds && gamepadCount > 0) {
        gamepad = SDL_OpenGamepad(gamepadIds[0]);

        if (gamepad) {
            std::printf(
                "Gamepad connected: %s\n",
                SDL_GetGamepadName(gamepad)
            );
        }
    }

    SDL_free(gamepadIds);

    BenchmarkLogger benchmark{};

    const Uint64 performanceFrequency =
        SDL_GetPerformanceFrequency();

    // ゲーム状態
    GameState game{};
    gameInit(game);

    bool running = true;

    Uint64 previousTime = SDL_GetTicks();

    while (running) {
        // ===
        Uint64 currentTime = SDL_GetTicks();

        float deltaTime =
            static_cast<float>(currentTime - previousTime) / 1000.0f;

        previousTime = currentTime;
        // ===

        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        // 入力取得
        GamepadState input{};

        if (gamepad) {
            input = readGamepad(gamepad);
        }

        Uint64 updateStart =
            SDL_GetPerformanceCounter();

        // ゲーム本体を1フレーム更新
        gameUpdate(
            game,
            input,
            deltaTime
        );

        Uint64 updateEnd =
            SDL_GetPerformanceCounter();

        double updateMs =
            static_cast<double>(
                updateEnd - updateStart
            ) *
            1000.0 /
            static_cast<double>(
                performanceFrequency
            );

        Uint64 renderStart =
            SDL_GetPerformanceCounter();

        RenderStats renderStats =
            gameRender(
                game,
                framebuffer
            );

        Uint64 renderEnd =
            SDL_GetPerformanceCounter();

        double renderMs =
            static_cast<double>(
                renderEnd - renderStart
            ) *
            1000.0 /
            static_cast<double>(
                performanceFrequency
            );

        // HUDはrender benchmarkに含めない。
        renderGameHud(
            game,
            framebuffer
        );

        renderDebugHud(
            game,
            framebuffer
        );

        recordBenchmarkFrame(
            benchmark,
            game,
            deltaTime,
            updateMs,
            renderMs,
            renderStats
        );

        // 8bit RGB332 framebuffer
        //     ↓
        // SDL用 XRGB8888
        for (int i = 0;
            i < WIDTH * HEIGHT;
            ++i) {

            displayBuffer[i] =
                color8ToRgb888(
                    framebuffer[i]
                );
        }

        // framebuffer → SDL Texture
        SDL_UpdateTexture(
            texture,
            nullptr,
            displayBuffer,
            WIDTH * sizeof(uint32_t)
        );

        // 画面表示
        SDL_RenderClear(renderer);
        SDL_RenderTexture(
            renderer,
            texture,
            nullptr,
            nullptr
        );
        SDL_RenderPresent(renderer);

        // 今は簡易的に約60fps
        SDL_Delay(16);
    }

    if (writeBenchmarkCsv(
            benchmark,
            "benchmark.csv")) {

        std::printf(
            "Benchmark written: benchmark.csv\n"
        );

    } else {

        std::printf(
            "Failed to write benchmark.csv\n"
        );
    }

    if (gamepad) {
        SDL_CloseGamepad(gamepad);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
