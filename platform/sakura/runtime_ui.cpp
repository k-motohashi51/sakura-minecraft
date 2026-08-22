#include <Arduino.h>
#include <cstdio>

#include "runtime_ui.hpp"

#include "debug_hud.hpp"
#include "game.hpp"
#include "graphics.hpp"
#include "input.hpp"
#include "lcd.hpp"
#include "memory_stats.hpp"
#include "render_settings.hpp"


static constexpr uint8_t
RUNTIME_UI_PERFORMANCE_WARMUP_FRAMES = 2;

static constexpr uint32_t
RUNTIME_UI_REPEAT_INITIAL_MS = 350;

static constexpr uint32_t
RUNTIME_UI_REPEAT_INTERVAL_MS = 120;


static bool timeReached(
    uint32_t nowMs,
    uint32_t targetMs)
{
    return static_cast<int32_t>(nowMs - targetMs) >= 0;
}


static RuntimeSettingItem changeSettingItem(
    RuntimeSettingItem item,
    int direction)
{
    const int count =
        static_cast<int>(RuntimeSettingItem::Count);

    int value = static_cast<int>(item) + direction;

    if (value < 0) {
        value = count - 1;
    }

    if (value >= count) {
        value = 0;
    }

    return static_cast<RuntimeSettingItem>(value);
}


static bool settingAllowsHorizontalRepeat(
    RuntimeSettingItem item)
{
    return
        item == RuntimeSettingItem::Hud ||
        item == RuntimeSettingItem::RenderDistance;
}


static bool updateRepeat(
    int direction,
    bool initialPressed,
    int8_t& repeatDirection,
    uint32_t& repeatAtMs,
    uint32_t nowMs)
{
    if (direction == 0) {
        repeatDirection = 0;
        repeatAtMs = 0;
        return false;
    }

    if (initialPressed) {
        repeatDirection =
            static_cast<int8_t>(direction);

        repeatAtMs =
            nowMs + RUNTIME_UI_REPEAT_INITIAL_MS;

        return true;
    }

    if (repeatDirection != direction) {
        return false;
    }

    if (!timeReached(nowMs, repeatAtMs)) {
        return false;
    }

    repeatAtMs =
        nowMs + RUNTIME_UI_REPEAT_INTERVAL_MS;

    return true;
}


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
    case RuntimeSettingItem::Lcd:
        if (lcdGetUpdateMode() == LcdUpdateMode::Full) {
            lcdSetUpdateMode(LcdUpdateMode::Interlaced);
        } else {
            lcdSetUpdateMode(LcdUpdateMode::Full);
        }
        break;

    case RuntimeSettingItem::Hud:
        state.hudView = changeHudView(state.hudView, direction);
        break;

    case RuntimeSettingItem::RenderDistance:
        setRenderDistanceChunks(
            game.renderSettings,
            game.renderSettings.renderDistanceChunks + direction
        );
        break;

    case RuntimeSettingItem::Benchmark:
        setBenchmarkMode(game, !game.debug.benchmarkMode);
        break;

    case RuntimeSettingItem::Count:
        break;
    }
}

