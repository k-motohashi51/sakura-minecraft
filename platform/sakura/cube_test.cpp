#include "config.hpp"
#include "cube_test.hpp"
#include "graphics.hpp"
#include "math3d.hpp"
#include "rasterizer.hpp"

static Vec3 rotateY(
    const Vec3& p,
    float c,
    float s)
{
    Vec3 result;

    result.x =
        p.x * c +
        p.z * s;

    result.y =
        p.y;

    result.z =
       -p.x * s +
        p.z * c;

    return result;
}

static Vec3 rotateX(
    const Vec3& p,
    float c,
    float s)
{
    Vec3 result;

    result.x =
        p.x;

    result.y =
        p.y * c -
        p.z * s;

    result.z =
        p.y * s +
        p.z * c;

    return result;
}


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
        {-0.6f, -0.6f, -0.6f},
        { 0.6f, -0.6f, -0.6f},
        { 0.6f,  0.6f, -0.6f},
        {-0.6f,  0.6f, -0.6f},

        {-0.6f, -0.6f,  0.6f},
        { 0.6f, -0.6f,  0.6f},
        { 0.6f,  0.6f,  0.6f},
        {-0.6f,  0.6f,  0.6f}
    };

    ProjectedVertex projected[8];

    // Y軸30度
    constexpr float YAW_COS = 0.8660254f;
    constexpr float YAW_SIN = 0.5000000f;

    // X軸20度
    constexpr float PITCH_COS = 0.9396926f;
    constexpr float PITCH_SIN = 0.3420201f;

    for (int i = 0; i < 8; ++i) {

        Vec3 p = vertices[i];

        p = rotateY(
            p,
            YAW_COS,
            YAW_SIN
        );

        p = rotateX(
            p,
            PITCH_COS,
            PITCH_SIN
        );

        // カメラの前へ移動
        p.z += 3.0f;

        if (!projectVertex(
                p,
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