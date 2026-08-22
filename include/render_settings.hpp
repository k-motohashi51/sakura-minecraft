#pragma once

struct RenderSettings
{
    int renderDistanceChunks = 1;

    bool decreaseHeld = false;
    bool increaseHeld = false;
};

struct GamepadState;

int getMaxRenderDistanceChunks();

void setRenderDistanceChunks(
    RenderSettings& settings,
    int value
);

void updateRenderSettings(
    RenderSettings& settings,
    const GamepadState& input
);
