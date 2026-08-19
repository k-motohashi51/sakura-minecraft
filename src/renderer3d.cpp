#include <algorithm>
#include <cmath>
#include <cstdint>

#include "config.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"
#include "rasterizer.hpp"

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

RenderStats renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    const RenderSettings& settings,
    uint32_t* framebuffer)
{
    RenderStats stats{};
    RasterStats rasterStats{};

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
                                rasterStats
                            );

                            ++stats.trianglesRendered;

                            drawTriangleDepth(
                                framebuffer,
                                projected[0],
                                projected[2],
                                projected[3],
                                color,
                                rasterStats
                            );

                            ++stats.trianglesRendered;
                        }
                    }
                }
            }
        }
    }

    stats.pixelsTested = rasterStats.pixelsTested;
    stats.pixelsInside = rasterStats.pixelsInside;
    stats.pixelsDepthPassed = rasterStats.pixelsDepthPassed;

    stats.edge0Rejected =
        rasterStats.edge0Rejected;

    stats.edge1Rejected =
        rasterStats.edge1Rejected;

    stats.edge2Rejected =
        rasterStats.edge2Rejected;

    stats.rejectedAtBegin =
        rasterStats.rejectedAtBegin;

    stats.rejectedAtEnd =
        rasterStats.rejectedAtEnd;

    stats.rejectedInterior =
        rasterStats.rejectedInterior;

    return stats;
}
