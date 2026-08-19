#include "chunk.hpp"

static int getBlockIndex(
    int x,
    int y,
    int z)
{
    return
        x +
        z * CHUNK_X +
        y * CHUNK_X * CHUNK_Z;
}

BlockType getChunkBlock(
    const Chunk& chunk,
    int x,
    int y,
    int z)
{
    if (x < 0 || x >= CHUNK_X ||
        y < 0 || y >= CHUNK_Y ||
        z < 0 || z >= CHUNK_Z) {

        return BlockType::Air;
    }

    return
        chunk.blocks[
            getBlockIndex(x, y, z)
        ];
}

void setChunkBlock(
    Chunk& chunk,
    int x,
    int y,
    int z,
    BlockType block)
{
    if (x < 0 || x >= CHUNK_X ||
        y < 0 || y >= CHUNK_Y ||
        z < 0 || z >= CHUNK_Z) {

        return;
    }

    chunk.blocks[
        getBlockIndex(x, y, z)
    ] = block;
}

uint8_t getChunkVisibleFaces(
    const Chunk& chunk,
    int x,
    int y,
    int z)
{
    if (x < 0 || x >= CHUNK_X ||
        y < 0 || y >= CHUNK_Y ||
        z < 0 || z >= CHUNK_Z) {

        return 0;
    }

    return chunk.visibleFaces[
        getBlockIndex(x, y, z)
    ];
}

void setChunkVisibleFaces(
    Chunk& chunk,
    int x,
    int y,
    int z,
    uint8_t faces)
{
    if (x < 0 || x >= CHUNK_X ||
        y < 0 || y >= CHUNK_Y ||
        z < 0 || z >= CHUNK_Z) {

        return;
    }

    chunk.visibleFaces[
        getBlockIndex(x, y, z)
    ] = faces;
}