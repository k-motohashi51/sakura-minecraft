#pragma once

#include <cstdint>

using Color8 = uint8_t;

// RGB888 → RGB332
constexpr Color8 rgb332(
    uint8_t r,
    uint8_t g,
    uint8_t b)
{
    return static_cast<Color8>(
        (r & 0xE0u) |
        ((g & 0xE0u) >> 3) |
        (b >> 6)
    );
}

constexpr uint8_t expand3To8(uint8_t value)
{
    return static_cast<uint8_t>(
        (value << 5) |
        (value << 2) |
        (value >> 1)
    );
}

constexpr uint8_t expand2To8(uint8_t value)
{
    return static_cast<uint8_t>(
        (value << 6) |
        (value << 4) |
        (value << 2) |
        value
    );
}

// RGB332 → 0x00RRGGBB
constexpr uint32_t color8ToRgb888(Color8 color)
{
    uint8_t r =
        expand3To8(
            static_cast<uint8_t>(
                (color >> 5) & 0x07
            )
        );

    uint8_t g =
        expand3To8(
            static_cast<uint8_t>(
                (color >> 2) & 0x07
            )
        );

    uint8_t b =
        expand2To8(
            static_cast<uint8_t>(
                color & 0x03
            )
        );

    return
        (static_cast<uint32_t>(r) << 16) |
        (static_cast<uint32_t>(g) << 8) |
        static_cast<uint32_t>(b);
}

constexpr Color8 COLOR8_BACKGROUND =
    rgb332(0x20, 0x20, 0x20);

constexpr Color8 COLOR8_WHITE =
    rgb332(0xFF, 0xFF, 0xFF);

constexpr Color8 COLOR8_YELLOW =
    rgb332(0xFF, 0xFF, 0x00);