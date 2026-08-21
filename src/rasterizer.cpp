#include <algorithm>
#include <cmath>
#include <cstdint>

#include "rasterizer.hpp"
#include "config.hpp"

#ifndef RASTERIZER_ENABLE_STATS
#define RASTERIZER_ENABLE_STATS 1
#endif

#ifndef RASTERIZER_TRIM_SPAN_EDGES
#define RASTERIZER_TRIM_SPAN_EDGES 1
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

struct QuadEdgeWalker
{
    int endIndex;
    int direction;

    float endY;
    float x;
    float dxDy;
};


static int nextQuadIndex(
    int index,
    int direction)
{
    return
        (index + direction + 4) & 3;
}


static bool setupQuadEdgeAtY(
    const ProjectedVertex* const vertices[4],
    int startIndex,
    int bottomIndex,
    int direction,
    float py,
    QuadEdgeWalker& edge)
{
    int fromIndex =
        startIndex;

    while (fromIndex != bottomIndex) {

        const int toIndex =
            nextQuadIndex(
                fromIndex,
                direction
            );

        const ProjectedVertex& from =
            *vertices[fromIndex];

        const ProjectedVertex& to =
            *vertices[toIndex];

        const float dy =
            to.y - from.y;

        // 水平辺、または現在のscanlineより
        // 上で終了済みの辺は飛ばす
        if (
            dy > 0.0f &&
            to.y > py
        ) {
            const float dxDy =
                (to.x - from.x) /
                dy;

            edge.endIndex =
                toIndex;

            edge.direction =
                direction;

            edge.endY =
                to.y;

            edge.dxDy =
                dxDy;

            edge.x =
                from.x +
                (py - from.y) *
                dxDy;

            return true;
        }

        fromIndex =
            toIndex;
    }

    return false;
}


static bool advanceQuadEdgeAtY(
    const ProjectedVertex* const vertices[4],
    int bottomIndex,
    float py,
    QuadEdgeWalker& edge)
{
    return setupQuadEdgeAtY(
        vertices,
        edge.endIndex,
        bottomIndex,
        edge.direction,
        py,
        edge
    );
}

void drawTriangleDepth(
    Color8* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    Color8 color,
    RasterStats& stats)
{

#if !RASTERIZER_ENABLE_STATS
    (void)stats;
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
}

void drawQuadDepth(
    Color8* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    const ProjectedVertex& v3,
    Color8 color,
    RasterStats& stats)
{
#if !RASTERIZER_ENABLE_STATS
    (void)stats;
#endif

    constexpr float SCANLINE_EPSILON =
        0.001f;

    constexpr float DEPTH_SCALE =
        6553.5f;


    // rendererからは四角形の周回順で渡される
    const ProjectedVertex* vertices[4] =
    {
        &v0,
        &v1,
        &v2,
        &v3
    };


    // 最上点 / 最下点を探す
    int topIndex = 0;
    int bottomIndex = 0;

    for (int i = 1; i < 4; ++i) {

        if (
            vertices[i]->y <
            vertices[topIndex]->y
        ) {
            topIndex = i;
        }

        if (
            vertices[i]->y >
            vertices[bottomIndex]->y
        ) {
            bottomIndex = i;
        }
    }


    const float topY =
        vertices[topIndex]->y;

    const float bottomY =
        vertices[bottomIndex]->y;

    if (bottomY <= topY) {
        return;
    }


    // Quad全体のdepth平面を1回だけ求める。
    //
    // 同一block faceの4頂点は同一平面上なので、
    // 1/z はscreen space上で1枚の平面になる。
    const ProjectedVertex* depthA =
        &v0;

    const ProjectedVertex* depthB =
        &v1;

    const ProjectedVertex* depthC =
        &v2;

    float area =
        edgeFunction(
            depthA->x,
            depthA->y,
            depthB->x,
            depthB->y,
            depthC->x,
            depthC->y
        );

    // 最初の3点が縮退した場合は
    // もう一方の三角形を使う
    if (area == 0.0f) {

        depthB =
            &v2;

        depthC =
            &v3;

        area =
            edgeFunction(
                depthA->x,
                depthA->y,
                depthB->x,
                depthB->y,
                depthC->x,
                depthC->y
            );

        if (area == 0.0f) {
            return;
        }
    }


    const float invDet =
        -1.0f / area;

    const float dx1 =
        depthB->x -
        depthA->x;

    const float dy1 =
        depthB->y -
        depthA->y;

    const float dx2 =
        depthC->x -
        depthA->x;

    const float dy2 =
        depthC->y -
        depthA->y;


    const float depth0 =
        depthA->invZ *
        DEPTH_SCALE;

    const float depth1 =
        depthB->invZ *
        DEPTH_SCALE;

    const float depth2 =
        depthC->invZ *
        DEPTH_SCALE;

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


    // 実際に画面内に存在するscanlineだけ処理
    const int firstY =
        std::max(
            0,
            fastCeilToInt(
                topY - 0.5f
            )
        );

    const int endY =
        std::min(
            GAME_HEIGHT,
            fastCeilToInt(
                bottomY - 0.5f
            )
        );

    if (firstY >= endY) {
        return;
    }


    const float startPy =
        static_cast<float>(
            firstY
        ) + 0.5f;


    // top→bottomを、四角形の周回方向と
    // 逆方向の2本のedge chainとして追う
    QuadEdgeWalker edgeA{};
    QuadEdgeWalker edgeB{};

    if (!setupQuadEdgeAtY(
            vertices,
            topIndex,
            bottomIndex,
            +1,
            startPy,
            edgeA)) {

        return;
    }

    if (!setupQuadEdgeAtY(
            vertices,
            topIndex,
            bottomIndex,
            -1,
            startPy,
            edgeB)) {

        return;
    }


    // x = 0.5 のpixel centerを
    // 各scanlineのdepth基準点にする
    float rowDepth =
        depth0 +
        (0.5f - depthA->x) *
            stepDepthX +
        (startPy - depthA->y) *
            stepDepthY;


    for (int y = firstY;
        y < endY;
        ++y) {

        const float py =
            static_cast<float>(y) +
            0.5f;


        // chain上の頂点を越えたら
        // 次の外周辺へ切り替える
        if (py >= edgeA.endY) {

            if (!advanceQuadEdgeAtY(
                    vertices,
                    bottomIndex,
                    py,
                    edgeA)) {

                return;
            }
        }

        if (py >= edgeB.endY) {

            if (!advanceQuadEdgeAtY(
                    vertices,
                    bottomIndex,
                    py,
                    edgeB)) {

                return;
            }
        }


        const float leftX =
            std::min(
                edgeA.x,
                edgeB.x
            );

        const float rightX =
            std::max(
                edgeA.x,
                edgeB.x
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


        if (spanBeginX < spanEndX) {

            float depth =
                rowDepth +
                stepDepthX *
                static_cast<float>(
                    spanBeginX
                );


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
                ++stats.pixelsInside;
#endif

                const uint16_t newDepth =
                    static_cast<uint16_t>(
                        depth
                    );

                depth +=
                    stepDepthX;


                if (
                    newDepth <=
                    *depthPtr
                ) {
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
        }


        // 次のscanline
        edgeA.x +=
            edgeA.dxDy;

        edgeB.x +=
            edgeB.dxDy;

        rowDepth +=
            stepDepthY;
    }
}