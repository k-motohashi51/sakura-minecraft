#pragma once

#include "../../include/color8.hpp"

// LCD / SPI初期化
void lcdInit();

// RGB332 160x120 framebufferを
// RGB565へ変換しながら320x240へ2倍拡大
void lcdPresentFramebuffer2x(
    const Color8* framebuffer
);
