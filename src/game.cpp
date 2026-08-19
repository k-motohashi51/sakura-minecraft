// game.cpp

#include <algorithm>
#include <cmath>

#include "game.hpp"
#include "graphics.hpp"
#include "math3d.hpp"

static const Vec3 cubeVertices[8] =
{
    {-0.5f, -0.5f, -0.5f},
    { 0.5f, -0.5f, -0.5f},
    { 0.5f,  0.5f, -0.5f},
    {-0.5f,  0.5f, -0.5f},

    {-0.5f, -0.5f,  0.5f},
    { 0.5f, -0.5f,  0.5f},
    { 0.5f,  0.5f,  0.5f},
    {-0.5f,  0.5f,  0.5f}
};

struct CubeFace
{
    int vertices[4];

    // この面の外側にある隣接ブロックの方向
    int neighborX;
    int neighborY;
    int neighborZ;
};

static const CubeFace cubeFaces[6] =
{
    {{0, 3, 2, 1},  0,  0, -1}, // -Z
    {{4, 5, 6, 7},  0,  0,  1}, // +Z
    {{0, 4, 7, 3}, -1,  0,  0}, // -X
    {{1, 2, 6, 5},  1,  0,  0}, // +X
    {{0, 1, 5, 4},  0, -1,  0}, // -Y
    {{3, 7, 6, 2},  0,  1,  0}  // +Y
};

// Back-face culling（裏面除去）
static bool isBackFace(
    const Vec2& a,
    const Vec2& b,
    const Vec2& c)
{
    float cross =
        (b.x - a.x) * (c.y - a.y) -
        (b.y - a.y) * (c.x - a.x);

    return cross <= 0.0f;
}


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
    generateWorld(game.world);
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

    for (int y = 0; y < WORLD_Y; ++y) {
        for (int z = 0; z < WORLD_Z; ++z) {
            for (int x = 0; x < WORLD_X; ++x) {

                BlockType block =
                    getBlock(game.world, x, y, z);

                if (block == BlockType::Air) {
                    continue;
                }

                for (const CubeFace& face : cubeFaces) {

                    BlockType neighbor =
                        getBlock(
                            game.world,
                            x + face.neighborX,
                            y + face.neighborY,
                            z + face.neighborZ
                        );

                    // 隣もブロックなら、この面は見えない
                    if (neighbor != BlockType::Air) {
                        continue;
                    }

                    Vec2 projected[4];
                    bool visible = true;

                    for (int i = 0; i < 4; ++i) {

                        Vec3 p =
                            cubeVertices[
                                face.vertices[i]
                            ];

                        // ブロックの位置
                        p.x += static_cast<float>(x);
                        p.y += static_cast<float>(y);
                        p.z += static_cast<float>(z);

                        // カメラ位置
                        p.x -= game.cameraX;
                        p.y -= game.cameraY;
                        p.z -= game.cameraZ;

                        // カメラ回転
                        p = rotateY(p, -game.yaw);
                        p = rotateX(p, -game.pitch);

                        if (!project(p, projected[i])) {
                            visible = false;
                            break;
                        }
                    }

                    if (!visible) {
                        continue;
                    }

                    if (isBackFace(projected[0], projected[1], projected[2])) {
                        continue;
                    }

                    uint32_t color;

                    switch (block) {
                    case BlockType::Grass:
                        color = 0x40A040;
                        break;

                    case BlockType::Dirt:
                        color = 0x805020;
                        break;

                    case BlockType::Stone:
                        color = 0x808080;
                        break;

                    default:
                        color = 0xFFFFFF;
                        break;
                    }

                    // 四角形を2枚の三角形として塗る
                    drawTriangle(
                        framebuffer,
                        static_cast<int>(projected[0].x),
                        static_cast<int>(projected[0].y),

                        static_cast<int>(projected[1].x),
                        static_cast<int>(projected[1].y),

                        static_cast<int>(projected[2].x),
                        static_cast<int>(projected[2].y),

                        color
                    );

                    drawTriangle(
                        framebuffer,
                        static_cast<int>(projected[0].x),
                        static_cast<int>(projected[0].y),

                        static_cast<int>(projected[2].x),
                        static_cast<int>(projected[2].y),

                        static_cast<int>(projected[3].x),
                        static_cast<int>(projected[3].y),

                        color
                    );
                }
            }
        }
    }
}