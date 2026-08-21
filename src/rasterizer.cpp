#include <algorithm>
#include <cmath>
#include <cstdint>

#include "rasterizer.hpp"
#include "config.hpp"

#ifndef RASTERIZER_ENABLE_STATS
#define RASTERIZER_ENABLE_STATS 1
#endif

#ifndef RASTERIZER_SKIP_PIXEL_LOOP
#define RASTERIZER_SKIP_PIXEL_LOOP 0
#endif

#if RASTERIZER_SKIP_PIXEL_LOOP
static volatile uint32_t rasterizerDiagnosticSink = 0;
#endif

#ifndef RASTERIZER_TRIM_SPAN_EDGES
#define RASTERIZER_TRIM_SPAN_EDGES 1
#endif

#ifndef RASTERIZER_SKIP_SCANLINE_LOOP
#define RASTERIZER_SKIP_SCANLINE_LOOP 0
#endif

#if RASTERIZER_SKIP_SCANLINE_LOOP
static volatile float rasterizerSetupDiagnosticSink = 0.0f;
#endif

#ifndef RASTERIZER_SKIP_DEPTH_SETUP
#define RASTERIZER_SKIP_DEPTH_SETUP 0
#endif

#ifndef RASTERIZER_SKIP_SLOPE_SETUP
#define RASTERIZER_SKIP_SLOPE_SETUP 0
#endif

#ifndef RASTERIZER_SKIP_ALL_SETUP
#define RASTERIZER_SKIP_ALL_SETUP 0
#endif

static uint16_t depthBuffer[GAME_WIDTH * GAME_HEIGHT];

void clearDepthBuffer()
{
    for (int i = 0; i < GAME_WIDTH * GAME_HEIGHT; ++i) {
        depthBuffer[i] = 0;
    }
}

static int fastFloorToInt(
    float value)
{
    const int i =
        static_cast<int>(value);

    return
        static_cast<float>(i) > value
            ? i - 1
            : i;
}

static int fastCeilToInt(
    float value)
{
    const int i =
        static_cast<int>(value);

    return
        static_cast<float>(i) < value
            ? i + 1
            : i;
}

static float edgeFunction(
    float ax, float ay,
    float bx, float by,
    float px, float py)
{
    return
        (px - ax) * (by - ay) -
        (py - ay) * (bx - ax);
}

#if RASTERIZER_TRIM_SPAN_EDGES

static bool isTopLeftEdge(
    const ProjectedVertex& a,
    const ProjectedVertex& b)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;

    return
        (dy < 0.0f) ||
        (dy == 0.0f && dx > 0.0f);
}

static bool passesEdge(
    float w,
    bool negativeArea,
    bool includeOnEdge)
{
    if (negativeArea) {
        return
            (w < 0.0f) ||
            (w == 0.0f && includeOnEdge);
    }

    return
        (w > 0.0f) ||
        (w == 0.0f && includeOnEdge);
}

static bool passesTriangleEdges(
    float w0,
    float w1,
    float w2,
    bool negativeArea,
    bool edge0TopLeft,
    bool edge1TopLeft,
    bool edge2TopLeft)
{
    return
        passesEdge(
            w0,
            negativeArea,
            edge0TopLeft
        ) &&
        passesEdge(
            w1,
            negativeArea,
            edge1TopLeft
        ) &&
        passesEdge(
            w2,
            negativeArea,
            edge2TopLeft
        );
}

#endif

