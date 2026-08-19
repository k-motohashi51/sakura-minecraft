// graphics.hpp

#pragma once

#include <cstdint>

void clearScreen(uint32_t* framebuffer, uint32_t color);

void drawPixel(
    uint32_t* framebuffer,
    int x,
    int y,
    uint32_t color
);

void drawRect(
    uint32_t* framebuffer,
    int x,
    int y,
    int width,
    int height,
    uint32_t color
);

void drawLine(
    uint32_t* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    uint32_t color
);