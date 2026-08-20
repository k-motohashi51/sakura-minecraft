#pragma once

#include <stdint.h>

#include "config.hpp"

// 160 x 120 x 1byte = 19,200 bytes
extern uint8_t framebuffer[
    GAME_WIDTH * GAME_HEIGHT
];

// 8bit index → RGB565
extern const uint16_t FRAMEBUFFER_PALETTE[16];

// 動作確認用テストパターン
void drawFramebufferTestPattern();