// interaction.hpp

#pragma once

#include "input.hpp"
#include "chunk.hpp"

struct BlockTarget
{
    bool valid = false;

    // 当たったブロック
    int x = 0;
    int y = 0;
    int z = 0;

    // その1つ手前のAir
    int placeX = 0;
    int placeY = 0;
    int placeZ = 0;
};

struct InteractionState
{
    BlockTarget target{};

    bool breakHeld = false; // 一瞬で壊しすぎて貫通するのを防ぐ
    bool placeHeld = false;

    bool inventoryHeld = false;

    BlockType selectedBlock = BlockType::Grass;
};

struct GameState;

void updateBlockInteraction(
    GameState& game,
    const GamepadState& input
);