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

static bool isBlockPotentiallyVisible(
    const Vec3& p)
{
    // 0.5^2 * 3 の平方根。
    // 回転後の立方体を完全に含むbounding sphere。
    constexpr float BLOCK_RADIUS =
        0.8660254f;

    constexpr float NEAR_Z =
        0.1f;

    // projection:
    //
    // xScreen = 80 + x/z * 80
    //
    // より水平視野は |x| <= z
    constexpr float HORIZONTAL_RADIUS =
        1.2247449f;  // BLOCK_RADIUS * sqrt(2)

    // yScreen = 60 - y/z * 80
    //
    // より垂直視野は |y| <= z * 0.75
    constexpr float VERTICAL_SLOPE =
        0.75f;

    constexpr float VERTICAL_RADIUS =
        1.0825318f;  // BLOCK_RADIUS * 1.25


    // near planeより完全に後ろ
    if (
        p.z + BLOCK_RADIUS <=
        NEAR_Z
    ) {
        return false;
    }

    // 右側
    if (
        p.x - p.z >
        HORIZONTAL_RADIUS
    ) {
        return false;
    }

    // 左側
    if (
        -p.x - p.z >
        HORIZONTAL_RADIUS
    ) {
        return false;
    }

    // 上側
    if (
        p.y -
        VERTICAL_SLOPE * p.z >
        VERTICAL_RADIUS
    ) {
        return false;
    }

    // 下側
    if (
        -p.y -
        VERTICAL_SLOPE * p.z >
        VERTICAL_RADIUS
    ) {
        return false;
    }

    return true;
}

static bool isFaceFacingCamera(
    uint8_t faceMask,
    int blockX,
    int blockY,
    int blockZ,
    const Vec3& camera)
{
    const float x =
        static_cast<float>(blockX);

    const float y =
        static_cast<float>(blockY);

    const float z =
        static_cast<float>(blockZ);

    switch (faceMask) {

    case FACE_NEG_X:
        return camera.x < x - 0.5f;

    case FACE_POS_X:
        return camera.x > x + 0.5f;

    case FACE_NEG_Y:
        return camera.y < y - 0.5f;

    case FACE_POS_Y:
        return camera.y > y + 0.5f;

    case FACE_NEG_Z:
        return camera.z < z - 0.5f;

    case FACE_POS_Z:
        return camera.z > z + 0.5f;

    default:
        return false;
    }
}

static Color8 shadeColor(
    uint8_t r,
    uint8_t g,
    uint8_t b,
    uint8_t light)
{
    r = static_cast<uint8_t>(
        (
            static_cast<uint16_t>(r) *
            light
        ) / 255
    );

    g = static_cast<uint8_t>(
        (
            static_cast<uint16_t>(g) *
            light
        ) / 255
    );

    b = static_cast<uint8_t>(
        (
            static_cast<uint16_t>(b) *
            light
        ) / 255
    );

    return rgb332(r, g, b);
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
    Color8* framebuffer)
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

    // 立方体のローカル頂点は全ブロック共通なので、
    // カメラ回転だけ1フレームに1回計算する
    Vec3 rotatedCubeVertices[8];

    for (int i = 0; i < 8; ++i) {

        Vec3 p =
            rotateY(
                cubeVertices[i],
                yawCos,
                yawSin
            );

        rotatedCubeVertices[i] =
            rotateX(
                p,
                pitchCos,
                pitchSin
            );
    }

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

                        // ブロック中心をカメラ座標へ変換。
                        // これは面・頂点ごとではなくブロックごとに1回だけ行う。
                        Vec3 blockViewPosition{
                            static_cast<float>(x) -
                                camera.position.x,

                            static_cast<float>(y) -
                                camera.position.y,

                            static_cast<float>(z) -
                                camera.position.z
                        };

                        blockViewPosition =
                            rotateY(
                                blockViewPosition,
                                yawCos,
                                yawSin
                            );

                        blockViewPosition =
                            rotateX(
                                blockViewPosition,
                                pitchCos,
                                pitchSin
                            );

                        // 完全に視錐台外なら、
                        // face判定・project・rasterizeを全部省略
                        if (!isBlockPotentiallyVisible(
                                blockViewPosition)) {

                            continue;
                        }

                        for (const CubeFace& face : cubeFaces) {

                            if ((visibleFaces & face.mask) == 0) {
                                continue;
                            }

                            ++stats.exposedFaces;

                            // 投影する前に裏面を除去する
                            if (!isFaceFacingCamera(
                                    face.mask,
                                    x,
                                    y,
                                    z,
                                    camera.position)) {

                                continue;
                            }

                            ProjectedVertex projected[4];
                            bool visible = true;

                            for (int i = 0; i < 4; ++i) {

                                const Vec3& vertexOffset =
                                    rotatedCubeVertices[
                                        face.vertices[i]
                                    ];

                                Vec3 p{
                                    blockViewPosition.x +
                                        vertexOffset.x,

                                    blockViewPosition.y +
                                        vertexOffset.y,

                                    blockViewPosition.z +
                                        vertexOffset.z
                                };

                                if (!project(p, projected[i])) {
                                    visible = false;
                                    break;
                                }
                            }

                            if (!visible) {
                                continue;
                            }

                            ++stats.facesRendered;

                            uint8_t r;
                            uint8_t g;
                            uint8_t b;

                            switch (block) {

                            case BlockType::Grass:
                                r = 0x40;
                                g = 0xA0;
                                b = 0x40;
                                break;

                            case BlockType::Dirt:
                                r = 0x80;
                                g = 0x50;
                                b = 0x20;
                                break;

                            case BlockType::Stone:
                                r = 0x80;
                                g = 0x80;
                                b = 0x80;
                                break;

                            default:
                                r = 0xFF;
                                g = 0xFF;
                                b = 0xFF;
                                break;
                            }

                            Color8 color =
                                shadeColor(
                                    r,
                                    g,
                                    b,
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

    return stats;
}
