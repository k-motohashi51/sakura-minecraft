// game.hpp

#pragma once

#include "color8.hpp"
#include "config.hpp"
#include "input.hpp"
#include "world.hpp"
#include "player.hpp"
#include "interaction.hpp"
#include "debug_hud.hpp"
#include "render_settings.hpp"
#include "renderer3d.hpp"

enum class GameMode : uint8_t
{
    Survival,
    Creative
};

struct GameState
{
    World world{};

    GameMode mode = GameMode::Survival;

    PlayerState player{};
    InteractionState interaction{};
    DebugStats debug{};

    RenderSettings renderSettings{};
};

void gameInit(GameState& game);

void gameUpdate(
    GameState& game,
    const GamepadState& input,
    float deltaTime
);

RenderStats gameRender(
    const GameState& game,
    Color8* framebuffer
);