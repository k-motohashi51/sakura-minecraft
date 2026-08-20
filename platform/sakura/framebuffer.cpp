#include "framebuffer.hpp"
#include "graphics.hpp"

uint8_t framebuffer[
    GAME_WIDTH * GAME_HEIGHT
];

const uint16_t FRAMEBUFFER_PALETTE[16] =
{
    0x0000, // Black
    0x4208, // Dark gray
    0xFFFF, // White

    0xF800, // Red
    0x07E0, // Green
    0x001F, // Blue

    0xFFE0, // Yellow
    0x07FF, // Cyan
    0xF81F, // Magenta

    0x7BEF, // Gray

    0x0000,
    0x0000,
    0x0000,
    0x0000,
    0x0000,
    0x0000
};

void drawFramebufferTestPattern()
{
    clearScreen(
        framebuffer,
        COLOR_BLACK
    );

    static const uint8_t barColors[8] =
    {
        COLOR_RED,
        COLOR_GREEN,
        COLOR_BLUE,
        COLOR_YELLOW,
        COLOR_CYAN,
        COLOR_MAGENTA,
        COLOR_WHITE,
        COLOR_DARK_GRAY
    };

    constexpr int BAR_COUNT = 8;
    constexpr int BAR_WIDTH =
        GAME_WIDTH / BAR_COUNT;

    for (int i = 0; i < BAR_COUNT; ++i) {

        drawRect(
            framebuffer,
            i * BAR_WIDTH,
            0,
            BAR_WIDTH,
            GAME_HEIGHT,
            barColors[i]
        );
    }

    // 白い外枠
    drawLine(
        framebuffer,
        0,
        0,
        GAME_WIDTH - 1,
        0,
        COLOR_WHITE
    );

    drawLine(
        framebuffer,
        0,
        GAME_HEIGHT - 1,
        GAME_WIDTH - 1,
        GAME_HEIGHT - 1,
        COLOR_WHITE
    );

    drawLine(
        framebuffer,
        0,
        0,
        0,
        GAME_HEIGHT - 1,
        COLOR_WHITE
    );

    drawLine(
        framebuffer,
        GAME_WIDTH - 1,
        0,
        GAME_WIDTH - 1,
        GAME_HEIGHT - 1,
        COLOR_WHITE
    );

    // 中央の黒い十字
    int centerX = GAME_WIDTH / 2;
    int centerY = GAME_HEIGHT / 2;

    drawLine(
        framebuffer,
        0,
        centerY,
        GAME_WIDTH - 1,
        centerY,
        COLOR_BLACK
    );

    drawLine(
        framebuffer,
        centerX,
        0,
        centerX,
        GAME_HEIGHT - 1,
        COLOR_BLACK
    );
}