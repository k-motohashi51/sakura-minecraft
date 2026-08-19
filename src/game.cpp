// game.cpp

#include <algorithm>
#include <cmath>

#include "game.hpp"
#include "graphics.hpp"
#include "math3d.hpp"

static const Vec3 cubeVertices[8] =
{
    {-1, -1, -1},
    { 1, -1, -1},
    { 1,  1, -1},
    {-1,  1, -1},

    {-1, -1,  1},
    { 1, -1,  1},
    { 1,  1,  1},
    {-1,  1,  1}
};

static const int cubeEdges[12][2] =
{
    {0,1}, {1,2}, {2,3}, {3,0},
    {4,5}, {5,6}, {6,7}, {7,4},
    {0,4}, {1,5}, {2,6}, {3,7}
};

static const Vec3 cubePositions[] =
{
    { 0.0f,  0.0f,  0.0f},
    { 3.0f,  0.0f,  2.0f},
    {-3.0f,  0.0f,  3.0f},
    { 2.0f,  0.0f,  6.0f},
    {-2.0f,  1.0f,  8.0f},
};

// 透視投影
static bool project(
    const Vec3& p,
    Vec2& screen)
{
    if (p.z <= 0.1f) {
        return false;
    }

    constexpr float focalLength = 80.0f;

    screen.x =
        GAME_WIDTH * 0.5f +
        p.x / p.z * focalLength;

    screen.y =
        GAME_HEIGHT * 0.5f -
        p.y / p.z * focalLength;

    return true;
}

// 回転関数
static Vec3 rotateY(
    Vec3 p,
    float angle)
{
    float c = std::cos(angle);
    float s = std::sin(angle);

    return {
        p.x * c + p.z * s,
        p.y,
       -p.x * s + p.z * c
    };
}

static Vec3 rotateX(
    Vec3 p,
    float angle)
{
    float c = std::cos(angle);
    float s = std::sin(angle);

    return {
        p.x,
        p.y * c - p.z * s,
        p.y * s + p.z * c
    };
}

void gameInit(GameState& game)
{
    // keine
}

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    constexpr float LOOK_SPEED = 2.0f;
    constexpr float MOVE_SPEED = 3.0f;
    constexpr float MAX_PITCH = 1.3f;

    // 右スティック：視点
    game.yaw +=
        input.lookX *
        LOOK_SPEED *
        deltaTime;

    // input.lookY は上に倒すとプラスなので、
    // pitch は逆方向に更新する
    game.pitch -=
        input.lookY *
        LOOK_SPEED *
        deltaTime;

    game.pitch = std::clamp(
        game.pitch,
        -MAX_PITCH,
        MAX_PITCH
    );

    // カメラが向いている前方向
    float forwardX = std::sin(game.yaw);
    float forwardZ = std::cos(game.yaw);

    // カメラから見た右方向
    float rightX = std::cos(game.yaw);
    float rightZ = -std::sin(game.yaw);

    // 左スティック：前後左右移動
    game.cameraX +=
        (
            forwardX * input.moveY +
            rightX   * input.moveX
        ) *
        MOVE_SPEED *
        deltaTime;

    game.cameraZ +=
        (
            forwardZ * input.moveY +
            rightZ   * input.moveX
        ) *
        MOVE_SPEED *
        deltaTime;
}

void gameRender(
    const GameState& game,
    uint32_t* framebuffer)
{
    clearScreen(
        framebuffer,
        0x202020
    );

    for (const Vec3& cubePosition : cubePositions) {

        Vec2 projected[8];
        bool visible[8];

        // 8頂点を画面へ投影
        for (int i = 0; i < 8; ++i) {
            Vec3 p = cubeVertices[i];

            // 立方体をワールド上の位置へ移動
            p.x += cubePosition.x;
            p.y += cubePosition.y;
            p.z += cubePosition.z;

            // ワールド座標 → カメラ相対座標
            p.x -= game.cameraX;
            p.y -= game.cameraY;
            p.z -= game.cameraZ;

            // カメラ回転
            p = rotateY(p, -game.yaw);
            p = rotateX(p, -game.pitch);

            visible[i] =
                project(
                    p,
                    projected[i]
                );
        }

        // 12本の辺を描画
        for (const auto& edge : cubeEdges) {

            int a = edge[0];
            int b = edge[1];

            if (!visible[a] || !visible[b]) {
                continue;
            }

            drawLine(
                framebuffer,

                static_cast<int>(projected[a].x),
                static_cast<int>(projected[a].y),

                static_cast<int>(projected[b].x),
                static_cast<int>(projected[b].y),

                0xFFFFFF
            );
        }
    }
}