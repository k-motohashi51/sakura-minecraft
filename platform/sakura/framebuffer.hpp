#pragma once

#include <stdint.h>

#include "config.hpp"
#include "../../include/color8.hpp"


// 160 x 120 x 1byte = 19,200 bytes
extern Color8 framebuffer[
    GAME_WIDTH * GAME_HEIGHT
];

extern Color8 framebufferBack[
    GAME_WIDTH * GAME_HEIGHT
];

// 動作確認用テストパターン
void drawFramebufferTestPattern();
