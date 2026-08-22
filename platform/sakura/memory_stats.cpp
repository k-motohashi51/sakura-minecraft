#include <Arduino.h>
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


static constexpr uint32_t STACK_PROBE_PATTERN =
    0xA55AA55AUL;

static constexpr uint32_t STACK_PROBE_WINDOW_BYTES =
    8UL * 1024UL;

static constexpr uint32_t STACK_PROBE_HEAP_GUARD_BYTES =
    512UL;

static uintptr_t stackProbeLow = 0;
static uintptr_t stackProbeHigh = 0;
static bool stackProbeInitialized = false;
static bool stackProbeInvalidated = false;


static inline uintptr_t readCurrentStackPointer()
{
    uintptr_t value;

    __asm__ volatile(
        "mov r0,%0"
        : "=r"(value)
    );

    return value;
}


static uintptr_t readCurrentHeapBreak()
{
    if (linkerProgramBreak == nullptr) {
        return 0;
    }

    void* currentBreak =
        linkerProgramBreak(0);

    const uintptr_t value =
        reinterpret_cast<uintptr_t>(currentBreak);

    const uintptr_t invalidAddress =
        ~static_cast<uintptr_t>(0);

    if (
        value == 0 ||
        value == invalidAddress
    ) {
        return 0;
    }

    return value;
}


void memoryStatsInitStackHighWater()
{
    const uintptr_t stackTop =
        reinterpret_cast<uintptr_t>(
            &linkerInterruptStackTop
        );

    const uintptr_t heapBreak =
        readCurrentHeapBreak();

    if (
        stackTop == 0 ||
        heapBreak == 0 ||
        stackTop <= STACK_PROBE_WINDOW_BYTES
    ) {
        return;
    }

    const bool interruptsWereDisabled =
        isNoInterrupts();

    noInterrupts();

    const uintptr_t currentSp =
        readCurrentStackPointer();

    const uintptr_t probeLow =
        stackTop - STACK_PROBE_WINDOW_BYTES;

    const uintptr_t probeHigh =
        currentSp & ~static_cast<uintptr_t>(3);

    if (
        probeLow <=
            heapBreak + STACK_PROBE_HEAP_GUARD_BYTES ||
        probeLow >= probeHigh
    ) {
        if (!interruptsWereDisabled) {
            interrupts();
        }

        return;
    }

    for (
        uintptr_t address = probeLow;
        address < probeHigh;
        address += sizeof(uint32_t)
    ) {
        volatile uint32_t* target =
            reinterpret_cast<volatile uint32_t*>(address);

        *target = STACK_PROBE_PATTERN;
    }

    stackProbeLow = probeLow;
    stackProbeHigh = probeHigh;
    stackProbeInitialized = true;
    stackProbeInvalidated = false;

    if (!interruptsWereDisabled) {
        interrupts();
    }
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

    const uintptr_t heapBreak =
        readCurrentHeapBreak();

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

        if (
            stackProbeInitialized &&
            !stackProbeInvalidated
        ) {
            if (
                heapBreak == 0 ||
                heapBreak >= stackProbeLow
            ) {
                stackProbeInvalidated = true;
            } else {
                uintptr_t firstChanged =
                    stackProbeHigh;

                for (
                    uintptr_t address = stackProbeLow;
                    address < stackProbeHigh;
                    address += sizeof(uint32_t)
                ) {
                    const volatile uint32_t* source =
                        reinterpret_cast<
                            const volatile uint32_t*
                        >(address);

                    if (*source != STACK_PROBE_PATTERN) {
                        firstChanged = address;
                        break;
                    }
                }

                stats.stackHighWaterAvailable = true;
                stats.stackMaxBytes =
                    static_cast<uint32_t>(
                        stackTop - firstChanged
                    );

                if (firstChanged == stackProbeLow) {
                    stats.stackHighWaterSaturated = true;
                }
            }
        }

        if (
            heapBreak != 0 &&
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
