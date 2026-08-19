#include "benchmark_logger.hpp"

#include <fstream>
#include <iomanip>

#include "game.hpp"
#include "world.hpp"

static void resetSample(
    BenchmarkLogger& logger)
{
    logger.sampleTime = 0.0;
    logger.updateMsTotal = 0.0;
    logger.renderMsTotal = 0.0;
    logger.frameCount = 0;
}

void recordBenchmarkFrame(
    BenchmarkLogger& logger,
    const GameState& game,
    float deltaTime,
    double updateMs,
    double renderMs)
{
    constexpr double SAMPLE_INTERVAL = 0.5;

    logger.elapsedTime +=
        static_cast<double>(deltaTime);

    int renderDistance =
        game.renderSettings.renderDistanceChunks;

    bool benchmarkMode =
        game.debug.benchmarkMode;

    bool benchmarkConditionChanged =
        renderDistance !=
            logger.lastRenderDistance ||
        benchmarkMode !=
            logger.lastBenchmarkMode;

    if (benchmarkConditionChanged) {

        logger.lastRenderDistance =
            renderDistance;

        logger.lastBenchmarkMode =
            benchmarkMode;

        resetSample(logger);
    }

    logger.sampleTime +=
        static_cast<double>(deltaTime);

    logger.updateMsTotal +=
        updateMs;

    logger.renderMsTotal +=
        renderMs;

    ++logger.frameCount;

    if (logger.sampleTime <
        SAMPLE_INTERVAL) {

        return;
    }

    if (logger.frameCount <= 0) {
        resetSample(logger);
        return;
    }

    BenchmarkSample sample{};

    sample.timeSeconds =
        logger.elapsedTime;

    sample.worldChunksX =
        WORLD_CHUNKS_X;

    sample.worldChunksZ =
        WORLD_CHUNKS_Z;

    sample.renderDistance =
        renderDistance;

    sample.creative =
        game.mode == GameMode::Creative;

    sample.x = game.player.x;
    sample.y = game.player.y;
    sample.z = game.player.z;

    sample.fps =
        static_cast<double>(
            logger.frameCount
        ) /
        logger.sampleTime;

    sample.updateMs =
        logger.updateMsTotal /
        static_cast<double>(
            logger.frameCount
        );

    sample.renderMs =
        logger.renderMsTotal /
        static_cast<double>(
            logger.frameCount
        );

    sample.benchmarkMode =
        benchmarkMode;

    logger.samples.push_back(sample);

    resetSample(logger);
}

bool writeBenchmarkCsv(
    const BenchmarkLogger& logger,
    const char* path)
{
    std::ofstream file(path);

    if (!file) {
        return false;
    }

    file
        << "time_s,"
        << "benchmark_mode,"
        << "world_chunks_x,"
        << "world_chunks_z,"
        << "render_distance,"
        << "mode,"
        << "x,"
        << "y,"
        << "z,"
        << "fps,"
        << "update_ms,"
        << "render_ms\n";

    file
        << std::fixed
        << std::setprecision(3);

    for (const BenchmarkSample& sample :
         logger.samples) {

        file
            << sample.timeSeconds << ","
            << (
                sample.benchmarkMode
                    ? "ON"
                    : "OFF"
            ) << ","
            << sample.worldChunksX << ","
            << sample.worldChunksZ << ","
            << sample.renderDistance << ","
            << (
                sample.creative
                    ? "CREATIVE"
                    : "SURVIVAL"
            ) << ","
            << sample.x << ","
            << sample.y << ","
            << sample.z << ","
            << sample.fps << ","
            << sample.updateMs << ","
            << sample.renderMs
            << "\n";
    }

    return true;
}