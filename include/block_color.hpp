#pragma once

#include "chunk.hpp"
#include "color8.hpp"

constexpr Color8 getBlockBaseColor(BlockType block)
{
    switch (block) {

    case BlockType::Grass:
        return rgb332(0x40, 0xA0, 0x40);

    case BlockType::Dirt:
        return rgb332(0x80, 0x50, 0x20);

    case BlockType::Stone:
        return rgb332(0x80, 0x80, 0x80);

    default:
        return COLOR8_WHITE;
    }
}