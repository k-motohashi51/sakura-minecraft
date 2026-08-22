#include <cstdio>

#include "runtime_ui.hpp"

#include "debug_hud.hpp"
#include "game.hpp"
#include "graphics.hpp"
#include "input.hpp"
#include "lcd.hpp"
#include "memory_stats.hpp"
#include "render_settings.hpp"


static constexpr int RUNTIME_UI_ITEM_COUNT = 4;

static constexpr uint8_t
RUNTIME_UI_PERFORMANCE_WARMUP_FRAMES = 2;


void runtimeUiStartPerformanceWarmup(
    RuntimeUiState& state)
{
    state.performanceWarmupFrames =
        RUNTIME_UI_PERFORMANCE_WARMUP_FRAMES;
}


bool runtimeUiAcceptPerformanceSample(
    RuntimeUiState& state)
{
    if (state.settingsOpen) {
        return false;
    }

    if (state.performanceWarmupFrames > 0) {
        --state.performanceWarmupFrames;
        return false;
    }

    return true;
}

static const char* runtimeHudViewText(RuntimeHudView view)
{
    switch (view) {
    case RuntimeHudView::All:
        return "ALL";
    case RuntimeHudView::Debug:
        return "DEBUG";
    case RuntimeHudView::Performance:
        return "PERF";
    case RuntimeHudView::Memory:
        return "MEM";
    case RuntimeHudView::Off:
        return "OFF";
    }

    return "?";
}

static RuntimeHudView changeHudView(
    RuntimeHudView view,
    int direction)
{
    constexpr int COUNT = 5;
    int value = static_cast<int>(view) + direction;

    if (value < 0) {
        value = COUNT - 1;
    }

    if (value >= COUNT) {
        value = 0;
    }

    return static_cast<RuntimeHudView>(value);
}

static void renderPerformanceHud(
    Color8* framebuffer,
    const RuntimeUiPerformanceMetrics& metrics)
{
    if (!metrics.valid) {
        drawText(
            framebuffer,
            2,
            42,
            "PERF:WARMUP",
            COLOR8_YELLOW
        );

        return;
    }

    char timingText[32];

    std::snprintf(
        timingText,
        sizeof(timingText),
        "R:%lu LCD:%lu",
        metrics.renderUs / 1000,
        metrics.lcdUs / 1000
    );

    drawText(
        framebuffer,
        2,
        42,
        timingText,
        COLOR8_WHITE
    );

    std::snprintf(
        timingText,
        sizeof(timingText),
        "W:%lu F:%lu",
        metrics.waitUs / 1000,
        metrics.frameUs / 1000
    );

    drawText(
        framebuffer,
        2,
        50,
        timingText,
        COLOR8_WHITE
    );
}

static void formatMemoryKiB(
    char* buffer,
    size_t bufferSize,
    const char* label,
    uint32_t bytes)
{
    const unsigned long tenths =
        (
            static_cast<unsigned long>(bytes) * 10UL +
            512UL
        ) / 1024UL;

    std::snprintf(
        buffer,
        bufferSize,
        "%s:%lu.%luK",
        label,
        tenths / 10UL,
        tenths % 10UL
    );
}

