#include "framebuffer.hpp"
#include "graphics.hpp"
#include "rasterizer.hpp"


Color8 framebuffer[
    GAME_WIDTH * GAME_HEIGHT
];

void drawFramebufferTestPattern()
{
    clearScreen(
        framebuffer,
        COLOR8_BLACK
    );

    static const Color8 barColors[8] =
    {
        COLOR8_RED,
        COLOR8_GREEN,
        COLOR8_BLUE,
        COLOR8_YELLOW,
        COLOR8_CYAN,
        COLOR8_MAGENTA,
        COLOR8_WHITE,
        COLOR8_DARK_GRAY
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
        COLOR8_WHITE
    );

    drawLine(
        framebuffer,
        0,
        GAME_HEIGHT - 1,
        GAME_WIDTH - 1,
        GAME_HEIGHT - 1,
        COLOR8_WHITE
    );

    drawLine(
        framebuffer,
        0,
        0,
        0,
        GAME_HEIGHT - 1,
        COLOR8_WHITE
    );

    drawLine(
        framebuffer,
        GAME_WIDTH - 1,
        0,
        GAME_WIDTH - 1,
        GAME_HEIGHT - 1,
        COLOR8_WHITE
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
        COLOR8_BLACK
    );

    drawLine(
        framebuffer,
        centerX,
        0,
        centerX,
        GAME_HEIGHT - 1,
        COLOR8_BLACK
    );

    // 文字描画確認用の黒背景
    drawRect(
        framebuffer,
        4,
        4,
        75,
        11,
        COLOR8_BLACK
    );

    drawText(
        framebuffer,
        7,
        6,
        "GR-SAKURA",
        COLOR8_WHITE
    );

    // 塗りつぶし三角形
    drawTriangle(
        framebuffer,
        125,
        8,
        153,
        8,
        139,
        32,
        COLOR8_YELLOW
    );

    drawRect(
        framebuffer,
        4,
        GAME_HEIGHT - 15,
        58,
        11,
        COLOR8_BLACK
    );

    drawText(
        framebuffer,
        7,
        GAME_HEIGHT - 13,
        "160X120",
        COLOR8_WHITE
    );

    // Z-buffer確認用
    drawRect(
        framebuffer,
        92,
        68,
        64,
        46,
        COLOR8_BLACK
    );

    clearDepthBuffer();

    RasterStats rasterStats{};

    // 手前の三角形
    ProjectedVertex near0{
        100.0f,
        80.0f,
        0.50f
    };

    ProjectedVertex near1{
        140.0f,
        80.0f,
        0.50f
    };

    ProjectedVertex near2{
        120.0f,
        112.0f,
        0.50f
    };

    // 奥の三角形
    ProjectedVertex far0{
        112.0f,
        72.0f,
        0.20f
    };

    ProjectedVertex far1{
        152.0f,
        104.0f,
        0.20f
    };

    ProjectedVertex far2{
        96.0f,
        104.0f,
        0.20f
    };

    // わざと手前を先に描く
    drawTriangleDepth(
        framebuffer,
        near0,
        near1,
        near2,
        COLOR8_GREEN,
        rasterStats
    );

    // 奥を後から描いても、重なった部分は
    // Z-bufferによって手前の緑が残るはず
    drawTriangleDepth(
        framebuffer,
        far0,
        far1,
        far2,
        COLOR8_MAGENTA,
        rasterStats
    );
}
