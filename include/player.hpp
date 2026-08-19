#pragma once

#include "input.hpp"
#include "world.hpp"

struct GameState;

// 指定した位置にプレイヤーを置いたとき、ワールドのブロックと衝突するか
bool playerCollidesWithWorld(
    const World& world,
    float cameraX,
    float cameraY,
    float cameraZ
);

// 視点・移動・物理・ゲームモードを更新
void updatePlayer(
    GameState& game,
    const GamepadState& input,
    float deltaTime
);