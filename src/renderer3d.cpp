#include <algorithm>
#include <cmath>
#include <cstdint>

#include "config.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"
#include "rasterizer.hpp"

#ifndef RENDERER_ENABLE_STATS
#define RENDERER_ENABLE_STATS 1
#endif

#ifndef RENDERER_USE_QUAD_RASTERIZER
#define RENDERER_USE_QUAD_RASTERIZER 0
#endif

#ifndef RENDERER_MERGE_TOP_FACE_RUNS
#define RENDERER_MERGE_TOP_FACE_RUNS 0
#endif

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

static bool isSpherePotentiallyVisible(
    const Vec3& p,
    float radius)
{
    constexpr float NEAR_Z =
        0.1f;

    constexpr float VERTICAL_SLOPE =
        0.75f;

    constexpr float HORIZONTAL_PLANE_NORM =
        1.41421356f; // sqrt(2)

    constexpr float VERTICAL_PLANE_NORM =
        1.25f;

    if (
        p.z + radius <=
        NEAR_Z
    ) {
        return false;
    }

    const float horizontalRadius =
        radius *
        HORIZONTAL_PLANE_NORM;

    if (
        p.x - p.z >
        horizontalRadius
    ) {
        return false;
    }

    if (
        -p.x - p.z >
        horizontalRadius
    ) {
        return false;
    }

    const float verticalRadius =
        radius *
        VERTICAL_PLANE_NORM;

    if (
        p.y -
        VERTICAL_SLOPE * p.z >
        verticalRadius
    ) {
        return false;
    }

    if (
        -p.y -
        VERTICAL_SLOPE * p.z >
        verticalRadius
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

static Color8 getBlockFaceColor(
    BlockType block,
    uint8_t light)
{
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

    return shadeColor(
        r,
        g,
        b,
        light
    );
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


/*
0     → Quad全体がnear planeの後ろ
1～3 → near planeをまたいでいる
4     → 普通にQuad描画可能
*/
static int projectWorldQuad(
    const Vec3 worldVertices[4],
    const Camera3D& camera,
    float yawCos,
    float yawSin,
    float pitchCos,
    float pitchSin,
    ProjectedVertex projected[4])
{
    int projectedCount = 0;

    for (int i = 0; i < 4; ++i) {

        Vec3 p{
            worldVertices[i].x -
                camera.position.x,

            worldVertices[i].y -
                camera.position.y,

            worldVertices[i].z -
                camera.position.z
        };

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

        if (project(
                p,
                projected[i])) {

            ++projectedCount;
        }
    }

    return projectedCount;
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

#if RENDERER_MERGE_TOP_FACE_RUNS

    // ±Z方向を向いているときはX方向に結合。
    // ±X方向を向いているときはZ方向に結合。
    // 長いQuadが視線の奥行方向へ伸びにくくする。
    const bool mergeTopAlongX =
        std::abs(yawCos) >=
        std::abs(yawSin);

#endif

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

    for (int chunkZ = minChunkZ;
        chunkZ <= maxChunkZ;
        ++chunkZ) {

        for (int chunkX = minChunkX;
            chunkX <= maxChunkX;
            ++chunkX) {

            int baseX =
                chunkX * CHUNK_X;

            int baseZ =
                chunkZ * CHUNK_Z;


            // 8x8x8チャンクの中心
            Vec3 chunkViewPosition{
                static_cast<float>(baseX) +
                    3.5f -
                    camera.position.x,

                3.5f -
                    camera.position.y,

                static_cast<float>(baseZ) +
                    3.5f -
                    camera.position.z
            };

            chunkViewPosition =
                rotateY(
                    chunkViewPosition,
                    yawCos,
                    yawSin
                );

            chunkViewPosition =
                rotateX(
                    chunkViewPosition,
                    pitchCos,
                    pitchSin
                );


            // 8x8x8 AABBを完全に含む球
            // sqrt(4^2 + 4^2 + 4^2)
            constexpr float
            CHUNK_BOUND_RADIUS =
                6.9282032f;

            if (!isSpherePotentiallyVisible(
                    chunkViewPosition,
                    CHUNK_BOUND_RADIUS)) {

                continue;
            }

            #if RENDERER_ENABLE_STATS
            ++stats.chunksRendered;
            #endif

            const Chunk& chunk =
                world.chunks[
                    chunkX +
                    chunkZ * WORLD_CHUNKS_X
                ];

            #if RENDERER_MERGE_TOP_FACE_RUNS

            for (int y = 0;
                y < WORLD_Y;
                ++y) {

                // FACE_POS_Y と同じ向き判定
                if (camera.position.y <=
                    static_cast<float>(y) + 0.5f) {
                    continue;
                }

                if (mergeTopAlongX) {

                    for (int localZ = 0;
                        localZ < CHUNK_Z;
                        ++localZ) {


                        int localX = 0;

                        while (localX < CHUNK_X) {

                            const int index =
                                localX +
                                localZ * CHUNK_X +
                                y * CHUNK_X * CHUNK_Z;

                            if (
                                (chunk.visibleFaces[index] &
                                FACE_POS_Y) == 0
                            ) {
                                ++localX;
                                continue;
                            }

                            const BlockType block =
                                chunk.blocks[index];

                            const int runStart =
                                localX;

                            ++localX;

                            while (localX < CHUNK_X) {

                                const int nextIndex =
                                    localX +
                                    localZ * CHUNK_X +
                                    y * CHUNK_X * CHUNK_Z;

                                if (
                                    (chunk.visibleFaces[nextIndex] &
                                    FACE_POS_Y) == 0 ||
                                    chunk.blocks[nextIndex] != block
                                ) {
                                    break;
                                }

                                ++localX;
                            }

                            const int runEnd =
                                localX - 1;


                            const float minX =
                                static_cast<float>(
                                    baseX + runStart
                                ) - 0.5f;

                            const float maxX =
                                static_cast<float>(
                                    baseX + runEnd
                                ) + 0.5f;

                            const float faceY =
                                static_cast<float>(y) +
                                0.5f;

                            const float minZ =
                                static_cast<float>(
                                    baseZ + localZ
                                ) - 0.5f;

                            const float maxZ =
                                static_cast<float>(
                                    baseZ + localZ
                                ) + 0.5f;


                            Vec3 worldVertices[4] =
                            {
                                {minX, faceY, minZ},
                                {minX, faceY, maxZ},
                                {maxX, faceY, maxZ},
                                {maxX, faceY, minZ}
                            };


                            const Color8 color =
                                getBlockFaceColor(
                                    block,
                                    255
                                );

                            ProjectedVertex projected[4];

                            const int projectedCount =
                                projectWorldQuad(
                                    worldVertices,
                                    camera,
                                    yawCos,
                                    yawSin,
                                    pitchCos,
                                    pitchSin,
                                    projected
                                );


                            if (projectedCount == 4) {

                                // 全頂点がnear planeより前。
                                // 通常の高速なmerged Quad。
                                drawQuadDepth(
                                    framebuffer,
                                    projected[0],
                                    projected[1],
                                    projected[2],
                                    projected[3],
                                    color,
                                    rasterStats
                                );

                            } else if (projectedCount != 0) {

                                // merged Quadがnear planeをまたいでいる。
                                // run全体を消さず、
                                // 従来と同じ1ブロック単位へフォールバック。
                                for (int fallbackX = runStart;
                                    fallbackX <= runEnd;
                                    ++fallbackX) {

                                    const float blockMinX =
                                        static_cast<float>(
                                            baseX + fallbackX
                                        ) - 0.5f;

                                    const float blockMaxX =
                                        static_cast<float>(
                                            baseX + fallbackX
                                        ) + 0.5f;


                                    Vec3 blockVertices[4] =
                                    {
                                        {
                                            blockMinX,
                                            faceY,
                                            minZ
                                        },
                                        {
                                            blockMinX,
                                            faceY,
                                            maxZ
                                        },
                                        {
                                            blockMaxX,
                                            faceY,
                                            maxZ
                                        },
                                        {
                                            blockMaxX,
                                            faceY,
                                            minZ
                                        }
                                    };


                                    ProjectedVertex blockProjected[4];

                                    if (projectWorldQuad(
                                            blockVertices,
                                            camera,
                                            yawCos,
                                            yawSin,
                                            pitchCos,
                                            pitchSin,
                                            blockProjected) != 4) {

                                        continue;
                                    }


                                    drawQuadDepth(
                                        framebuffer,
                                        blockProjected[0],
                                        blockProjected[1],
                                        blockProjected[2],
                                        blockProjected[3],
                                        color,
                                        rasterStats
                                    );
                                }
                            }
                        }
                    }
                } else {
             
                    // Z方向へrunを伸ばす。
                    // localXを固定してlocalZを走査する。
                    for (int localX = 0;
                        localX < CHUNK_X;
                        ++localX) {

                        int localZ = 0;

                        while (localZ < CHUNK_Z) {

                            const int index =
                                localX +
                                localZ * CHUNK_X +
                                y * CHUNK_X * CHUNK_Z;

                            if (
                                (chunk.visibleFaces[index] &
                                FACE_POS_Y) == 0
                            ) {
                                ++localZ;
                                continue;
                            }

                            const BlockType block =
                                chunk.blocks[index];

                            const int runStart =
                                localZ;

                            ++localZ;


                            // 同じBlockTypeかつ上面露出が
                            // 続く範囲をZ方向へまとめる
                            while (localZ < CHUNK_Z) {

                                const int nextIndex =
                                    localX +
                                    localZ * CHUNK_X +
                                    y * CHUNK_X * CHUNK_Z;

                                if (
                                    (chunk.visibleFaces[nextIndex] &
                                    FACE_POS_Y) == 0 ||
                                    chunk.blocks[nextIndex] != block
                                ) {
                                    break;
                                }

                                ++localZ;
                            }

                            const int runEnd =
                                localZ - 1;


                            const float minX =
                                static_cast<float>(
                                    baseX + localX
                                ) - 0.5f;

                            const float maxX =
                                static_cast<float>(
                                    baseX + localX
                                ) + 0.5f;

                            const float faceY =
                                static_cast<float>(y) +
                                0.5f;

                            const float minZ =
                                static_cast<float>(
                                    baseZ + runStart
                                ) - 0.5f;

                            const float maxZ =
                                static_cast<float>(
                                    baseZ + runEnd
                                ) + 0.5f;


                            Vec3 worldVertices[4] =
                            {
                                {minX, faceY, minZ},
                                {minX, faceY, maxZ},
                                {maxX, faceY, maxZ},
                                {maxX, faceY, minZ}
                            };


                            const Color8 color =
                                getBlockFaceColor(
                                    block,
                                    255
                                );


                            ProjectedVertex projected[4];

                            const int projectedCount =
                                projectWorldQuad(
                                    worldVertices,
                                    camera,
                                    yawCos,
                                    yawSin,
                                    pitchCos,
                                    pitchSin,
                                    projected
                                );


                            if (projectedCount == 4) {

                                // 通常のmerged Quad
                                drawQuadDepth(
                                    framebuffer,
                                    projected[0],
                                    projected[1],
                                    projected[2],
                                    projected[3],
                                    color,
                                    rasterStats
                                );

                            } else if (projectedCount != 0) {

                                // near planeをまたいだ場合だけ、
                                // Z方向の各ブロックへfallback
                                for (int fallbackZ = runStart;
                                    fallbackZ <= runEnd;
                                    ++fallbackZ) {

                                    const float blockMinZ =
                                        static_cast<float>(
                                            baseZ + fallbackZ
                                        ) - 0.5f;

                                    const float blockMaxZ =
                                        static_cast<float>(
                                            baseZ + fallbackZ
                                        ) + 0.5f;


                                    Vec3 blockVertices[4] =
                                    {
                                        {
                                            minX,
                                            faceY,
                                            blockMinZ
                                        },
                                        {
                                            minX,
                                            faceY,
                                            blockMaxZ
                                        },
                                        {
                                            maxX,
                                            faceY,
                                            blockMaxZ
                                        },
                                        {
                                            maxX,
                                            faceY,
                                            blockMinZ
                                        }
                                    };


                                    ProjectedVertex blockProjected[4];

                                    if (projectWorldQuad(
                                            blockVertices,
                                            camera,
                                            yawCos,
                                            yawSin,
                                            pitchCos,
                                            pitchSin,
                                            blockProjected) != 4) {

                                        continue;
                                    }


                                    drawQuadDepth(
                                        framebuffer,
                                        blockProjected[0],
                                        blockProjected[1],
                                        blockProjected[2],
                                        blockProjected[3],
                                        color,
                                        rasterStats
                                    );
                                }
                            }
                        }
                    }
                }
            }
   
            #endif

            int blockIndex = 0;

            for (int y = 0; y < WORLD_Y; ++y) {
                for (int localZ = 0;
                    localZ < CHUNK_Z;
                    ++localZ) {

                    for (int localX = 0;
                        localX < CHUNK_X;
                        ++localX, ++blockIndex) {

                        int x = baseX + localX;
                        int z = baseZ + localZ;

                        #if RENDERER_ENABLE_STATS  
                        ++stats.blocksTested;
                        #endif

                        BlockType block =
                            chunk.blocks[
                                blockIndex
                            ];

                        if (block == BlockType::Air) {
                            continue;
                        }

                        #if RENDERER_ENABLE_STATS  
                        ++stats.solidBlocks;
                        #endif

                        uint8_t visibleFaces =
                            chunk.visibleFaces[
                                blockIndex
                            ];

                        #if RENDERER_ENABLE_STATS
                        stats.facesTested += 6;
                        #endif

                        if (visibleFaces == 0) {
                            continue;
                        }

                        #if RENDERER_MERGE_TOP_FACE_RUNS

                        // FACE_POS_Y は先ほどrun単位で処理済み。
                        // 通常block描画では残り5方向だけを見る。
                        visibleFaces &=
                            static_cast<uint8_t>(
                                ~FACE_POS_Y
                            );

                        // 上面しか持たないブロックなら、
                        // 座標変換・frustum・face loopを全部省略できる。
                        if (visibleFaces == 0) {
                            continue;
                        }

                        #endif

                        // Y方向の面はblock座標変換前に
                        // カメラとの位置関係だけで除外できる。
                        const float blockY =
                            static_cast<float>(y);

                        // -Y面がカメラを向く条件は
                        // camera.y < y - 0.5 のときだけ。
                        if (camera.position.y >=
                            blockY - 0.5f) {

                            visibleFaces &=
                                static_cast<uint8_t>(
                                    ~FACE_NEG_Y
                                );
                        }

                        // +Y面がカメラを向く条件は
                        // camera.y > y + 0.5 のときだけ。
                        // Top-face merge有効時には既に消えているが、
                        // genericな判定として入れておく。
                        if (camera.position.y <=
                            blockY + 0.5f) {

                            visibleFaces &=
                                static_cast<uint8_t>(
                                    ~FACE_POS_Y
                                );
                        }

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
                        constexpr float BLOCK_BOUND_RADIUS =
                            0.8660254f;

                        if (!isSpherePotentiallyVisible(
                                blockViewPosition,
                                BLOCK_BOUND_RADIUS)) {

                            continue;
                        }

                        for (const CubeFace& face : cubeFaces) {

                            if ((visibleFaces & face.mask) == 0) {
                                continue;
                            }

                            #if RENDERER_ENABLE_STATS
                            ++stats.exposedFaces;
                            #endif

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

                            #if RENDERER_ENABLE_STATS
                            ++stats.facesRendered;
                            #endif

                            const Color8 color =
                                getBlockFaceColor(
                                    block,
                                    face.light
                                );

#if RENDERER_USE_QUAD_RASTERIZER

                            drawQuadDepth(
                                framebuffer,
                                projected[0],
                                projected[1],
                                projected[2],
                                projected[3],
                                color,
                                rasterStats
                            );                   

                            #if RENDERER_ENABLE_STATS
                            // 従来とのstats互換性維持
                            stats.trianglesRendered += 2;
                            #endif

#else

                            drawTriangleDepth(
                                framebuffer,
                                projected[0],
                                projected[1],
                                projected[2],
                                color,
                                rasterStats
                            );

                            #if RENDERER_ENABLE_STATS
                            ++stats.trianglesRendered;
                            #endif

                            drawTriangleDepth(
                                framebuffer,
                                projected[0],
                                projected[2],
                                projected[3],
                                color,
                                rasterStats
                            );

                            #if RENDERER_ENABLE_STATS
                            ++stats.trianglesRendered;
                            #endif

#endif

                        }
                    }
                }
            }
        }
    }

    #if RENDERER_ENABLE_STATS
    stats.pixelsTested = rasterStats.pixelsTested;
    stats.pixelsInside = rasterStats.pixelsInside;
    stats.pixelsDepthPassed = rasterStats.pixelsDepthPassed;
    #endif

    return stats;
}