#include <cstdio>

#include "debug_hud.hpp"
#include "graphics.hpp"
#include "game.hpp"


void updateDebugStats(
    GameState& game,
    float deltaTime)
{
    // fps表示用
    game.debug.fpsTime += deltaTime;
    ++game.debug.fpsFrames;

    if (game.debug.fpsTime >= 0.5f) {

        game.debug.fps =
            static_cast<int>(
                game.debug.fpsFrames /
                game.debug.fpsTime +
                0.5f
            );

        game.debug.fpsTime = 0.0f;
        game.debug.fpsFrames = 0;
    }
}

void renderDebugHud(
    const GameState& game,
    Color8* framebuffer)
{
    char buffer[64];

    // モード表示
    const char* modeText =
        game.mode == GameMode::Creative
            ? "MODE:CREATIVE"
            : "MODE:SURVIVAL";

    drawText(
        framebuffer,
        2,
        2,
        modeText,
        COLOR8_WHITE
    );

    // 座標表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "X:%.1f Y:%.1f Z:%.1f",
        static_cast<double>(game.player.x),
        static_cast<double>(game.player.y),
        static_cast<double>(game.player.z)
    );

    drawText(
        framebuffer,
        2,
        10,
        buffer,
        COLOR8_WHITE
    );

    // FPS表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "FPS:%d",
        game.debug.fps
    );

    drawText(
        framebuffer,
        2,
        18,
        buffer,
        COLOR8_WHITE
    );

    // render distance表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "RD:%d",
        game.renderSettings.renderDistanceChunks
    );

    drawText(
        framebuffer,
        2,
        26,
        buffer,
        COLOR8_WHITE
    );

    // benchmark state表示
    drawText(
        framebuffer,
        2,
        34,
        game.debug.benchmarkMode
            ? "BENCH:ON"
            : "BENCH:OFF",
        COLOR8_WHITE
    );

    const char* selectedBlockText = "BLOCK:GRASS";

    switch (game.interaction.selectedBlock) {

    case BlockType::Dirt:
        selectedBlockText = "BLOCK:DIRT";
        break;

    case BlockType::Stone:
        selectedBlockText = "BLOCK:STONE";
        break;

    default:
        break;
    }

    drawText(
        framebuffer,
        2,
        42,
        selectedBlockText,
        COLOR8_WHITE
    );

    // 簡易hotbar
    static constexpr BlockType HOTBAR_BLOCKS[3] = {
        BlockType::Grass,
        BlockType::Dirt,
        BlockType::Stone
    };

    static constexpr Color8 HOTBAR_COLORS[3] = {
        rgb332(0x40, 0xA0, 0x40),
        rgb332(0x80, 0x50, 0x20),
        rgb332(0x80, 0x80, 0x80)
    };

    constexpr int SLOT_SIZE = 12;
    constexpr int SLOT_GAP = 2;
    constexpr int SLOT_COUNT = 3;

    constexpr int HOTBAR_WIDTH =
        SLOT_SIZE * SLOT_COUNT + SLOT_GAP * (SLOT_COUNT - 1);

    const int hotbarX = (GAME_WIDTH - HOTBAR_WIDTH) / 2;
    const int hotbarY = GAME_HEIGHT - SLOT_SIZE - 2;

    for (int i = 0; i < SLOT_COUNT; ++i) {

        const int slotX = hotbarX + i * (SLOT_SIZE + SLOT_GAP);

        const Color8 borderColor =
            HOTBAR_BLOCKS[i] == game.interaction.selectedBlock
                ? COLOR8_YELLOW
                : COLOR8_DARK_GRAY;

        drawRect(
            framebuffer,
            slotX,
            hotbarY,
            SLOT_SIZE,
            SLOT_SIZE,
            borderColor
        );

        drawRect(
            framebuffer,
            slotX + 1,
            hotbarY + 1,
            SLOT_SIZE - 2,
            SLOT_SIZE - 2,
            HOTBAR_COLORS[i]
        );
    }
}

void updateDebugControls(
    GameState& game,
    const GamepadState& input)
{
    bool benchmarkPressed =
        input.toggleBenchmark &&
        !game.debug.benchmarkToggleHeld;

    game.debug.benchmarkToggleHeld =
        input.toggleBenchmark;

    if (!benchmarkPressed) {
        return;
    }

    game.debug.benchmarkMode =
        !game.debug.benchmarkMode;

    if (game.debug.benchmarkMode) {

        // Benchmark開始位置を固定
        game.player.x = 4.0f;
        game.player.y = 5.0f;
        game.player.z = 4.0f;

        game.player.yaw = 0.0f;
        game.player.pitch = 0.0f;

        game.player.velocityY = 0.0f;
        game.player.onGround = true;
    }
}