#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

struct GamepadState
{
    float moveX;
    float moveY;

    float lookX;
    float lookY;

    float leftTrigger;
    float rightTrigger;

    bool jump;
    bool inventory;
    bool placeBlock;
    bool breakBlock;
};

float normalizeStick(Sint16 raw)
{
    constexpr int DEADZONE = 8000;

    int v = raw;
    int a = std::abs(v);

    if (a <= DEADZONE) {
        return 0.0f;
    }

    float value =
        static_cast<float>(a - DEADZONE) /
        static_cast<float>(32767 - DEADZONE);

    value = std::clamp(value, 0.0f, 1.0f);

    return v < 0 ? -value : value;
}

float normalizeTrigger(Sint16 raw)
{
    return std::clamp(
        static_cast<float>(raw) / 32767.0f,
        0.0f,
        1.0f
    );
}

GamepadState readGamepad(SDL_Gamepad* pad)
{
    GamepadState s{};

    s.moveX = normalizeStick(
        SDL_GetGamepadAxis(
            pad,
            SDL_GAMEPAD_AXIS_LEFTX
        )
    );

    s.moveY = -normalizeStick(
        SDL_GetGamepadAxis(
            pad,
            SDL_GAMEPAD_AXIS_LEFTY
        )
    );

    s.lookX = normalizeStick(
        SDL_GetGamepadAxis(
            pad,
            SDL_GAMEPAD_AXIS_RIGHTX
        )
    );

    s.lookY = -normalizeStick(
        SDL_GetGamepadAxis(
            pad,
            SDL_GAMEPAD_AXIS_RIGHTY
        )
    );

    s.leftTrigger = normalizeTrigger(
        SDL_GetGamepadAxis(
            pad,
            SDL_GAMEPAD_AXIS_LEFT_TRIGGER
        )
    );

    s.rightTrigger = normalizeTrigger(
        SDL_GetGamepadAxis(
            pad,
            SDL_GAMEPAD_AXIS_RIGHT_TRIGGER
        )
    );

    s.jump = SDL_GetGamepadButton(
        pad,
        SDL_GAMEPAD_BUTTON_SOUTH
    );

    s.inventory = SDL_GetGamepadButton(
        pad,
        SDL_GAMEPAD_BUTTON_NORTH
    );

    s.placeBlock =
        s.leftTrigger > 0.5f;

    s.breakBlock =
        s.rightTrigger > 0.5f;

    return s;
}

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
