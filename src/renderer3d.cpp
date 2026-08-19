#include <cmath>

#include "config.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"

static uint16_t depthBuffer[GAME_WIDTH * GAME_HEIGHT];

static void clearDepthBuffer()
{
    for (int i = 0; i < GAME_WIDTH * GAME_HEIGHT; ++i) {
        depthBuffer[i] = 0;
    }
}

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

struct ProjectedVertex
{
    float x;
    float y;
    float invZ;
};


// Back-face culling（裏面除去）
static bool isBackFace(
    const ProjectedVertex& a,
    const ProjectedVertex& b,
    const ProjectedVertex& c)
{
    float cross =
        (b.x - a.x) * (c.y - a.y) -
        (b.y - a.y) * (c.x - a.x);

    return cross <= 0.0f;
}

// 透視投影
static bool project(
    const Vec3& p,
    ProjectedVertex& screen)
{
    constexpr float NEAR_Z = 0.1f;
    constexpr float focalLength = 80.0f;

    if (p.z <= NEAR_Z) {
        return false;
    }

    screen.invZ = 1.0f / p.z;

    screen.x =
        GAME_WIDTH * 0.5f +
        p.x * screen.invZ * focalLength;

    screen.y =
        GAME_HEIGHT * 0.5f -
        p.y * screen.invZ * focalLength;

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

void renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    uint32_t* framebuffer)
{
    clearDepthBuffer();

    for (int y = 0; y < WORLD_Y; ++y) {
        for (int z = 0; z < WORLD_Z; ++z) {
            for (int x = 0; x < WORLD_X; ++x) {

                BlockType block =
                    getBlock(world, x, y, z);

                if (block == BlockType::Air) {
                    continue;
                }

                for (const CubeFace& face : cubeFaces) {

                    BlockType neighbor =
                        getBlock(
                            world,
                            x + face.neighborX,
                            y + face.neighborY,
                            z + face.neighborZ
                        );

                    // 隣もブロックなら、この面は見えない
                    if (neighbor != BlockType::Air) {
                        continue;
                    }

                    ProjectedVertex projected[4];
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
                        p.x -= camera.position.x;
                        p.y -= camera.position.y;
                        p.z -= camera.position.z;

                        // カメラ回転
                        p = rotateY(p, -camera.yaw);
                        p = rotateX(p, -camera.pitch);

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