#include <stdint.h>

#include "memory_stats.hpp"
#include "framebuffer.hpp"
#include "lcd.hpp"


extern "C"
{
    extern char linkerDataStart
        asm("_data")
        __attribute__((weak));

    extern char linkerStaticEnd
        asm("_end")
        __attribute__((weak));

    extern char linkerUserStackTop
        asm("_ustack")
        __attribute__((weak));
}


MemoryStats getMemoryStats()
{
    MemoryStats stats{};

    const uintptr_t dataStart =
        reinterpret_cast<uintptr_t>(&linkerDataStart);

    const uintptr_t staticEnd =
        reinterpret_cast<uintptr_t>(&linkerStaticEnd);

    const uintptr_t userStackTop =
        reinterpret_cast<uintptr_t>(&linkerUserStackTop);

    stats.ramTotalBytes =
        128UL * 1024UL;

    if (
        dataStart != 0 &&
        staticEnd != 0 &&
        userStackTop != 0 &&
        dataStart < staticEnd &&
        staticEnd < userStackTop &&
        userStackTop <= stats.ramTotalBytes
    ) {
        stats.linkerLayoutAvailable =
            true;

        stats.staticBytes =
            static_cast<uint32_t>(
                staticEnd - dataStart
            );

        stats.gapBytes =
            static_cast<uint32_t>(
                userStackTop - staticEnd
            );
    }

    stats.framebufferBytes =
        static_cast<uint32_t>(
            sizeof(framebuffer) + sizeof(framebufferBack)
        );

    stats.lcdDmaBytes =
        static_cast<uint32_t>(lcdGetDmaBufferBytes());

    return stats;
}
