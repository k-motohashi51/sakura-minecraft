#include <SDL3/SDL.h>
#include <cstdint>
#include "game.hpp"

constexpr int WIDTH  = GAME_WIDTH;
constexpr int HEIGHT = GAME_HEIGHT;

static uint32_t framebuffer[WIDTH * HEIGHT];

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        return 1;
    }

    SDL_Window* window =
        SDL_CreateWindow("GR-SAKURA Emulator", 640, 480, 0);

    if (!window) {
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, nullptr);

    SDL_Texture* texture =
        SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_XRGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            WIDTH,
            HEIGHT
        );

    bool running = true;
    int frame = 0;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        // 仮の映像テスト
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                uint8_t r = (x + frame) & 255;
                uint8_t g = (y * 2) & 255;
                uint8_t b = 80;

                framebuffer[y * WIDTH + x] =
                    (r << 16) | (g << 8) | b;
            }
        }

        SDL_UpdateTexture(
            texture,
            nullptr,
            framebuffer,
            WIDTH * sizeof(uint32_t)
        );

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);

        ++frame;
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
