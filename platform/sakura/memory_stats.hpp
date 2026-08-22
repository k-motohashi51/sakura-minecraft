#pragma once

#include <stdint.h>


struct MemoryStats
{
    uint32_t ramTotalBytes = 0;

    bool linkerLayoutAvailable = false;

    // _data ～ _end
    uint32_t staticBytes = 0;

    // _end ～ _istack
    // runtime開始時にheap + stackが使える最大span。
    uint32_t dynamicSpanBytes = 0;

    // 現在のR0(SP)位置
    uint32_t stackPointerAddress = 0;

    // _istack ～ current SP
    uint32_t stackNowBytes = 0;

    // _end ～ current SP
    // heap位置をまだ考慮していないため「free RAM」ではない。
    uint32_t staticToSpBytes = 0;

    uint32_t framebufferBytes = 0;
    uint32_t lcdDmaBytes = 0;
};


MemoryStats getMemoryStats();
