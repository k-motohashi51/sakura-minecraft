// graphics.cpp

#include <algorithm>
#include <cstdlib>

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

#include <cstdlib>

// Bresenham系の線描画
void drawLine(
    uint32_t* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    uint32_t color)
{
    int dx = std::abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;

    int dy = -std::abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;

    int error = dx + dy;

    while (true) {
        drawPixel(
            framebuffer,
            x0,
            y0,
            color
        );

        if (x0 == x1 && y0 == y1) {
            break;
        }

        int e2 = error * 2;

        if (e2 >= dy) {
            error += dy;
            x0 += sx;
        }

        if (e2 <= dx) {
            error += dx;
            y0 += sy;
        }
    }
}

static int edgeFunction(
    int ax, int ay,
    int bx, int by,
    int px, int py)
{
    return
        (px - ax) * (by - ay) -
        (py - ay) * (bx - ax);
}

void drawTriangle(
    uint32_t* framebuffer,
    int x0, int y0,
    int x1, int y1,
    int x2, int y2,
    uint32_t color)
{
    int minX = std::min({x0, x1, x2});
    int maxX = std::max({x0, x1, x2});

    int minY = std::min({y0, y1, y2});
    int maxY = std::max({y0, y1, y2});

    // 画面外まで走査しない
    minX = std::max(minX, 0);
    maxX = std::min(maxX, GAME_WIDTH - 1);

    minY = std::max(minY, 0);
    maxY = std::min(maxY, GAME_HEIGHT - 1);

    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {

            int w0 = edgeFunction(
                x1, y1,
                x2, y2,
                x, y
            );

            int w1 = edgeFunction(
                x2, y2,
                x0, y0,
                x, y
            );

            int w2 = edgeFunction(
                x0, y0,
                x1, y1,
                x, y
            );

            // 時計回り・反時計回りの両方に対応
            bool allPositive =
                w0 >= 0 &&
                w1 >= 0 &&
                w2 >= 0;

            bool allNegative =
                w0 <= 0 &&
                w1 <= 0 &&
                w2 <= 0;

            if (allPositive || allNegative) {
                drawPixel(
                    framebuffer,
                    x,
                    y,
                    color
                );
            }
        }
    }
}