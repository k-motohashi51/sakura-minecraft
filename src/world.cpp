#include "world.hpp"

BlockType getBlock(
    const World& world,
    int x,
    int y)
{
    if (x < 0 || x >= WORLD_WIDTH ||
        y < 0 || y >= WORLD_HEIGHT) {
        return BlockType::Air;
    }

    return world.blocks[y * WORLD_WIDTH + x];
}

void setBlock(
    World& world,
    int x,
    int y,
    BlockType block)
{
    if (x < 0 || x >= WORLD_WIDTH ||
        y < 0 || y >= WORLD_HEIGHT) {
        return;
    }

    world.blocks[y * WORLD_WIDTH + x] = block;
}

void generateWorld(World& world)
{
    // まずすべて空気にする
    for (int y = 0; y < WORLD_HEIGHT; ++y) {
        for (int x = 0; x < WORLD_WIDTH; ++x) {
            setBlock(world, x, y, BlockType::Air);
        }
    }

    // 簡単な地面
    for (int x = 0; x < WORLD_WIDTH; ++x) {
        setBlock(world, x, 11, BlockType::Grass);
        setBlock(world, x, 12, BlockType::Dirt);
        setBlock(world, x, 13, BlockType::Dirt);
        setBlock(world, x, 14, BlockType::Stone);
    }
}

bool isSolid(BlockType block)
{
    switch (block) {
    case BlockType::Grass:
    case BlockType::Dirt:
    case BlockType::Stone:
        return true;

    case BlockType::Air:
    default:
        return false;
    }
}