#include "config.hpp"
#include "cube_test.hpp"
#include "graphics.hpp"
#include "math3d.hpp"
#include "rasterizer.hpp"


static bool projectVertex(
    const Vec3& p,
    ProjectedVertex& result)
{
    constexpr float NEAR_Z = 0.1f;
    constexpr float FOCAL_LENGTH = 50.0f;

    if (p.z <= NEAR_Z) {
        return false;
    }

    result.invZ =
        1.0f / p.z;

    // 画面右下付近にテスト表示
    constexpr float CENTER_X = 120.0f;
    constexpr float CENTER_Y = 88.0f;

    result.x =
        CENTER_X +
        p.x *
        result.invZ *
        FOCAL_LENGTH;

    result.y =
        CENTER_Y -
        p.y *
        result.invZ *
        FOCAL_LENGTH;

    return true;
}


void drawCube3dTest(
    Color8* framebuffer)
{
    // テスト領域
    drawRect(
        framebuffer,
        92,
        62,
        64,
        54,
        COLOR8_BLACK
    );

    clearDepthBuffer();

    // カメラ座標系に直接置いた立方体
    //
    // 手前 z=2
    // 奥   z=3
    static const Vec3 vertices[8] =
    {
        {-0.6f, -0.6f, 2.0f},
        { 0.6f, -0.6f, 2.0f},
        { 0.6f,  0.6f, 2.0f},
        {-0.6f,  0.6f, 2.0f},

        {-0.6f, -0.6f, 3.0f},
        { 0.6f, -0.6f, 3.0f},
        { 0.6f,  0.6f, 3.0f},
        {-0.6f,  0.6f, 3.0f}
    };

    ProjectedVertex projected[8];

    for (int i = 0; i < 8; ++i) {

        if (!projectVertex(
                vertices[i],
                projected[i])) {

            return;
        }
    }

    RasterStats stats{};

    // 奥面
    drawTriangleDepth(
        framebuffer,
        projected[4],
        projected[5],
        projected[6],
        COLOR8_BLUE,
        stats
    );

    drawTriangleDepth(
        framebuffer,
        projected[4],
        projected[6],
        projected[7],
        COLOR8_BLUE,
        stats
    );

    // 左面
    drawTriangleDepth(
        framebuffer,
        projected[0],
        projected[4],
        projected[7],
        COLOR8_RED,
        stats
    );

    drawTriangleDepth(
        framebuffer,
        projected[0],
        projected[7],
        projected[3],
        COLOR8_RED,
        stats
    );

    // 右面
    drawTriangleDepth(
        framebuffer,
        projected[1],
        projected[2],
        projected[6],
        COLOR8_CYAN,
        stats
    );

    drawTriangleDepth(
        framebuffer,
        projected[1],
        projected[6],
        projected[5],
        COLOR8_CYAN,
        stats
    );

    // 下面
    drawTriangleDepth(
        framebuffer,
        projected[0],
        projected[1],
        projected[5],
        COLOR8_YELLOW,
        stats
    );

    drawTriangleDepth(
        framebuffer,
        projected[0],
        projected[5],
        projected[4],
        COLOR8_YELLOW,
        stats
    );

    // 上面
    drawTriangleDepth(
        framebuffer,
        projected[3],
        projected[7],
        projected[6],
        COLOR8_MAGENTA,
        stats
    );

    drawTriangleDepth(
        framebuffer,
        projected[3],
        projected[6],
        projected[2],
        COLOR8_MAGENTA,
        stats
    );

    // 手前面を最後ではなくてもZ-bufferで
    // 正しく前に出せるが、見やすいよう緑にする
    drawTriangleDepth(
        framebuffer,
        projected[0],
        projected[3],
        projected[2],
        COLOR8_GREEN,
        stats
    );

    drawTriangleDepth(
        framebuffer,
        projected[0],
        projected[2],
        projected[1],
        COLOR8_GREEN,
        stats
    );
}