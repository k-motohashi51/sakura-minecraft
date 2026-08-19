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

// 露出面のキャッシュ
constexpr uint8_t FACE_NEG_Z = 1u << 0;
constexpr uint8_t FACE_POS_Z = 1u << 1;
constexpr uint8_t FACE_NEG_X = 1u << 2;
constexpr uint8_t FACE_POS_X = 1u << 3;
constexpr uint8_t FACE_NEG_Y = 1u << 4;
constexpr uint8_t FACE_POS_Y = 1u << 5;

constexpr int CHUNK_VOLUME =
    CHUNK_X *
    CHUNK_Y *
    CHUNK_Z;

struct Chunk
{
    BlockType blocks[CHUNK_VOLUME]{};

    // 各ブロックについて、外から見える面を6bitで保持
    uint8_t visibleFaces[CHUNK_VOLUME]{};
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

uint8_t getChunkVisibleFaces(
    const Chunk& chunk,
    int x,
    int y,
    int z
);

void setChunkVisibleFaces(
    Chunk& chunk,
    int x,
    int y,
    int z,
    uint8_t faces
);