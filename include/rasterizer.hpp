#pragma once

#include "color8.hpp"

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
    Color8* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    Color8 color,
    RasterStats& stats
);

void drawQuadDepth(
    Color8* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    const ProjectedVertex& v3,
    Color8 color,
    RasterStats& stats
);