#pragma once

#include <stdint.h>

// LCD / SPI初期化
void lcdInit();

// 160x120 8bit framebufferを
// RGB565へ変換しながら320x240へ2倍拡大して表示
void lcdPresentFramebuffer2x(
    const uint8_t* framebuffer,
    const uint16_t* palette
);