static void renderMemoryHud(Color8* framebuffer)
{
    const MemoryStats stats = getMemoryStats();
    char line[32];

    drawText(
        framebuffer,
        2,
        2,
        "MEMORY",
        COLOR8_YELLOW
    );

    formatMemoryKiB(line, sizeof(line), "RAM", stats.ramTotalBytes);
    drawText(framebuffer, 2, 14, line, COLOR8_WHITE);

    if (stats.linkerLayoutAvailable) {
        formatMemoryKiB(
            line,
            sizeof(line),
            "STATIC",
            stats.staticBytes
        );
    } else {
        std::snprintf(
            line,
            sizeof(line),
            "STATIC:N/A"
        );
    }

    drawText(framebuffer, 2, 26, line, COLOR8_WHITE);

    if (stats.linkerLayoutAvailable) {
        formatMemoryKiB(
            line,
            sizeof(line),
            "DYN",
            stats.dynamicSpanBytes
        );
    } else {
        std::snprintf(
            line,
            sizeof(line),
            "DYN:N/A"
        );
    }

    drawText(framebuffer, 2, 38, line, COLOR8_WHITE);

    if (
        stats.linkerLayoutAvailable &&
        stats.stackPointerAddress != 0
    ) {
        formatMemoryKiB(
            line,
            sizeof(line),
            "STK",
            stats.stackNowBytes
        );
    } else {
        std::snprintf(
            line,
            sizeof(line),
            "STK:N/A"
        );
    }

    drawText(framebuffer, 2, 50, line, COLOR8_WHITE);

    if (stats.stackHighWaterAvailable) {
        if (stats.stackHighWaterSaturated) {
            const unsigned long tenths =
                (
                    static_cast<unsigned long>(
                        stats.stackMaxBytes
                    ) * 10UL +
                    512UL
                ) / 1024UL;

            std::snprintf(
                line,
                sizeof(line),
                "MAX:>=%lu.%luK",
                tenths / 10UL,
                tenths % 10UL
            );
        } else {
            formatMemoryKiB(
                line,
                sizeof(line),
                "MAX",
                stats.stackMaxBytes
            );
        }
    } else {
        std::snprintf(
            line,
            sizeof(line),
            "MAX:N/A"
        );
    }

    drawText(framebuffer, 2, 62, line, COLOR8_WHITE);

    if (stats.heapBreakAvailable) {
        formatMemoryKiB(
            line,
            sizeof(line),
            "HEAP",
            stats.heapExtentBytes
        );
    } else {
        std::snprintf(
            line,
            sizeof(line),
            "HEAP:N/A"
        );
    }

    drawText(framebuffer, 2, 74, line, COLOR8_WHITE);

    if (stats.heapBreakAvailable) {
        formatMemoryKiB(
            line,
            sizeof(line),
            "HEAD",
            stats.headroomNowBytes
        );
    } else {
        std::snprintf(
            line,
            sizeof(line),
            "HEAD:N/A"
        );
    }

    drawText(framebuffer, 2, 86, line, COLOR8_WHITE);

    formatMemoryKiB(line, sizeof(line), "FB", stats.framebufferBytes);
    drawText(framebuffer, 2, 98, line, COLOR8_WHITE);

    formatMemoryKiB(line, sizeof(line), "DMA", stats.lcdDmaBytes);
    drawText(framebuffer, 2, 110, line, COLOR8_WHITE);
}

static void changeSelectedSetting(
    RuntimeUiState& state,
    GameState& game,
    int direction)
{
    switch (state.selectedItem) {
    case 0:
        if (lcdGetUpdateMode() == LcdUpdateMode::Full) {
            lcdSetUpdateMode(LcdUpdateMode::Interlaced);
        } else {
            lcdSetUpdateMode(LcdUpdateMode::Full);
        }
        break;

    case 1:
        state.hudView = changeHudView(state.hudView, direction);
        break;

    case 2:
        setRenderDistanceChunks(
            game.renderSettings,
            game.renderSettings.renderDistanceChunks + direction
        );
        break;

    case 3:
        setBenchmarkMode(game, !game.debug.benchmarkMode);
        break;
    }
}

