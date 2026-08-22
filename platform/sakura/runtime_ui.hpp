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


enum class RuntimeSettingItem : uint8_t
{
    Lcd,
    Hud,
    RenderDistance,
    Benchmark,
    Count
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

    RuntimeSettingItem selectedItem =
        RuntimeSettingItem::Lcd;

    uint8_t performanceWarmupFrames = 0;

    int8_t verticalRepeatDirection = 0;
    uint32_t verticalRepeatAtMs = 0;

    int8_t horizontalRepeatDirection = 0;
    uint32_t horizontalRepeatAtMs = 0;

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