void drawTriangleDepth(
    Color8* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    Color8 color,
    RasterStats& stats)
{

#if RASTERIZER_SKIP_ALL_SETUP

    (void)framebuffer;
    (void)v0;
    (void)v1;
    (void)v2;
    (void)color;
    (void)stats;

    return;

#endif

#if !RASTERIZER_ENABLE_STATS
    (void)stats;
#endif

#if RASTERIZER_SKIP_PIXEL_LOOP
    uint32_t diagnosticPixelCount = 0;
#endif

    constexpr float SCANLINE_EPSILON = 0.001f;

#if RASTERIZER_TRIM_SPAN_EDGES

    const float minXF =
        std::min(
            v0.x,
            std::min(v1.x, v2.x)
        );

    const float maxXF =
        std::max(
            v0.x,
            std::max(v1.x, v2.x)
        );

    const float minYF =
        std::min(
            v0.y,
            std::min(v1.y, v2.y)
        );

    const float maxYF =
        std::max(
            v0.y,
            std::max(v1.y, v2.y)
        );

    int minX =
        fastFloorToInt(minXF);

    int maxX =
        fastCeilToInt(maxXF);

    int minY =
        fastFloorToInt(minYF);

    int maxY =
        fastCeilToInt(maxYF);

    minX = std::max(minX, 0);
    maxX = std::min(maxX, GAME_WIDTH - 1);

    minY = std::max(minY, 0);
    maxY = std::min(maxY, GAME_HEIGHT - 1);

#endif

    ProjectedVertex top = v0;
    ProjectedVertex middle = v1;
    ProjectedVertex bottom = v2;

    if (middle.y < top.y) {
        std::swap(top, middle);
    }

    if (bottom.y < middle.y) {
        std::swap(middle, bottom);
    }

    if (middle.y < top.y) {
        std::swap(top, middle);
    }

    float longDy = bottom.y - top.y;

    if (longDy <= 0.0f) {
        return;
    }

    bool hasUpper =
        middle.y > top.y;

    bool hasLower =
        bottom.y > middle.y;

#if !RASTERIZER_SKIP_SLOPE_SETUP

    float longDxDy =
        (bottom.x - top.x) /
        longDy;

    float upperDxDy = 0.0f;
    float lowerDxDy = 0.0f;

    if (hasUpper) {
        upperDxDy =
            (middle.x - top.x) /
            (middle.y - top.y);
    }

    if (hasLower) {
        lowerDxDy =
            (bottom.x - middle.x) /
            (bottom.y - middle.y);
    }

#else

    const float longDxDy = 0.0f;
    const float upperDxDy = 0.0f;
    const float lowerDxDy = 0.0f;

#endif

    float area = edgeFunction(
        v0.x, v0.y,
        v1.x, v1.y,
        v2.x, v2.y
    );

    if (area == 0.0f) {
        return;
    }

#if RASTERIZER_TRIM_SPAN_EDGES

    bool negativeArea =
        area < 0.0f;

    bool edge0TopLeft;
    bool edge1TopLeft;
    bool edge2TopLeft;

    if (negativeArea) {

        // w0 = edge(v1 -> v2)
        edge0TopLeft =
            isTopLeftEdge(v1, v2);

        // w1 = edge(v2 -> v0)
        edge1TopLeft =
            isTopLeftEdge(v2, v0);

        // w2 = edge(v0 -> v1)
        edge2TopLeft =
            isTopLeftEdge(v0, v1);

    } else {

        // 逆 winding の場合はedge方向も反転して
        // 同じtop-left規則に揃える
        edge0TopLeft =
            isTopLeftEdge(v2, v1);

        edge1TopLeft =
            isTopLeftEdge(v0, v2);

        edge2TopLeft =
            isTopLeftEdge(v1, v0);
    }

#endif

#if RASTERIZER_TRIM_SPAN_EDGES

    const float stepX0 =
        v2.y - v1.y;

    const float stepX1 =
        v0.y - v2.y;

    const float stepX2 =
        v1.y - v0.y;

    const float stepY0 =
        v1.x - v2.x;

    const float stepY1 =
        v2.x - v0.x;

    const float stepY2 =
        v0.x - v1.x;

#endif

#if !RASTERIZER_SKIP_DEPTH_SETUP

    const float invArea =
        1.0f / area;

    // edgeFunction() のareaは通常のdetと符号が逆
    const float invDet =
        -invArea;

    constexpr float DEPTH_SCALE =
        6553.5f;

    const float dx1 =
        v1.x - v0.x;

    const float dy1 =
        v1.y - v0.y;

    const float dx2 =
        v2.x - v0.x;

    const float dy2 =
        v2.y - v0.y;

    const float depth0 =
        v0.invZ * DEPTH_SCALE;

    const float depth1 =
        v1.invZ * DEPTH_SCALE;

    const float depth2 =
        v2.invZ * DEPTH_SCALE;

    const float depthDelta1 =
        depth1 - depth0;

    const float depthDelta2 =
        depth2 - depth0;

    const float stepDepthX =
        (
            depthDelta1 * dy2 -
            depthDelta2 * dy1
        ) * invDet;

    const float stepDepthY =
        (
            dx1 * depthDelta2 -
            dx2 * depthDelta1
        ) * invDet;

#else

    const float depth0 = 0.0f;
    const float stepDepthX = 0.0f;
    const float stepDepthY = 0.0f;

#endif


#if RASTERIZER_TRIM_SPAN_EDGES

    const int firstY =
        std::max(
            minY,
            fastCeilToInt(
                top.y - 0.5f
            )
        );

    const int endY =
        std::min(
            maxY + 1,
            fastCeilToInt(
                bottom.y - 0.5f
            )
        );

#else

    const int firstY =
        std::max(
            0,
            fastCeilToInt(
                top.y - 0.5f
            )
        );

    const int endY =
        std::min(
            GAME_HEIGHT,
            fastCeilToInt(
                bottom.y - 0.5f
            )
        );

#endif

    if (firstY >= endY) {
        return;
    }

    const int splitY =
        fastCeilToInt(
            middle.y - 0.5f
        );

#if RASTERIZER_TRIM_SPAN_EDGES

    const float startPx =
        static_cast<float>(minX) + 0.5f;

#else

    // Sakuraでは画面左端をdepth平面の基準点にする
    const float startPx =
        0.5f;

#endif

    const float startPy =
        static_cast<float>(firstY) + 0.5f;

    // scanline edgeのX位置。
    // startPyにおける位置を最初に1回だけ求める。
    float longXAtRow = top.x + (startPy - top.y) * longDxDy;

    bool usingUpper =
        firstY < splitY &&
        hasUpper;

    float shortXAtRow;
    float shortDxDy;

    if (usingUpper) {

        shortXAtRow =
            top.x +
            (startPy - top.y) *
            upperDxDy;

        shortDxDy =
            upperDxDy;

    } else {

        if (!hasLower) {
            return;
        }

        shortXAtRow =
            middle.x +
            (startPy - middle.y) *
            lowerDxDy;

        shortDxDy =
            lowerDxDy;
    }

#if RASTERIZER_TRIM_SPAN_EDGES

    float rowW0 =
        edgeFunction(
            v1.x, v1.y,
            v2.x, v2.y,
            startPx, startPy
        );

    float rowW1 =
        edgeFunction(
            v2.x, v2.y,
            v0.x, v0.y,
            startPx, startPy
        );

    float rowW2 =
        edgeFunction(
            v0.x, v0.y,
            v1.x, v1.y,
            startPx, startPy
        );

#endif

    float rowDepth =
        depth0 +
        (startPx - v0.x) * stepDepthX +
        (startPy - v0.y) * stepDepthY;

#if RASTERIZER_SKIP_SCANLINE_LOOP

    // triangle setup自体が最適化で消されないようにする
    rasterizerSetupDiagnosticSink +=
        longXAtRow +
        shortXAtRow +
        longDxDy +
        shortDxDy +
        rowDepth +
        stepDepthX +
        stepDepthY;

    return;

#endif

    for (int y = firstY;
        y < endY;
        ++y) {

        // upper → lower の切り替えは1回だけ
        if (usingUpper &&
            y >= splitY) {

            const float py =
                static_cast<float>(y) +
                0.5f;

            shortXAtRow =
                middle.x +
                (py - middle.y) *
                lowerDxDy;

            shortDxDy =
                lowerDxDy;

            usingUpper = false;
        }

        const float longX =
            longXAtRow;

        const float shortX =
            shortXAtRow;

        const float leftX =
            std::min(
                longX,
                shortX
            );

        const float rightX =
            std::max(
                longX,
                shortX
            );

        int spanBeginX =
            fastCeilToInt(
                leftX -
                0.5f -
                SCANLINE_EPSILON
            );

        int spanEndX =
            fastCeilToInt(
                rightX -
                0.5f +
                SCANLINE_EPSILON
            );

#if RASTERIZER_TRIM_SPAN_EDGES

        spanBeginX =
            std::max(
                spanBeginX,
                minX
            );

        spanEndX =
            std::min(
                spanEndX,
                maxX + 1
            );

#else

        spanBeginX =
            std::max(
                spanBeginX,
                0
            );

        spanEndX =
            std::min(
                spanEndX,
                GAME_WIDTH
            );

#endif

#if RASTERIZER_TRIM_SPAN_EDGES

        float beginW0 = 0.0f;
        float beginW1 = 0.0f;
        float beginW2 = 0.0f;

        if (spanBeginX < spanEndX) {

            float beginOffset =
                static_cast<float>(
                    spanBeginX - minX
                );

            beginW0 =
                rowW0 +
                stepX0 * beginOffset;

            beginW1 =
                rowW1 +
                stepX1 * beginOffset;

            beginW2 =
                rowW2 +
                stepX2 * beginOffset;

            // 左端のoutside pixelを除去
            while (
                spanBeginX < spanEndX &&
                !passesTriangleEdges(
                    beginW0,
                    beginW1,
                    beginW2,
                    negativeArea,
                    edge0TopLeft,
                    edge1TopLeft,
                    edge2TopLeft
                )
            ) {
                ++spanBeginX;

                beginW0 += stepX0;
                beginW1 += stepX1;
                beginW2 += stepX2;
            }
        }

        if (spanBeginX < spanEndX) {

            int lastX =
                spanEndX - 1;

            float endOffset =
                static_cast<float>(
                    lastX - minX
                );

            float endW0 =
                rowW0 +
                stepX0 * endOffset;

            float endW1 =
                rowW1 +
                stepX1 * endOffset;

            float endW2 =
                rowW2 +
                stepX2 * endOffset;

            // 右端のoutside pixelを除去
            while (
                spanBeginX < spanEndX &&
                !passesTriangleEdges(
                    endW0,
                    endW1,
                    endW2,
                    negativeArea,
                    edge0TopLeft,
                    edge1TopLeft,
                    edge2TopLeft
                )
            ) {
                --spanEndX;

                endW0 -= stepX0;
                endW1 -= stepX1;
                endW2 -= stepX2;
            }
        }

#endif

        if (spanBeginX < spanEndX) {

#if RASTERIZER_TRIM_SPAN_EDGES

            const float xOffset =
                static_cast<float>(
                    spanBeginX - minX
                );

#else

            const float xOffset =
                static_cast<float>(
                    spanBeginX
                );

#endif

            float depth =
                rowDepth +
                stepDepthX * xOffset;

#if RASTERIZER_SKIP_PIXEL_LOOP

            diagnosticPixelCount +=
                static_cast<uint32_t>(
                    spanEndX - spanBeginX
                );

            #else

            const int startIndex =
                y * GAME_WIDTH +
                spanBeginX;

            uint16_t* depthPtr =
                depthBuffer +
                startIndex;

            Color8* framebufferPtr =
                framebuffer +
                startIndex;

            for (int x = spanBeginX;
                x < spanEndX;
                ++x,
                ++depthPtr,
                ++framebufferPtr) {

            #if RASTERIZER_ENABLE_STATS
                ++stats.pixelsTested;
            #endif

                const uint16_t newDepth =
                    static_cast<uint16_t>(
                        depth
                    );

                depth += stepDepthX;

                if (newDepth <=
                    *depthPtr) {
                    continue;
                }

            #if RASTERIZER_ENABLE_STATS
                ++stats.pixelsDepthPassed;
            #endif

                *depthPtr =
                    newDepth;

                *framebufferPtr =
                    color;
            }

#endif
        }

        longXAtRow +=
            longDxDy;

        shortXAtRow +=
            shortDxDy;

#if RASTERIZER_TRIM_SPAN_EDGES

        // 次のY行の先頭pixel
        rowW0 += stepY0;
        rowW1 += stepY1;
        rowW2 += stepY2;

#endif

        rowDepth += stepDepthY;
    }

#if RASTERIZER_SKIP_PIXEL_LOOP
    rasterizerDiagnosticSink +=
        diagnosticPixelCount;
#endif

}
