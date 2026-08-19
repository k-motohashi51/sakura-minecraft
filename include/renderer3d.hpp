#pragma once

#include <cstdint>

#include "math3d.hpp"
#include "world.hpp"
#include "render_settings.hpp"

struct Camera3D
{
    Vec3 position;

    float yaw;
    float pitch;
};

struct RenderStats
{
    int chunksRendered = 0;     // 実際に走査したチャンク数
    int blocksTested = 0;       // Airも含めて調べたブロック数
    int solidBlocks = 0;        // Airではなかったブロック数

    int facesTested = 0;        // solid blockについて調べた面数
    int exposedFaces = 0;       // 隣がAirだった面数
    int facesRendered = 0;      // projection + back-face cullingを通過した面数

    int trianglesRendered = 0;  // 実際にdrawTriangleDepth()した三角形数

    // ラスタライザ統計
    int pixelsTested = 0;       // 三角形の外接矩形内で調べたpixel数
    int pixelsInside = 0;       // 三角形内部だったpixel数
    int pixelsDepthPassed = 0;  // Z-testを通過したpixel数

    int edge0Rejected = 0;
    int edge1Rejected = 0;
    int edge2Rejected = 0;

    int rejectedAtBegin = 0;
    int rejectedAtEnd = 0;
    int rejectedInterior = 0;
};

RenderStats renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    const RenderSettings& settings,
    uint32_t* framebuffer
);