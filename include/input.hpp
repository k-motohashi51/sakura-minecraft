#pragma once

struct GamepadState
{
    float moveX = 0.0f;
    float moveY = 0.0f;

    float lookX = 0.0f;
    float lookY = 0.0f;

    float leftTrigger = 0.0f;
    float rightTrigger = 0.0f;

    bool jump = false;
    bool inventory = false;
    bool placeBlock = false;
    bool breakBlock = false;
};