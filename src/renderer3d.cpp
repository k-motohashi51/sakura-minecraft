#include <algorithm>
#include <cmath>
#include <cstdint>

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

    uint8_t mask;
    uint8_t light;
};

static const CubeFace cubeFaces[6] =
{
    {{0, 3, 2, 1}, FACE_NEG_Z, 210},
    {{4, 5, 6, 7}, FACE_POS_Z, 170},

    {{0, 4, 7, 3}, FACE_NEG_X, 220},
    {{1, 2, 6, 5}, FACE_POS_X, 190},

    {{0, 1, 5, 4}, FACE_NEG_Y, 140},
    {{3, 7, 6, 2}, FACE_POS_Y, 255}
};

struct ProjectedVertex
{
    float x;
    float y;
    float invZ;
};

static float edgeFunction(
    float ax, float ay,
    float bx, float by,
    float px, float py)
{
    return
        (px - ax) * (by - ay) -
        (py - ay) * (bx - ax);
}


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

// 色を暗くする
static uint32_t shadeColor(
    uint32_t color,
    uint8_t light)
{
    uint32_t r = (color >> 16) & 0xFF;
    uint32_t g = (color >> 8)  & 0xFF;
    uint32_t b =  color        & 0xFF;

    r = (r * light) / 255;
    g = (g * light) / 255;
    b = (b * light) / 255;

    return
        (r << 16) |
        (g << 8)  |
        b;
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
    float c,
    float s)
{
    return {
        p.x * c + p.z * s,
        p.y,
       -p.x * s + p.z * c
    };
}

static Vec3 rotateX(
    Vec3 p,
    float c,
    float s)
{
    return {
        p.x,
        p.y * c - p.z * s,
        p.y * s + p.z * c
    };
}

static void drawTriangleDepth(
    uint32_t* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    uint32_t color,
    RenderStats& stats)
{
    int minX = static_cast<int>(
        std::floor(std::min({v0.x, v1.x, v2.x}))
    );

    int maxX = static_cast<int>(
        std::ceil(std::max({v0.x, v1.x, v2.x}))
    );

    int minY = static_cast<int>(
        std::floor(std::min({v0.y, v1.y, v2.y}))
    );

    int maxY = static_cast<int>(
        std::ceil(std::max({v0.y, v1.y, v2.y}))
    );

    minX = std::max(minX, 0);
    maxX = std::min(maxX, GAME_WIDTH - 1);

    minY = std::max(minY, 0);
    maxY = std::min(maxY, GAME_HEIGHT - 1);

    float area = edgeFunction(
        v0.x, v0.y,
        v1.x, v1.y,
        v2.x, v2.y
    );

    if (area == 0.0f) {
        return;
    }

    float invArea = 1.0f / area;

    float stepX0 = v2.y - v1.y;
    float stepX1 = v0.y - v2.y;
    float stepX2 = v1.y - v0.y;

    float stepY0 = v1.x - v2.x;
    float stepY1 = v2.x - v0.x;
    float stepY2 = v0.x - v1.x;

    // barycentric重みからinvZへ変換する係数
    float invZFactor0 = v0.invZ * invArea;
    float invZFactor1 = v1.invZ * invArea;
    float invZFactor2 = v2.invZ * invArea;

    // xを1pixel進めたときのinvZ増分
    float stepInvZX =
        stepX0 * invZFactor0 +
        stepX1 * invZFactor1 +
        stepX2 * invZFactor2;

    float stepInvZY =
        stepY0 * invZFactor0 +
        stepY1 * invZFactor1 +
        stepY2 * invZFactor2;

    float startPx = static_cast<float>(minX) + 0.5f;
    float startPy = static_cast<float>(minY) + 0.5f;

    float rowW0 = edgeFunction(v1.x, v1.y, v2.x, v2.y, startPx, startPy);
    float rowW1 = edgeFunction(v2.x, v2.y, v0.x, v0.y, startPx, startPy);
    float rowW2 = edgeFunction(v0.x, v0.y, v1.x, v1.y, startPx, startPy);

    float rowInvZ =
        rowW0 * invZFactor0 +
        rowW1 * invZFactor1 +
        rowW2 * invZFactor2;

    for (int y = minY; y <= maxY; ++y) {

        float w0 = rowW0;
        float w1 = rowW1;
        float w2 = rowW2;

        float invZ = rowInvZ;

        for (int x = minX; x <= maxX; ++x) {

            ++stats.pixelsTested;

            float currentW0 = w0;
            float currentW1 = w1;
            float currentW2 = w2;

            float currentInvZ = invZ;

            // 次pixel用の値を先に作る
            w0 += stepX0;
            w1 += stepX1;
            w2 += stepX2;

            invZ += stepInvZX;

            bool inside =
                (currentW0 >= 0.0f &&
                currentW1 >= 0.0f &&
                currentW2 >= 0.0f) ||
                (currentW0 <= 0.0f &&
                currentW1 <= 0.0f &&
                currentW2 <= 0.0f);

            if (!inside) {
                continue;
            }

            ++stats.pixelsInside;

            // uint16_tの深度値へ変換
            constexpr float DEPTH_SCALE = 6553.5f;

            float scaledDepth = currentInvZ * DEPTH_SCALE;

            scaledDepth =
                std::clamp(
                    scaledDepth,
                    0.0f,
                    65535.0f
                );

            uint16_t newDepth =
                static_cast<uint16_t>(
                    scaledDepth
                );

            int index =
                y * GAME_WIDTH + x;

            // invZは近いほど大きい
            if (newDepth <= depthBuffer[index]) {
                continue;
            }

            // Z-testを通過
            ++stats.pixelsDepthPassed;

            depthBuffer[index] = newDepth;
            framebuffer[index] = color;
        }

        // 次のY行の先頭pixel
        rowW0 += stepY0;
        rowW1 += stepY1;
        rowW2 += stepY2;

        rowInvZ += stepInvZY;
    }
}

