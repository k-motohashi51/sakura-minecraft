#include <algorithm>
#include <cmath>

#include "rasterizer.hpp"
#include "config.hpp"

static uint16_t depthBuffer[GAME_WIDTH * GAME_HEIGHT];

void clearDepthBuffer()
{
    for (int i = 0; i < GAME_WIDTH * GAME_HEIGHT; ++i) {
        depthBuffer[i] = 0;
    }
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

void drawTriangleDepth(
    uint32_t* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    uint32_t color,
    RasterStats& stats)
{
    constexpr float SCANLINE_EPSILON = 0.001f;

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

    float longDxDy = (bottom.x - top.x) / longDy;

    bool hasUpper = middle.y > top.y;

    bool hasLower = bottom.y > middle.y;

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

    // scanline edgeのX位置。
    // startPyにおける位置を最初に1回だけ求める。
    float longXAtRow = top.x + (startPy - top.y) * longDxDy;

    float upperXAtRow = 0.0f;

    if (hasUpper) {
        upperXAtRow = top.x + (startPy - top.y) * upperDxDy;
    }

    float lowerXAtRow = 0.0f;

    if (hasLower) {
        lowerXAtRow = middle.x + (startPy - middle.y) * lowerDxDy;
    }

    float rowW0 = edgeFunction(v1.x, v1.y, v2.x, v2.y, startPx, startPy);
    float rowW1 = edgeFunction(v2.x, v2.y, v0.x, v0.y, startPx, startPy);
    float rowW2 = edgeFunction(v0.x, v0.y, v1.x, v1.y, startPx, startPy);

    float rowInvZ =
        rowW0 * invZFactor0 +
        rowW1 * invZFactor1 +
        rowW2 * invZFactor2;

    for (int y = minY; y <= maxY; ++y) {

        float py = static_cast<float>(y) + 0.5f;

        bool hasSpan = false;

        float longX = longXAtRow;
        float shortX = 0.0f;

        if (py >= top.y && py < bottom.y) {

            if (py < middle.y) {

                if (hasUpper) {
                    shortX = upperXAtRow;
                    hasSpan = true;
                }

            } else {

                if (hasLower) {
                    shortX = lowerXAtRow;
                    hasSpan = true;
                }
            }
        }

        if (hasSpan) {

            float leftX  = std::min(longX, shortX);
            float rightX = std::max(longX, shortX);

            // pixel center x + 0.5 に対して
            // left <= center < right
            int spanBeginX =
                static_cast<int>(std::ceil(leftX - 0.5f - SCANLINE_EPSILON));

            // exclusive end
            int spanEndX =
                static_cast<int>(std::ceil(rightX - 0.5f + SCANLINE_EPSILON));

            spanBeginX = std::max(spanBeginX, minX);

            spanEndX = std::min(spanEndX, maxX + 1);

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

            if (spanBeginX < spanEndX) {

                float xOffset =
                    static_cast<float>(
                        spanBeginX - minX
                    );

                // 左trimで確定したedge値をそのまま使う
                float w0 = beginW0;
                float w1 = beginW1;
                float w2 = beginW2;

                float invZ =
                    rowInvZ + stepInvZX * xOffset;

                for (int x = spanBeginX; x < spanEndX; ++x) {

                    ++stats.pixelsTested;

                    float currentW0 = w0;
                    float currentW1 = w1;
                    float currentW2 = w2;

                    float currentInvZ = invZ;

                    // 次のX pixel
                    w0 += stepX0;
                    w1 += stepX1;
                    w2 += stepX2;

                    invZ += stepInvZX;

                    bool pass0 =
                        passesEdge(
                            currentW0,
                            negativeArea,
                            edge0TopLeft
                        );

                    bool pass1 =
                        passesEdge(
                            currentW1,
                            negativeArea,
                            edge1TopLeft
                        );

                    bool pass2 =
                        passesEdge(
                            currentW2,
                            negativeArea,
                            edge2TopLeft
                        );

                    if (!pass0) {
                        ++stats.edge0Rejected;
                    }

                    if (!pass1) {
                        ++stats.edge1Rejected;
                    }

                    if (!pass2) {
                        ++stats.edge2Rejected;
                    }

                    bool inside =
                        pass0 && pass1 && pass2;

                    if (!inside) {

                        if (x == spanBeginX) {
                            ++stats.rejectedAtBegin;

                        } else if (x == spanEndX - 1) {
                            ++stats.rejectedAtEnd;

                        } else {
                            ++stats.rejectedInterior;
                        }

                        continue;
                    }

                    ++stats.pixelsInside;

                    constexpr float DEPTH_SCALE =
                        6553.5f;

                    float scaledDepth =
                        currentInvZ *
                        DEPTH_SCALE;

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

                    if (newDepth <=
                        depthBuffer[index]) {

                        continue;
                    }

                    ++stats.pixelsDepthPassed;

                    depthBuffer[index] =
                        newDepth;

                    framebuffer[index] =
                        color;
                }
            }
        }

        // 次のY行のscanline edge
        longXAtRow += longDxDy;

        if (hasUpper) {
            upperXAtRow += upperDxDy;
        }

        if (hasLower) {
            lowerXAtRow += lowerDxDy;
        }

        // 次のY行の先頭pixel
        rowW0 += stepY0;
        rowW1 += stepY1;
        rowW2 += stepY2;

        rowInvZ += stepInvZY;
    }
}
