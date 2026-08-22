// game_hud.hpp

#pragma once

#include "color8.hpp"

struct GameState;

void renderGameHud(
    const GameState& game,
    Color8* framebuffer
);
