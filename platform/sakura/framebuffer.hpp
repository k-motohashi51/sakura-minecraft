#pragma once

#include <stdint.h>

#include "config.hpp"

// 160 x 120 x 1byte = 19,200 bytes
extern uint8_t framebuffer[
    GAME_WIDTH * GAME_HEIGHT
];

enum FramebufferColor : uint8_t
{
    COLOR_BLACK      = 0,
    COLOR_DARK_GRAY  = 1,
    COLOR_WHITE      = 2,

    COLOR_RED        = 3,
    COLOR_GREEN      = 4,
    COLOR_BLUE       = 5,

    COLOR_YELLOW     = 6,
    COLOR_CYAN       = 7,
    COLOR_MAGENTA    = 8,

    COLOR_GRAY       = 9
};

// 8bit index → RGB565
extern const uint16_t FRAMEBUFFER_PALETTE[16];

// 動作確認用テストパターン
void drawFramebufferTestPattern();
