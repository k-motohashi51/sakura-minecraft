#include "world.hpp"


static int getChunkIndex(
    int chunkX,
    int chunkZ)
{
    return
        chunkX +
        chunkZ * WORLD_CHUNKS_X;
}

static uint8_t calculateVisibleFaces(
    const World& world,
    int x,
    int y,
    int z)
{
    if (getBlock(world, x, y, z) == BlockType::Air) {
        return 0;
    }

    uint8_t faces = 0;

    if (getBlock(world, x, y, z - 1) == BlockType::Air) {
        faces |= FACE_NEG_Z;
    }

    if (getBlock(world, x, y, z + 1) == BlockType::Air) {
        faces |= FACE_POS_Z;
    }

    if (getBlock(world, x - 1, y, z) == BlockType::Air) {
        faces |= FACE_NEG_X;
    }

    if (getBlock(world, x + 1, y, z) == BlockType::Air) {
        faces |= FACE_POS_X;
    }

    if (getBlock(world, x, y - 1, z) == BlockType::Air) {
        faces |= FACE_NEG_Y;
    }

    if (getBlock(world, x, y + 1, z) == BlockType::Air) {
        faces |= FACE_POS_Y;
    }

    return faces;
}

static void updateVisibleFacesAt(
    World& world,
    int x,
    int y,
    int z)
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
            chunkX +
            chunkZ * WORLD_CHUNKS_X
        ];

    setChunkVisibleFaces(
        chunk,
        localX,
        y,
        localZ,
        calculateVisibleFaces(
            world,
            x,
            y,
            z
        )
    );
}

static void updateVisibleFacesAround(
    World& world,
    int x,
    int y,
    int z)
{
    updateVisibleFacesAt(world, x,     y,     z);

    updateVisibleFacesAt(world, x - 1, y,     z);
    updateVisibleFacesAt(world, x + 1, y,     z);

    updateVisibleFacesAt(world, x,     y - 1, z);
    updateVisibleFacesAt(world, x,     y + 1, z);

    updateVisibleFacesAt(world, x,     y,     z - 1);
    updateVisibleFacesAt(world, x,     y,     z + 1);
}

static void setBlockRaw(
    World& world,
    int x,
    int y,
    int z,
    BlockType block)
{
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

    setBlockRaw(
        world,
        x,
        y,
        z,
        block
    );

    updateVisibleFacesAround(
        world,
        x,
        y,
        z
    );
}

static void rebuildVisibleFaces(
    World& world)
{
    for (int y = 0; y < WORLD_Y; ++y) {
        for (int z = 0; z < WORLD_Z; ++z) {
            for (int x = 0; x < WORLD_X; ++x) {

                updateVisibleFacesAt(
                    world,
                    x,
                    y,
                    z
                );
            }
        }
    }
}

void generateWorld(World& world)
{
    // 全部Air
    for (int y = 0; y < WORLD_Y; ++y) {
        for (int z = 0; z < WORLD_Z; ++z) {
            for (int x = 0; x < WORLD_X; ++x) {

                setBlockRaw(
                    world,
                    x,
                    y,
                    z,
                    BlockType::Air
                );
            }
        }
    }

    // 平らな地面
    for (int z = 0; z < WORLD_Z; ++z) {
        for (int x = 0; x < WORLD_X; ++x) {

            setBlockRaw(
                world,
                x,
                0,
                z,
                BlockType::Stone
            );

            setBlockRaw(
                world,
                x,
                1,
                z,
                BlockType::Dirt
            );

            setBlockRaw(
                world,
                x,
                2,
                z,
                BlockType::Dirt
            );

            setBlockRaw(
                world,
                x,
                3,
                z,
                BlockType::Grass
            );
        }
    }

    // 完成した地形に対して1回だけ構築
    rebuildVisibleFaces(world);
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