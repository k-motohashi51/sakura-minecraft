#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "input.hpp"
#include "sdl_input.hpp"

int main()
{    
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        std::printf(
            "SDL Init error: %s\n",
            SDL_GetError()
        );
        return 1;
    }

    SDL_Window* window =
        SDL_CreateWindow(
            "Xbox Input Test",
            640,
            480,
            0
        );

    int count = 0;
    SDL_JoystickID* ids =
        SDL_GetGamepads(&count);

    if (!ids || count == 0) {
        std::printf("No gamepad found\n");

        SDL_free(ids);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Gamepad* pad =
        SDL_OpenGamepad(ids[0]);

    SDL_free(ids);

    if (!pad) {
        std::printf(
            "Open error: %s\n",
            SDL_GetError()
        );

        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    std::printf(
        "Connected: %s\n",
        SDL_GetGamepadName(pad)
    );

    bool running = true;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        GamepadState s =
            readGamepad(pad);

        std::printf(
            "\r"
            "MOVE %+5.2f %+5.2f  "
            "LOOK %+5.2f %+5.2f  "
            "LT %.2f RT %.2f  "
            "A %d",
            s.moveX,
            s.moveY,
            s.lookX,
            s.lookY,
            s.leftTrigger,
            s.rightTrigger,
            s.jump
        );

        std::fflush(stdout);

        SDL_Delay(16);
    }

    SDL_CloseGamepad(pad);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
