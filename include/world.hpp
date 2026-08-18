#pragma once

#include <cstdint>

enum class BlockType : uint8_t
{
    Air,
    Grass,
    Dirt,
    Stone
};

constexpr int WORLD_WIDTH  = 20;
constexpr int WORLD_HEIGHT = 15;

struct World
{
    BlockType blocks[WORLD_WIDTH * WORLD_HEIGHT];
};

BlockType getBlock(
    const World& world,
    int x,
    int y
);

void setBlock(
    World& world,
    int x,
    int y,
    BlockType block
);

void generateWorld(World& world);

bool isSolid(BlockType block);