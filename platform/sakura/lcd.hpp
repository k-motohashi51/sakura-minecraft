#pragma once

#include "../../include/color8.hpp"

enum class LcdUpdateMode
{
    Full,
    Interlaced
};

unsigned long lcdGetLastPresentUs();

unsigned long lcdGetDmaBufferBytes();

void lcdSetUpdateMode(
    LcdUpdateMode mode
);

LcdUpdateMode lcdGetUpdateMode();

// 進行中の非同期LCD転送がある場合は完了を待つ。
// timeout時はfalseを返し、以後は同期Full転送へfallbackする。
bool lcdWaitForPresentComplete();

// LCD / SPI初期化
void lcdInit();

// RGB332 160x120 framebufferを
// RGB565へ変換しながら320x240へ2倍拡大。
// Full / InterlacedともDMAC利用時は非同期で戻るため、
// framebufferを再利用する前に
// lcdWaitForPresentComplete()で完了を待つ。
void lcdPresentFramebuffer2x(
    const Color8* framebuffer
);
