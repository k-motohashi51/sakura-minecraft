#include "world.hpp"

BlockType getBlock(
    const World& world,
    int x,
    int y,
    int z)
{
    if (x < 0 || x >= WORLD_X ||
        y < 0 || y >= WORLD_Y ||
        z < 0 || z >= WORLD_Z) {
        return BlockType::Air;
    }

    return world.blocks[x + z * WORLD_X + y * WORLD_X * WORLD_Z];
}

void setBlock(
    World& world,
    int x,
    int y,
    int z,
    BlockType block)
{
    if (x < 0 || x >= WORLD_X ||
        y < 0 || y >= WORLD_Y ||
        z < 0 || z >= WORLD_Z) {
        return;
    }

    world.blocks[x + z * WORLD_X + y * WORLD_X * WORLD_Z] = block;
}

void generateWorld(World& world)
{
    // 全部Air
    for (int y = 0; y < WORLD_Y; ++y) {
        for (int z = 0; z < WORLD_Z; ++z) {
            for (int x = 0; x < WORLD_X; ++x) {
                setBlock(world, x, y, z, BlockType::Air);
            }
        }
    }

    // 平らな地面
    for (int z = 0; z < WORLD_Z; ++z) {
        for (int x = 0; x < WORLD_X; ++x) {
            setBlock(world, x, 0, z, BlockType::Stone);
            setBlock(world, x, 1, z, BlockType::Dirt);
            setBlock(world, x, 2, z, BlockType::Dirt);
            setBlock(world, x, 3, z, BlockType::Grass);
        }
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