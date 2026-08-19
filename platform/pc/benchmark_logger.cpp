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

    logger.chunksRenderedTotal = 0;
    logger.blocksTestedTotal = 0;
    logger.solidBlocksTotal = 0;

    logger.facesTestedTotal = 0;
    logger.exposedFacesTotal = 0;
    logger.facesRenderedTotal = 0;

    logger.trianglesRenderedTotal = 0;

    logger.pixelsTestedTotal = 0;
    logger.pixelsInsideTotal = 0;
    logger.pixelsDepthPassedTotal = 0;

    logger.edge0RejectedTotal = 0;
    logger.edge1RejectedTotal = 0;
    logger.edge2RejectedTotal = 0;

    logger.rejectedAtBeginTotal = 0;
    logger.rejectedAtEndTotal = 0;
    logger.rejectedInteriorTotal = 0;
}

void recordBenchmarkFrame(
    BenchmarkLogger& logger,
    const GameState& game,
    float deltaTime,
    double updateMs,
    double renderMs,
    const RenderStats& renderStats)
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

    logger.chunksRenderedTotal +=
        renderStats.chunksRendered;

    logger.blocksTestedTotal +=
        renderStats.blocksTested;

    logger.solidBlocksTotal +=
        renderStats.solidBlocks;

    logger.facesTestedTotal +=
        renderStats.facesTested;

    logger.exposedFacesTotal +=
        renderStats.exposedFaces;

    logger.facesRenderedTotal +=
        renderStats.facesRendered;

    logger.trianglesRenderedTotal +=
        renderStats.trianglesRendered;

    logger.pixelsTestedTotal +=
        renderStats.pixelsTested;

    logger.pixelsInsideTotal +=
        renderStats.pixelsInside;

    logger.pixelsDepthPassedTotal +=
        renderStats.pixelsDepthPassed;

    logger.edge0RejectedTotal +=
        renderStats.edge0Rejected;

    logger.edge1RejectedTotal +=
        renderStats.edge1Rejected;

    logger.edge2RejectedTotal +=
        renderStats.edge2Rejected;    

    logger.rejectedAtBeginTotal +=
        renderStats.rejectedAtBegin;

    logger.rejectedAtEndTotal +=
        renderStats.rejectedAtEnd;

    logger.rejectedInteriorTotal +=
        renderStats.rejectedInterior;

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

    // ---- Renderer statistics ----

    double frameCount =
        static_cast<double>(
            logger.frameCount
        );

    sample.chunksRendered =
        logger.chunksRenderedTotal /
        frameCount;

    sample.blocksTested =
        logger.blocksTestedTotal /
        frameCount;

    sample.solidBlocks =
        logger.solidBlocksTotal /
        frameCount;

    sample.facesTested =
        logger.facesTestedTotal /
        frameCount;

    sample.exposedFaces =
        logger.exposedFacesTotal /
        frameCount;

    sample.facesRendered =
        logger.facesRenderedTotal /
        frameCount;

    sample.trianglesRendered =
        logger.trianglesRenderedTotal /
        frameCount;

    sample.pixelsTested =
        logger.pixelsTestedTotal /
        frameCount;

    sample.pixelsInside =
        logger.pixelsInsideTotal /
        frameCount;

    sample.pixelsDepthPassed =
        logger.pixelsDepthPassedTotal /
        frameCount;

    sample.edge0Rejected =
        logger.edge0RejectedTotal /
        frameCount;

    sample.edge1Rejected =
        logger.edge1RejectedTotal /
        frameCount;

    sample.edge2Rejected =
        logger.edge2RejectedTotal /
        frameCount;

    sample.rejectedAtBegin =
        logger.rejectedAtBeginTotal /
        frameCount;

    sample.rejectedAtEnd =
        logger.rejectedAtEndTotal /
        frameCount;

    sample.rejectedInterior =
        logger.rejectedInteriorTotal /
        frameCount;

    // ---- Benchmark state ----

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
        << "render_ms,"
        << "chunks_rendered,"
        << "blocks_tested,"
        << "solid_blocks,"
        << "faces_tested,"
        << "exposed_faces,"
        << "faces_rendered,"
        << "triangles_rendered,"
        << "pixels_tested,"
        << "pixels_inside,"
        << "pixels_depth_passed,"
        << "edge0_rejected,"
        << "edge1_rejected,"
        << "edge2_rejected,"
        << "rejected_at_begin,"
        << "rejected_at_end,"
        << "rejected_interior\n";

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
            << sample.renderMs << ","
            << sample.chunksRendered << ","
            << sample.blocksTested << ","
            << sample.solidBlocks << ","
            << sample.facesTested << ","
            << sample.exposedFaces << ","
            << sample.facesRendered << ","
            << sample.trianglesRendered << ","
            << sample.pixelsTested << ","
            << sample.pixelsInside << ","
            << sample.pixelsDepthPassed << ","
            << sample.edge0Rejected << ","
            << sample.edge1Rejected << ","
            << sample.edge2Rejected << ","
            << sample.rejectedAtBegin << ","
            << sample.rejectedAtEnd << ","
            << sample.rejectedInterior
            << "\n";
    }

    return true;
}