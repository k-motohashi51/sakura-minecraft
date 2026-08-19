#pragma once

#include "input.hpp"
#include "world.hpp"

struct PlayerState
{
    float x = 4.0f;
    float y = 5.0f;
    float z = 4.0f;

    float velocityY = 0.0f;

    float yaw = 0.0f;
    float pitch = 0.0f;

    bool onGround = false;

    bool jumpHeld = false;
    bool modeToggleHeld = false;
};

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