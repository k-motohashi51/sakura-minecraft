#include "config.hpp"
#include "graphics.hpp"

static int absInt(int value)
{
    return value < 0
        ? -value
        : value;
}

void clearScreen(
    uint8_t* framebuffer,
    uint8_t color)
{
    for (int i = 0;
         i < GAME_WIDTH * GAME_HEIGHT;
         ++i) {

        framebuffer[i] = color;
    }
}

void drawPixel(
    uint8_t* framebuffer,
    int x,
    int y,
    uint8_t color)
{
    if (x < 0 || x >= GAME_WIDTH ||
        y < 0 || y >= GAME_HEIGHT) {

        return;
    }

    framebuffer[
        y * GAME_WIDTH + x
    ] = color;
}

void drawRect(
    uint8_t* framebuffer,
    int x,
    int y,
    int width,
    int height,
    uint8_t color)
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

void drawLine(
    uint8_t* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    uint8_t color)
{
    int dx = absInt(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;

    int dy = -absInt(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;

    int error = dx + dy;

    while (true) {

        drawPixel(
            framebuffer,
            x0,
            y0,
            color
        );

        if (x0 == x1 &&
            y0 == y1) {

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

static int min3(
    int a,
    int b,
    int c)
{
    int result = a;

    if (b < result) {
        result = b;
    }

    if (c < result) {
        result = c;
    }

    return result;
}

static int max3(
    int a,
    int b,
    int c)
{
    int result = a;

    if (b > result) {
        result = b;
    }

    if (c > result) {
        result = c;
    }

    return result;
}

static int edgeFunction(
    int ax,
    int ay,
    int bx,
    int by,
    int px,
    int py)
{
    return
        (px - ax) * (by - ay) -
        (py - ay) * (bx - ax);
}

void drawTriangle(
    uint8_t* framebuffer,
    int x0,
    int y0,
    int x1,
    int y1,
    int x2,
    int y2,
    uint8_t color)
{
    int minX = min3(x0, x1, x2);
    int maxX = max3(x0, x1, x2);

    int minY = min3(y0, y1, y2);
    int maxY = max3(y0, y1, y2);

    // 画面内にクリップ
    if (minX < 0) {
        minX = 0;
    }

    if (maxX >= GAME_WIDTH) {
        maxX = GAME_WIDTH - 1;
    }

    if (minY < 0) {
        minY = 0;
    }

    if (maxY >= GAME_HEIGHT) {
        maxY = GAME_HEIGHT - 1;
    }

    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {

            int w0 =
                edgeFunction(
                    x1,
                    y1,
                    x2,
                    y2,
                    x,
                    y
                );

            int w1 =
                edgeFunction(
                    x2,
                    y2,
                    x0,
                    y0,
                    x,
                    y
                );

            int w2 =
                edgeFunction(
                    x0,
                    y0,
                    x1,
                    y1,
                    x,
                    y
                );

            bool allPositive =
                w0 >= 0 &&
                w1 >= 0 &&
                w2 >= 0;

            bool allNegative =
                w0 <= 0 &&
                w1 <= 0 &&
                w2 <= 0;

            if (allPositive ||
                allNegative) {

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

static const uint8_t* getGlyph(char c)
{
    // 各行の下位5bitを使用

    static const uint8_t SPACE[7] =
    {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00
    };

    static const uint8_t COLON[7] =
    {
        0x00, 0x04, 0x04, 0x00,
        0x04, 0x04, 0x00
    };

    static const uint8_t DOT[7] =
    {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x06, 0x06
    };

    static const uint8_t MINUS[7] =
    {
        0x00, 0x00, 0x00, 0x1F,
        0x00, 0x00, 0x00
    };

    static const uint8_t DIGITS[10][7] =
    {
        {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, // 0
        {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, // 1
        {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, // 2
        {0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}, // 3
        {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, // 4
        {0x1F,0x10,0x10,0x1E,0x01,0x01,0x1E}, // 5
        {0x0E,0x10,0x10,0x1E,0x11,0x11,0x0E}, // 6
        {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, // 7
        {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, // 8
        {0x0E,0x11,0x11,0x0F,0x01,0x01,0x0E}  // 9
    };

    static const uint8_t LETTERS[26][7] =
    {
        {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, // A
        {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, // B
        {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, // C
        {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, // D
        {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, // E
        {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, // F
        {0x0E,0x11,0x10,0x17,0x11,0x11,0x0E}, // G
        {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, // H
        {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, // I
        {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, // J
        {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, // K
        {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, // L
        {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, // M
        {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, // N
        {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, // O
        {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, // P
        {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, // Q
        {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, // R
        {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, // S
        {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, // T
        {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, // U
        {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, // V
        {0x11,0x11,0x11,0x15,0x15,0x15,0x0A}, // W
        {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, // X
        {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, // Y
        {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}  // Z
    };

    if (c >= '0' &&
        c <= '9') {

        return DIGITS[
            c - '0'
        ];
    }

    if (c >= 'A' &&
        c <= 'Z') {

        return LETTERS[
            c - 'A'
        ];
    }

    switch (c) {

    case ':':
        return COLON;

    case '.':
        return DOT;

    case '-':
        return MINUS;

    case ' ':
    default:
        return SPACE;
    }
}

void drawChar(
    uint8_t* framebuffer,
    int x,
    int y,
    char c,
    uint8_t color)
{
    const uint8_t* glyph =
        getGlyph(c);

    for (int row = 0;
         row < 7;
         ++row) {

        for (int col = 0;
             col < 5;
             ++col) {

            uint8_t mask =
                static_cast<uint8_t>(
                    1u << (4 - col)
                );

            if (glyph[row] & mask) {

                drawPixel(
                    framebuffer,
                    x + col,
                    y + row,
                    color
                );
            }
        }
    }
}

void drawText(
    uint8_t* framebuffer,
    int x,
    int y,
    const char* text,
    uint8_t color)
{
    while (*text != '\0') {

        drawChar(
            framebuffer,
            x,
            y,
            *text,
            color
        );

        // 5px文字 + 1px空白
        x += 6;

        ++text;
    }
}
