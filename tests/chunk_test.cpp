#include "chunk.hpp"
#include <cstdio>

int main()
{
    Chunk chunk{};
    setChunkBlock(chunk, CHUNK_X - 1, 0, 0, BlockType::Stone);
    setChunkVisibleFaces(chunk, CHUNK_X - 1, 0, 0, FACE_POS_X);
    setChunkBlock(chunk, -1, 0, 0, BlockType::Grass);
    if (getChunkBlock(chunk, CHUNK_X - 1, 0, 0) != BlockType::Stone ||
        getChunkVisibleFaces(chunk, CHUNK_X - 1, 0, 0) != FACE_POS_X ||
        getChunkBlock(chunk, CHUNK_X, 0, 0) != BlockType::Air ||
        getChunkBlock(chunk, 0, 0, 0) != BlockType::Air) {
        std::fputs("Chunk boundary or face lookup failed\n", stderr);
        return 1;
    }
    return 0;
}
