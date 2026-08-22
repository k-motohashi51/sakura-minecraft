#pragma once

#include <stdint.h>

#include "color8.hpp"


enum class RuntimeHudView : uint8_t
{
    All,
    Debug,
    Performance,
    Memory,
    Off
};


struct RuntimeUiPerformanceMetrics
{
    bool valid = false;

    unsigned long renderUs = 0;
    unsigned long lcdUs = 0;
    unsigned long waitUs = 0;
    unsigned long frameUs = 0;
};


struct RuntimeUiState
{
    bool settingsOpen = false;

    int selectedItem = 0;

    uint8_t performanceWarmupFrames = 0;

    RuntimeHudView hudView =
        RuntimeHudView::All;

    bool openHeld = false;

    bool upHeld = false;
    bool downHeld = false;

    bool leftHeld = false;
    bool rightHeld = false;

    bool confirmHeld = false;
    bool cancelHeld = false;
};


struct GameState;
struct GamepadState;


bool runtimeUiUpdate(
    RuntimeUiState& state,
    GameState& game,
    const GamepadState& input
);


void runtimeUiRender(
    const RuntimeUiState& state,
    const GameState& game,
    Color8* framebuffer,
    const RuntimeUiPerformanceMetrics& metrics
);


void runtimeUiStartPerformanceWarmup(
    RuntimeUiState& state
);

bool runtimeUiAcceptPerformanceSample(
    RuntimeUiState& state
);
