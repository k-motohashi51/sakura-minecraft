#pragma once

#include <stdint.h>


struct MemoryStats
{
    uint32_t ramTotalBytes = 0;

    bool linkerLayoutAvailable = false;

    // _data ～ _end
    uint32_t staticBytes = 0;

    // _end ～ _ustack
    // heap + user stackが共有する余裕領域。
    // 現在の「free RAM」そのものではない。
    uint32_t gapBytes = 0;

    uint32_t framebufferBytes = 0;
    uint32_t lcdDmaBytes = 0;
};


MemoryStats getMemoryStats();
