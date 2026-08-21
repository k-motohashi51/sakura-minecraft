#pragma once

#include <cstdint>

#include "chunk.hpp"
#include "color8.hpp"


struct BlockBaseRgb
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
};


inline BlockBaseRgb getBlockBaseRgb(BlockType block)
{
    switch (block) {

    case BlockType::Grass:
        return BlockBaseRgb{0x40, 0xA0, 0x40};

    case BlockType::Dirt:
        return BlockBaseRgb{0x80, 0x50, 0x20};

    case BlockType::Stone:
        return BlockBaseRgb{0x80, 0x80, 0x80};

    default:
        return BlockBaseRgb{0xFF, 0xFF, 0xFF};
    }
}


inline Color8 getBlockBaseColor(BlockType block)
{
    const BlockBaseRgb color =
        getBlockBaseRgb(block);

    return rgb332(
        color.r,
        color.g,
        color.b
    );
}
