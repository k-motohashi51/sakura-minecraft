#pragma once

struct RenderSettings
{
    int renderDistanceChunks = 1;

    bool decreaseHeld = false;
    bool increaseHeld = false;
};

struct GamepadState;

void updateRenderSettings(
    RenderSettings& settings,
    const GamepadState& input
);