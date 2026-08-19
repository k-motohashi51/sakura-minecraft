#pragma once

#include <vector>

struct GameState;
struct RenderStats;

struct BenchmarkSample
{
    double timeSeconds = 0.0;

    int worldChunksX = 0;
    int worldChunksZ = 0;
    int renderDistance = 0;

    bool creative = false;

    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    double fps = 0.0;

    double updateMs = 0.0;
    double renderMs = 0.0;

    bool benchmarkMode = false;

    double chunksRendered = 0.0;
    double blocksTested = 0.0;
    double solidBlocks = 0.0;

    double facesTested = 0.0;
    double exposedFaces = 0.0;
    double facesRendered = 0.0;

    double trianglesRendered = 0.0;

    double pixelsTested = 0.0;
    double pixelsInside = 0.0;
    double pixelsDepthPassed = 0.0;

    double edge0Rejected = 0.0;
    double edge1Rejected = 0.0;
    double edge2Rejected = 0.0;

    double rejectedAtBegin = 0.0;
    double rejectedAtEnd = 0.0;
    double rejectedInterior = 0.0;
};

struct BenchmarkLogger
{
    double elapsedTime = 0.0;

    double sampleTime = 0.0;
    double updateMsTotal = 0.0;
    double renderMsTotal = 0.0;

    int frameCount = 0;

    int lastRenderDistance = -1;
    bool lastBenchmarkMode = false;

    long long chunksRenderedTotal = 0;
    long long blocksTestedTotal = 0;
    long long solidBlocksTotal = 0;

    long long facesTestedTotal = 0;
    long long exposedFacesTotal = 0;
    long long facesRenderedTotal = 0;

    long long trianglesRenderedTotal = 0;

    long long pixelsTestedTotal = 0;
    long long pixelsInsideTotal = 0;
    long long pixelsDepthPassedTotal = 0;

    long long edge0RejectedTotal = 0;
    long long edge1RejectedTotal = 0;
    long long edge2RejectedTotal = 0;

    long long rejectedAtBeginTotal = 0;
    long long rejectedAtEndTotal = 0;
    long long rejectedInteriorTotal = 0;

    std::vector<BenchmarkSample> samples{};
};

void recordBenchmarkFrame(
    BenchmarkLogger& logger,
    const GameState& game,
    float deltaTime,
    double updateMs,
    double renderMs,
    const RenderStats& renderStats
);

bool writeBenchmarkCsv(
    const BenchmarkLogger& logger,
    const char* path
);