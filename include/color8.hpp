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

// RGB332 → RGB565
constexpr uint16_t color8ToRgb565(Color8 color)
{
    uint16_t r3 =
        static_cast<uint16_t>(
            (color >> 5) & 0x07
        );

    uint16_t g3 =
        static_cast<uint16_t>(
            (color >> 2) & 0x07
        );

    uint16_t b2 =
        static_cast<uint16_t>(
            color & 0x03
        );

    // bit replication
    uint16_t r5 =
        (r3 << 2) |
        (r3 >> 1);

    uint16_t g6 =
        (g3 << 3) |
        g3;

    uint16_t b5 =
        (b2 << 3) |
        (b2 << 1) |
        (b2 >> 1);

    return static_cast<uint16_t>(
        (r5 << 11) |
        (g6 << 5) |
        b5
    );
}

constexpr Color8 COLOR8_BACKGROUND =
    rgb332(0x20, 0x20, 0x20);

constexpr Color8 COLOR8_WHITE =
    rgb332(0xFF, 0xFF, 0xFF);

constexpr Color8 COLOR8_YELLOW =
    rgb332(0xFF, 0xFF, 0x00);

constexpr Color8 COLOR8_BLACK =
    rgb332(0x00, 0x00, 0x00);

constexpr Color8 COLOR8_DARK_GRAY =
    rgb332(0x40, 0x40, 0x40);

constexpr Color8 COLOR8_RED =
    rgb332(0xFF, 0x00, 0x00);

constexpr Color8 COLOR8_GREEN =
    rgb332(0x00, 0xFF, 0x00);

constexpr Color8 COLOR8_BLUE =
    rgb332(0x00, 0x00, 0xFF);

constexpr Color8 COLOR8_CYAN =
    rgb332(0x00, 0xFF, 0xFF);

constexpr Color8 COLOR8_MAGENTA =
    rgb332(0xFF, 0x00, 0xFF);

constexpr Color8 COLOR8_GRAY =
    rgb332(0x80, 0x80, 0x80);