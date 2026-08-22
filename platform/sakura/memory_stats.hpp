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

    // Stack high-water mark
    bool stackHighWaterAvailable = false;
    bool stackHighWaterSaturated = false;
    uint32_t stackMaxBytes = 0;

    bool heapBreakAvailable = false;

    // 現在のprogram break
    uint32_t heapBreakAddress = 0;

    // _end ～ current program break
    uint32_t heapExtentBytes = 0;

    // current program break ～ current SP
    uint32_t headroomNowBytes = 0;

    uint32_t framebufferBytes = 0;
    uint32_t lcdDmaBytes = 0;
};


void memoryStatsInitStackHighWater();

MemoryStats getMemoryStats();
