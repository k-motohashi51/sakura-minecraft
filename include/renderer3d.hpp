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
};

RenderStats renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    const RenderSettings& settings,
    uint32_t* framebuffer
);