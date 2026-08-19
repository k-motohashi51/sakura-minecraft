#include "sdl_input.hpp"

#include <algorithm>
#include <cmath>

static float normalizeStick(Sint16 raw)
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

static float normalizeTrigger(Sint16 raw)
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

    s.descend = SDL_GetGamepadButton(
        pad,
        SDL_GAMEPAD_BUTTON_EAST
    );

    s.inventory = SDL_GetGamepadButton(
        pad,
        SDL_GAMEPAD_BUTTON_NORTH
    );

    s.toggleMode = SDL_GetGamepadButton(
        pad,
        SDL_GAMEPAD_BUTTON_BACK
    );

    s.placeBlock =
        s.leftTrigger > 0.5f;

    s.breakBlock =
        s.rightTrigger > 0.5f;

    s.renderDistanceDown =
        SDL_GetGamepadButton(
            pad,
            SDL_GAMEPAD_BUTTON_LEFT_SHOULDER
        );

    s.renderDistanceUp =
        SDL_GetGamepadButton(
            pad,
            SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER
        );

    s.toggleBenchmark =
        SDL_GetGamepadButton(
            pad,
            SDL_GAMEPAD_BUTTON_START
        );

    return s;
}