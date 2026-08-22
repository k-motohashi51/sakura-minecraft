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

    extern char linkerInterruptStackTop
        asm("_istack")
        __attribute__((weak));

    extern void* linkerProgramBreak(int increment)
        asm("_sbrk")
        __attribute__((weak));
}


static inline uintptr_t readCurrentStackPointer()
{
    uintptr_t value;

    __asm__ volatile(
        "mov r0,%0"
        : "=r"(value)
    );

    return value;
}


MemoryStats getMemoryStats()
{
    MemoryStats stats{};

    const uintptr_t dataStart =
        reinterpret_cast<uintptr_t>(&linkerDataStart);

    const uintptr_t staticEnd =
        reinterpret_cast<uintptr_t>(&linkerStaticEnd);

    const uintptr_t stackTop =
        reinterpret_cast<uintptr_t>(&linkerInterruptStackTop);

    const uintptr_t currentSp =
        readCurrentStackPointer();

    uintptr_t heapBreak = 0;

    if (linkerProgramBreak != nullptr) {
        void* currentBreak =
            linkerProgramBreak(0);

        heapBreak =
            reinterpret_cast<uintptr_t>(currentBreak);
    }

    stats.ramTotalBytes =
        128UL * 1024UL;

    if (
        dataStart != 0 &&
        staticEnd != 0 &&
        stackTop != 0 &&
        dataStart < staticEnd &&
        staticEnd < stackTop &&
        stackTop <= stats.ramTotalBytes
    ) {
        stats.linkerLayoutAvailable =
            true;

        stats.staticBytes =
            static_cast<uint32_t>(
                staticEnd - dataStart
            );

        stats.dynamicSpanBytes =
            static_cast<uint32_t>(
                stackTop - staticEnd
            );

        if (
            currentSp >= staticEnd &&
            currentSp <= stackTop
        ) {
            stats.stackPointerAddress =
                static_cast<uint32_t>(currentSp);

            stats.stackNowBytes =
                static_cast<uint32_t>(
                    stackTop - currentSp
                );

        }

        const uintptr_t invalidAddress =
            ~static_cast<uintptr_t>(0);

        if (
            heapBreak != 0 &&
            heapBreak != invalidAddress &&
            heapBreak >= staticEnd &&
            heapBreak <= currentSp
        ) {
            stats.heapBreakAvailable =
                true;

            stats.heapBreakAddress =
                static_cast<uint32_t>(heapBreak);

            stats.heapExtentBytes =
                static_cast<uint32_t>(
                    heapBreak - staticEnd
                );

            stats.headroomNowBytes =
                static_cast<uint32_t>(
                    currentSp - heapBreak
                );
        }
    }

    stats.framebufferBytes =
        static_cast<uint32_t>(
            sizeof(framebuffer) + sizeof(framebufferBack)
        );

    stats.lcdDmaBytes =
        static_cast<uint32_t>(lcdGetDmaBufferBytes());

    return stats;
}
