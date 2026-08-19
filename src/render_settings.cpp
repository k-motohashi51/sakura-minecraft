#include <algorithm>

#include "render_settings.hpp"
#include "input.hpp"
#include "world.hpp"

void updateRenderSettings(
    RenderSettings& settings,
    const GamepadState& input)
{
    bool decreasePressed =
        input.renderDistanceDown &&
        !settings.decreaseHeld;

    bool increasePressed =
        input.renderDistanceUp &&
        !settings.increaseHeld;

    settings.decreaseHeld =
        input.renderDistanceDown;

    settings.increaseHeld =
        input.renderDistanceUp;

    constexpr int MAX_DISTANCE =
        (
            WORLD_CHUNKS_X > WORLD_CHUNKS_Z
                ? WORLD_CHUNKS_X
                : WORLD_CHUNKS_Z
        ) - 1;

    if (decreasePressed) {
        settings.renderDistanceChunks =
            std::max(
                0,
                settings.renderDistanceChunks - 1
            );
    }

    if (increasePressed) {
        settings.renderDistanceChunks =
            std::min(
                MAX_DISTANCE,
                settings.renderDistanceChunks + 1
            );
    }
}