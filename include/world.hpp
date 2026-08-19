#pragma once

#include "chunk.hpp"

constexpr int WORLD_CHUNKS_X = 3;
constexpr int WORLD_CHUNKS_Z = 3;

constexpr int WORLD_CHUNK_COUNT =
    WORLD_CHUNKS_X *
    WORLD_CHUNKS_Z;

constexpr int WORLD_X =
    CHUNK_X * WORLD_CHUNKS_X;

constexpr int WORLD_Y =
    CHUNK_Y;

constexpr int WORLD_Z =
    CHUNK_Z * WORLD_CHUNKS_Z;

struct World
{
    Chunk chunks[WORLD_CHUNK_COUNT]{};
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