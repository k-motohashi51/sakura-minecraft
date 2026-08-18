// graphics.cpp

#include "graphics.hpp"
#include "config.hpp"

void clearScreen(uint32_t* framebuffer, uint32_t color)
{
    for (int i = 0; i < GAME_WIDTH * GAME_HEIGHT; ++i) {
        framebuffer[i] = color;
    }
}

void drawPixel(
    uint32_t* framebuffer,
    int x,
    int y,
    uint32_t color)
{
    if (x < 0 || x >= GAME_WIDTH ||
        y < 0 || y >= GAME_HEIGHT) {
        return;
    }

    framebuffer[y * GAME_WIDTH + x] = color;
}

void drawRect(
    uint32_t* framebuffer,
    int x,
    int y,
    int width,
    int height,
    uint32_t color)
{
    for (int py = 0; py < height; ++py) {
        for (int px = 0; px < width; ++px) {
            drawPixel(
                framebuffer,
                x + px,
                y + py,
                color
            );
        }
    }
}