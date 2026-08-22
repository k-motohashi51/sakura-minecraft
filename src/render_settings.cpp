#include <algorithm>

#include "render_settings.hpp"
#include "input.hpp"
#include "world.hpp"

int getMaxRenderDistanceChunks()
{
    return
        (
            WORLD_CHUNKS_X > WORLD_CHUNKS_Z
                ? WORLD_CHUNKS_X
                : WORLD_CHUNKS_Z
        ) - 1;
}

void setRenderDistanceChunks(
    RenderSettings& settings,
    int value)
{
    settings.renderDistanceChunks =
        std::max(
            0,
            std::min(
                getMaxRenderDistanceChunks(),
                value
            )
        );
}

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

    if (decreasePressed) {
        setRenderDistanceChunks(
            settings,
            settings.renderDistanceChunks - 1
        );
    }

    if (increasePressed) {
        setRenderDistanceChunks(
            settings,
            settings.renderDistanceChunks + 1
        );
    }
}