bool runtimeUiUpdate(
    RuntimeUiState& state,
    GameState& game,
    const GamepadState& input)
{
    const bool openNow = input.openSettings;
    const bool upNow = input.moveY > 0.5f;
    const bool downNow = input.moveY < -0.5f;
    const bool leftNow = input.moveX < -0.5f;
    const bool rightNow = input.moveX > 0.5f;
    const bool confirmNow = input.jump;
    const bool cancelNow = input.descend;

    const bool openPressed = openNow && !state.openHeld;
    const bool upPressed = upNow && !state.upHeld;
    const bool downPressed = downNow && !state.downHeld;
    const bool leftPressed = leftNow && !state.leftHeld;
    const bool rightPressed = rightNow && !state.rightHeld;
    const bool confirmPressed = confirmNow && !state.confirmHeld;
    const bool cancelPressed = cancelNow && !state.cancelHeld;

    state.openHeld = openNow;
    state.upHeld = upNow;
    state.downHeld = downNow;
    state.leftHeld = leftNow;
    state.rightHeld = rightNow;
    state.confirmHeld = confirmNow;
    state.cancelHeld = cancelNow;

    if (!state.settingsOpen) {
        if (!openPressed) {
            return false;
        }

        state.settingsOpen = true;
        state.selectedItem = 0;
        return true;
    }

    if (openPressed || cancelPressed) {
        state.settingsOpen = false;

        runtimeUiStartPerformanceWarmup(
            state
        );

        return true;
    }

    if (upPressed) {
        --state.selectedItem;
        if (state.selectedItem < 0) {
            state.selectedItem = RUNTIME_UI_ITEM_COUNT - 1;
        }
    }

    if (downPressed) {
        ++state.selectedItem;
        if (state.selectedItem >= RUNTIME_UI_ITEM_COUNT) {
            state.selectedItem = 0;
        }
    }

    if (leftPressed) {
        changeSelectedSetting(state, game, -1);
    }

    if (rightPressed || confirmPressed) {
        changeSelectedSetting(state, game, 1);
    }

    return true;
}

static void renderSettings(
    const RuntimeUiState& state,
    const GameState& game,
    Color8* framebuffer)
{
    clearScreen(framebuffer, COLOR8_BACKGROUND);

    drawText(
        framebuffer,
        2,
        2,
        "SETTINGS",
        COLOR8_YELLOW
    );

    char line[32];

    std::snprintf(
        line,
        sizeof(line),
        "%c LCD:%s",
        state.selectedItem == 0 ? '>' : ' ',
        lcdGetUpdateMode() == LcdUpdateMode::Full
            ? "FULL"
            : "INTERLACE"
    );
    drawText(
        framebuffer,
        2,
        18,
        line,
        state.selectedItem == 0 ? COLOR8_YELLOW : COLOR8_WHITE
    );

    std::snprintf(
        line,
        sizeof(line),
        "%c HUD:%s",
        state.selectedItem == 1 ? '>' : ' ',
        runtimeHudViewText(state.hudView)
    );
    drawText(
        framebuffer,
        2,
        30,
        line,
        state.selectedItem == 1 ? COLOR8_YELLOW : COLOR8_WHITE
    );

    std::snprintf(
        line,
        sizeof(line),
        "%c RD:%d",
        state.selectedItem == 2 ? '>' : ' ',
        game.renderSettings.renderDistanceChunks
    );
    drawText(
        framebuffer,
        2,
        42,
        line,
        state.selectedItem == 2 ? COLOR8_YELLOW : COLOR8_WHITE
    );

    std::snprintf(
        line,
        sizeof(line),
        "%c BENCH:%s",
        state.selectedItem == 3 ? '>' : ' ',
        game.debug.benchmarkMode ? "ON" : "OFF"
    );
    drawText(
        framebuffer,
        2,
        54,
        line,
        state.selectedItem == 3 ? COLOR8_YELLOW : COLOR8_WHITE
    );

    drawText(framebuffer, 2, 78, "L/R OR A:CHANGE", COLOR8_WHITE);
    drawText(framebuffer, 2, 90, "B/START:BACK", COLOR8_WHITE);
}

void runtimeUiRender(
    const RuntimeUiState& state,
    const GameState& game,
    Color8* framebuffer,
    const RuntimeUiPerformanceMetrics& metrics)
{
    if (state.settingsOpen) {
        renderSettings(state, game, framebuffer);
        return;
    }

    switch (state.hudView) {
    case RuntimeHudView::All:
        renderDebugHud(game, framebuffer);
        renderPerformanceHud(framebuffer, metrics);
        break;
    case RuntimeHudView::Debug:
        renderDebugHud(game, framebuffer);
        break;
    case RuntimeHudView::Performance:
        renderPerformanceHud(framebuffer, metrics);
        break;
    case RuntimeHudView::Memory:
        renderMemoryHud(framebuffer);
        break;
    case RuntimeHudView::Off:
        break;
    }
}
