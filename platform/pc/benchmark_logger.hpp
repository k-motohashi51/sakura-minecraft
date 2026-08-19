#pragma once

#include <vector>

struct GameState;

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

    std::vector<BenchmarkSample> samples{};
};

void recordBenchmarkFrame(
    BenchmarkLogger& logger,
    const GameState& game,
    float deltaTime,
    double updateMs,
    double renderMs
);

bool writeBenchmarkCsv(
    const BenchmarkLogger& logger,
    const char* path
);