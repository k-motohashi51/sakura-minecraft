// interaction.hpp

#pragma once

#include "input.hpp"

struct GameState;

void updateBlockInteraction(
    GameState& game,
    const GamepadState& input
);