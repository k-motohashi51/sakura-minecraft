#pragma once

#include "chunk.hpp"

// 今回はまだ「World = 1 Chunk」。
// renderer3d.cppを変更せず移行するための一時的な定義。
constexpr int WORLD_X = CHUNK_X;
constexpr int WORLD_Y = CHUNK_Y;
constexpr int WORLD_Z = CHUNK_Z;


struct World
{
    Chunk chunk{};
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