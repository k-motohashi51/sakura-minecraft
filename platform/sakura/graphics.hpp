#pragma once

#include "../../include/color8.hpp"

void clearScreen(
    Color8* framebuffer,
    Color8 color
);

void drawPixel(
    Color8* framebuffer,
    int x,
    int y,
    Color8 color
);

void drawRect(
    Color8* framebuffer,
    int x,
    int y,
    int width,
    int height,
    Color8 color
);

void drawLine(
    Color8* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    Color8 color
);

void drawTriangle(
    Color8* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    int x2,
    int y2,
    Color8 color
);

void drawChar(
    Color8* framebuffer,
    int x,
    int y,
    char c,
    Color8 color
);

void drawText(
    Color8* framebuffer,
    int x,
    int y,
    const char* text,
    Color8 color
);
