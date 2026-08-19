#pragma once

#include <cstdint>

struct ProjectedVertex
{
    float x;
    float y;
    float invZ;
};

struct RasterStats
{
    int pixelsTested = 0;
    int pixelsInside = 0;
    int pixelsDepthPassed = 0;
};

void clearDepthBuffer();

void drawTriangleDepth(
    uint32_t* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    uint32_t color,
    RasterStats& stats
);