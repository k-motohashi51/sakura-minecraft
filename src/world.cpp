#include "world.hpp"

static int getChunkIndex(
    int chunkX,
    int chunkZ)
{
    return
        chunkX +
        chunkZ * WORLD_CHUNKS_X;
}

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

    int chunkX = x / CHUNK_X;
    int chunkZ = z / CHUNK_Z;

    int localX = x % CHUNK_X;
    int localZ = z % CHUNK_Z;

    const Chunk& chunk =
        world.chunks[
            getChunkIndex(
                chunkX,
                chunkZ
            )
        ];

    return getChunkBlock(
        chunk,
        localX,
        y,
        localZ
    );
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

    int chunkX = x / CHUNK_X;
    int chunkZ = z / CHUNK_Z;

    int localX = x % CHUNK_X;
    int localZ = z % CHUNK_Z;

    Chunk& chunk =
        world.chunks[
            getChunkIndex(
                chunkX,
                chunkZ
            )
        ];

    setChunkBlock(
        chunk,
        localX,
        y,
        localZ,
        block
    );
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