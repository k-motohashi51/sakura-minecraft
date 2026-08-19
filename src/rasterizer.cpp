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


void drawTriangleDepth(
    uint32_t* framebuffer,
    const ProjectedVertex& v0,
    const ProjectedVertex& v1,
    const ProjectedVertex& v2,
    uint32_t color,
    RasterStats& stats)
{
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

    float area = edgeFunction(
        v0.x, v0.y,
        v1.x, v1.y,
        v2.x, v2.y
    );

    if (area == 0.0f) {
        return;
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

    float rowW0 = edgeFunction(v1.x, v1.y, v2.x, v2.y, startPx, startPy);
    float rowW1 = edgeFunction(v2.x, v2.y, v0.x, v0.y, startPx, startPy);
    float rowW2 = edgeFunction(v0.x, v0.y, v1.x, v1.y, startPx, startPy);

    float rowInvZ =
        rowW0 * invZFactor0 +
        rowW1 * invZFactor1 +
        rowW2 * invZFactor2;

    for (int y = minY; y <= maxY; ++y) {

        float w0 = rowW0;
        float w1 = rowW1;
        float w2 = rowW2;

        float invZ = rowInvZ;

        for (int x = minX; x <= maxX; ++x) {

            ++stats.pixelsTested;

            float currentW0 = w0;
            float currentW1 = w1;
            float currentW2 = w2;

            float currentInvZ = invZ;

            // 次pixel用の値を先に作る
            w0 += stepX0;
            w1 += stepX1;
            w2 += stepX2;

            invZ += stepInvZX;

            bool inside =
                (currentW0 >= 0.0f &&
                currentW1 >= 0.0f &&
                currentW2 >= 0.0f) ||
                (currentW0 <= 0.0f &&
                currentW1 <= 0.0f &&
                currentW2 <= 0.0f);

            if (!inside) {
                continue;
            }

            ++stats.pixelsInside;

            // uint16_tの深度値へ変換
            constexpr float DEPTH_SCALE = 6553.5f;

            float scaledDepth = currentInvZ * DEPTH_SCALE;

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

            // invZは近いほど大きい
            if (newDepth <= depthBuffer[index]) {
                continue;
            }

            // Z-testを通過
            ++stats.pixelsDepthPassed;

            depthBuffer[index] = newDepth;
            framebuffer[index] = color;
        }

        // 次のY行の先頭pixel
        rowW0 += stepY0;
        rowW1 += stepY1;
        rowW2 += stepY2;

        rowInvZ += stepInvZY;
    }
}
