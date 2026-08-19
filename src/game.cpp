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

static bool isPixelSolid(const World& world, int pixelX, int pixelY);
static bool collidesWithWorld(const World& world, float x, float y);

void gameInit(GameState& game)
{
    //generateWorld(game.world);
}

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    constexpr float LOOK_SPEED = 2.0f;

    game.yaw +=
        input.lookX *
        LOOK_SPEED *
        deltaTime;

    game.pitch +=
        input.lookY *
        LOOK_SPEED *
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

    Vec2 projected[8];
    bool visible[8];

    for (int i = 0; i < 8; ++i) {
        Vec3 p = cubeVertices[i];

        // 最初はカメラの4前方に置く
        p.z += 4.0f;

        visible[i] =
            project(
                p,
                projected[i]
            );
    }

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

static bool isPixelSolid(
    const World& world,
    int pixelX,
    int pixelY)
{
    int blockX = pixelX / BLOCK_SIZE;
    int blockY = pixelY / BLOCK_SIZE;

    BlockType block =
        getBlock(world, blockX, blockY);

    return isSolid(block);
}

static bool collidesWithWorld(
    const World& world,
    float x,
    float y)
{
    int left   = static_cast<int>(x);
    int right  = static_cast<int>(x) + PLAYER_SIZE - 1;
    int top    = static_cast<int>(y);
    int bottom = static_cast<int>(y) + PLAYER_SIZE - 1;

    return
        isPixelSolid(world, left,  top) ||
        isPixelSolid(world, right, top) ||
        isPixelSolid(world, left,  bottom) ||
        isPixelSolid(world, right, bottom);
}