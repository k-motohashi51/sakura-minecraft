#include "framebuffer.hpp"

uint8_t framebuffer[
    GAME_WIDTH * GAME_HEIGHT
];

// RGB565 palette
const uint16_t FRAMEBUFFER_PALETTE[16] =
{
    0x0000, // 0: Black
    0x4208, // 1: Dark gray
    0xFFFF, // 2: White

    0xF800, // 3: Red
    0x07E0, // 4: Green
    0x001F, // 5: Blue

    0xFFE0, // 6: Yellow
    0x07FF, // 7: Cyan
    0xF81F, // 8: Magenta

    0x7BEF, // 9: Gray

    0x0000,
    0x0000,
    0x0000,
    0x0000,
    0x0000,
    0x0000
};

void drawFramebufferTestPattern()
{
    static const uint8_t barColors[8] =
    {
        3, // Red
        4, // Green
        5, // Blue
        6, // Yellow
        7, // Cyan
        8, // Magenta
        2, // White
        1  // Dark gray
    };

    // 8本の縦カラーバー
    for (int y = 0; y < GAME_HEIGHT; ++y) {
        for (int x = 0; x < GAME_WIDTH; ++x) {

            int bar =
                (x * 8) / GAME_WIDTH;

            framebuffer[
                y * GAME_WIDTH + x
            ] = barColors[bar];
        }
    }

    // 白い外枠
    for (int x = 0; x < GAME_WIDTH; ++x) {

        framebuffer[
            x
        ] = 2;

        framebuffer[
            (GAME_HEIGHT - 1) * GAME_WIDTH + x
        ] = 2;
    }

    for (int y = 0; y < GAME_HEIGHT; ++y) {

        framebuffer[
            y * GAME_WIDTH
        ] = 2;

        framebuffer[
            y * GAME_WIDTH +
            (GAME_WIDTH - 1)
        ] = 2;
    }

    // 中央に黒い十字
    int centerX = GAME_WIDTH / 2;
    int centerY = GAME_HEIGHT / 2;

    for (int x = 0; x < GAME_WIDTH; ++x) {
        framebuffer[
            centerY * GAME_WIDTH + x
        ] = 0;
    }

    for (int y = 0; y < GAME_HEIGHT; ++y) {
        framebuffer[
            y * GAME_WIDTH + centerX
        ] = 0;
    }
}