RenderStats renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    const RenderSettings& settings,
    uint32_t* framebuffer)
{
    RenderStats stats{};

    // カメラ回転は1フレーム中変化しないので
    // sin/cosをここで一度だけ計算する
    float yawAngle =
        -camera.yaw;

    float pitchAngle =
        -camera.pitch;

    float yawCos =
        std::cos(yawAngle);

    float yawSin =
        std::sin(yawAngle);

    float pitchCos =
        std::cos(pitchAngle);

    float pitchSin =
        std::sin(pitchAngle);

    clearDepthBuffer();

    // カメラがいるチャンク
    int cameraChunkX =
        static_cast<int>(
            std::floor(
                camera.position.x /
                static_cast<float>(CHUNK_X)
            )
        );

    int cameraChunkZ =
        static_cast<int>(
            std::floor(
                camera.position.z /
                static_cast<float>(CHUNK_Z)
            )
        );

    // 描画するチャンク範囲
    int minChunkX =
        std::max(
            0,
            cameraChunkX - settings.renderDistanceChunks        
    );

    int maxChunkX =
        std::min(
            WORLD_CHUNKS_X - 1,
            cameraChunkX + settings.renderDistanceChunks
        );

    int minChunkZ =
        std::max(
            0,
            cameraChunkZ - settings.renderDistanceChunks
        );

    int maxChunkZ =
        std::min(
            WORLD_CHUNKS_Z - 1,
            cameraChunkZ + settings.renderDistanceChunks
        );

    for (int chunkZ = minChunkZ; chunkZ <= maxChunkZ; ++chunkZ) {
        for (int chunkX = minChunkX; chunkX <= maxChunkX; ++chunkX) {

            ++stats.chunksRendered;

            int baseX = chunkX * CHUNK_X;
            int baseZ = chunkZ * CHUNK_Z;

            const Chunk& chunk =
                world.chunks[
                    chunkX +
                    chunkZ * WORLD_CHUNKS_X
                ];

            for (int y = 0; y < WORLD_Y; ++y) {
                for (int localZ = 0; localZ < CHUNK_Z; ++localZ) {
                    for (int localX = 0; localX < CHUNK_X; ++localX) {

                        int x = baseX + localX;
                        int z = baseZ + localZ;

                        
                        ++stats.blocksTested;

                        BlockType block =
                            getChunkBlock(chunk, localX, y, localZ);

                        if (block == BlockType::Air) {
                            continue;
                        }

                        ++stats.solidBlocks;

                        uint8_t visibleFaces =
                            getChunkVisibleFaces(
                                chunk,
                                localX,
                                y,
                                localZ
                            );

                        stats.facesTested += 6;

                        if (visibleFaces == 0) {
                            continue;
                        }

                        for (const CubeFace& face : cubeFaces) {

                            if ((visibleFaces & face.mask) == 0) {
                                continue;
                            }

                            ++stats.exposedFaces;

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
                                p = rotateY(
                                    p,
                                    yawCos,
                                    yawSin
                                );

                                p = rotateX(
                                    p,
                                    pitchCos,
                                    pitchSin
                                );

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

                            ++stats.facesRendered;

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

                            color = shadeColor(
                                color,
                                face.light
                            );

                            // 四角形を2枚の三角形として塗る
                            drawTriangleDepth(
                                framebuffer,
                                projected[0],
                                projected[1],
                                projected[2],
                                color,
                                stats
                            );

                            ++stats.trianglesRendered;

                            drawTriangleDepth(
                                framebuffer,
                                projected[0],
                                projected[2],
                                projected[3],
                                color,
                                stats
                            );

                            ++stats.trianglesRendered;
                        }
                    }
                }
            }
        }
    }

    return stats;
}