bool runtimeUiUpdate(
    RuntimeUiState& state,
    GameState& game,
    const GamepadState& input)
{
    const uint32_t nowMs = millis();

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
        state.selectedItem = RuntimeSettingItem::Lcd;

        state.verticalRepeatDirection = 0;
        state.verticalRepeatAtMs = 0;

        state.horizontalRepeatDirection = 0;
        state.horizontalRepeatAtMs = 0;

        return true;
    }

    if (openPressed || cancelPressed) {
        state.settingsOpen = false;

        state.verticalRepeatDirection = 0;
        state.verticalRepeatAtMs = 0;

        state.horizontalRepeatDirection = 0;
        state.horizontalRepeatAtMs = 0;

        runtimeUiStartPerformanceWarmup(
            state
        );

        return true;
    }

    int verticalDirection = 0;
    bool verticalInitialPressed = false;

    if (upNow) {
        verticalDirection = -1;
        verticalInitialPressed = upPressed;
    } else if (downNow) {
        verticalDirection = 1;
        verticalInitialPressed = downPressed;
    }

    if (updateRepeat(
            verticalDirection,
            verticalInitialPressed,
            state.verticalRepeatDirection,
            state.verticalRepeatAtMs,
            nowMs
        )) {
        state.selectedItem = changeSettingItem(
            state.selectedItem,
            verticalDirection
        );

        state.horizontalRepeatDirection = 0;
        state.horizontalRepeatAtMs = 0;
    }

    int horizontalDirection = 0;
    bool horizontalInitialPressed = false;

    if (leftNow) {
        horizontalDirection = -1;
        horizontalInitialPressed = leftPressed;
    } else if (rightNow) {
        horizontalDirection = 1;
        horizontalInitialPressed = rightPressed;
    }

    if (horizontalDirection == 0) {
        state.horizontalRepeatDirection = 0;
        state.horizontalRepeatAtMs = 0;
    }

    if (horizontalInitialPressed) {
        changeSelectedSetting(
            state,
            game,
            horizontalDirection
        );

        if (settingAllowsHorizontalRepeat(state.selectedItem)) {
            state.horizontalRepeatDirection =
                static_cast<int8_t>(horizontalDirection);

            state.horizontalRepeatAtMs =
                nowMs + RUNTIME_UI_REPEAT_INITIAL_MS;
        } else {
            state.horizontalRepeatDirection = 0;
            state.horizontalRepeatAtMs = 0;
        }
    } else if (
        settingAllowsHorizontalRepeat(state.selectedItem) &&
        updateRepeat(
            horizontalDirection,
            false,
            state.horizontalRepeatDirection,
            state.horizontalRepeatAtMs,
            nowMs
        )
    ) {
        changeSelectedSetting(
            state,
            game,
            horizontalDirection
        );
    }

    if (confirmPressed) {
        changeSelectedSetting(
            state,
            game,
            1
        );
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
        state.selectedItem == RuntimeSettingItem::Lcd
            ? '>'
            : ' ',
        lcdGetUpdateMode() == LcdUpdateMode::Full
            ? "FULL"
            : "INTERLACE"
    );
    drawText(
        framebuffer,
        2,
        18,
        line,
        state.selectedItem == RuntimeSettingItem::Lcd
            ? COLOR8_YELLOW
            : COLOR8_WHITE
    );

    std::snprintf(
        line,
        sizeof(line),
        "%c HUD:%s",
        state.selectedItem == RuntimeSettingItem::Hud
            ? '>'
            : ' ',
        runtimeHudViewText(state.hudView)
    );
    drawText(
        framebuffer,
        2,
        30,
        line,
        state.selectedItem == RuntimeSettingItem::Hud
            ? COLOR8_YELLOW
            : COLOR8_WHITE
    );

    std::snprintf(
        line,
        sizeof(line),
        "%c RD:%d",
        state.selectedItem == RuntimeSettingItem::RenderDistance
            ? '>'
            : ' ',
        game.renderSettings.renderDistanceChunks
    );
    drawText(
        framebuffer,
        2,
        42,
        line,
        state.selectedItem == RuntimeSettingItem::RenderDistance
            ? COLOR8_YELLOW
            : COLOR8_WHITE
    );

    std::snprintf(
        line,
        sizeof(line),
        "%c BENCH:%s",
        state.selectedItem == RuntimeSettingItem::Benchmark
            ? '>'
            : ' ',
        game.debug.benchmarkMode ? "ON" : "OFF"
    );
    drawText(
        framebuffer,
        2,
        54,
        line,
        state.selectedItem == RuntimeSettingItem::Benchmark
            ? COLOR8_YELLOW
            : COLOR8_WHITE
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
