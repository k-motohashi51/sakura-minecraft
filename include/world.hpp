#pragma once

#include <cstdint>

enum class BlockType : uint8_t
{
    Air,
    Grass,
    Dirt,
    Stone
};

constexpr int WORLD_X = 8;
constexpr int WORLD_Y = 4;
constexpr int WORLD_Z = 8;

struct World
{
    BlockType blocks[
        WORLD_X *
        WORLD_Y *
        WORLD_Z
    ];
};

BlockType getBlock(
    const World& world,
    int x,
    int y,
    int z
);

void setBlock(
    World& world,
    int x,
    int y,
    int z,
    BlockType block
);

void generateWorld(World& world);

bool isSolid(BlockType block);