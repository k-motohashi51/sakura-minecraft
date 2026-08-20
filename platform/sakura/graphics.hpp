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

void drawTriangle(
    uint8_t* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    int x2,
    int y2,
    uint8_t color
);

void drawChar(
    uint8_t* framebuffer,
    int x,
    int y,
    char c,
    uint8_t color
);

void drawText(
    uint8_t* framebuffer,
    int x,
    int y,
    const char* text,
    uint8_t color
);
