#pragma once

#include <cstdint>

enum class BlockType : uint8_t
{
    Air,
    Grass,
    Dirt,
    Stone
};

constexpr int CHUNK_X = 8;
constexpr int CHUNK_Y = 8;
constexpr int CHUNK_Z = 8;

constexpr int CHUNK_VOLUME =
    CHUNK_X *
    CHUNK_Y *
    CHUNK_Z;

struct Chunk
{
    BlockType blocks[CHUNK_VOLUME]{};
};

BlockType getChunkBlock(
    const Chunk& chunk,
    int x,
    int y,
    int z
);

void setChunkBlock(
    Chunk& chunk,
    int x,
    int y,
    int z,
    BlockType block
);