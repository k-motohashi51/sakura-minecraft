#pragma once

#include <stdint.h>

void clearScreen(
    uint8_t* framebuffer,
    uint8_t color
);

void drawPixel(
    uint8_t* framebuffer,
    int x,
    int y,
    uint8_t color
);

void drawRect(
    uint8_t* framebuffer,
    int x,
    int y,
    int width,
    int height,
    uint8_t color
);

void drawLine(
    uint8_t* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    uint8_t color
);