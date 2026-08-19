#include <algorithm>
#include <cmath>

#include "player.hpp"
#include "game.hpp"

static constexpr float PLAYER_HALF_WIDTH = 0.30f;
static constexpr float PLAYER_FEET_OFFSET = 1.50f;
static constexpr float PLAYER_HEAD_OFFSET = 0.30f;

bool playerCollidesWithWorld(
    const World& world,
    float cameraX,
    float cameraY,
    float cameraZ)
{
    float playerMinX = cameraX - PLAYER_HALF_WIDTH;
    float playerMaxX = cameraX + PLAYER_HALF_WIDTH;

    float playerMinY = cameraY - PLAYER_FEET_OFFSET;
    float playerMaxY = cameraY + PLAYER_HEAD_OFFSET;

    float playerMinZ = cameraZ - PLAYER_HALF_WIDTH;
    float playerMaxZ = cameraZ + PLAYER_HALF_WIDTH;


    int minBlockX = static_cast<int>(std::floor(playerMinX + 0.5f));
    int maxBlockX = static_cast<int>(std::floor(playerMaxX + 0.5f));

    int minBlockY = static_cast<int>(std::floor(playerMinY + 0.5f));
    int maxBlockY = static_cast<int>(std::floor(playerMaxY + 0.5f));

    int minBlockZ = static_cast<int>(std::floor(playerMinZ + 0.5f));
    int maxBlockZ = static_cast<int>(std::floor(playerMaxZ + 0.5f));


    for (int y = minBlockY; y <= maxBlockY; ++y) {
        for (int z = minBlockZ; z <= maxBlockZ; ++z) {
            for (int x = minBlockX; x <= maxBlockX; ++x) {

                BlockType block = getBlock(world, x, y, z);

                if (!isSolid(block)) {
                    continue;
                }

                float blockMinX = static_cast<float>(x) - 0.5f;
                float blockMaxX = static_cast<float>(x) + 0.5f;

                float blockMinY = static_cast<float>(y) - 0.5f;
                float blockMaxY = static_cast<float>(y) + 0.5f;

                float blockMinZ = static_cast<float>(z) - 0.5f;
                float blockMaxZ = static_cast<float>(z) + 0.5f;

                bool overlapX = playerMaxX > blockMinX && playerMinX < blockMaxX;
                bool overlapY = playerMaxY > blockMinY && playerMinY < blockMaxY;
                bool overlapZ = playerMaxZ > blockMinZ && playerMinZ < blockMaxZ;

                if (overlapX && overlapY && overlapZ) {
                    return true;
                }
            }
        }
    }

    return false;
}

void updatePlayer(
    GameState& game,
    const GamepadState& input,
    float deltaTime)
{
    constexpr float LOOK_SPEED = 2.0f;
    constexpr float MOVE_SPEED = 3.0f;
    constexpr float MAX_PITCH = 1.3f;

    constexpr float GRAVITY = 18.0f;
    constexpr float MAX_FALL_SPEED = 20.0f;
    constexpr float JUMP_SPEED = 7.0f;

    constexpr float CREATIVE_VERTICAL_SPEED = 4.0f;

    // 視点
    game.yaw    += input.lookX * LOOK_SPEED * deltaTime;

    game.pitch  -= input.lookY * LOOK_SPEED * deltaTime;
    game.pitch = std::clamp(game.pitch, -MAX_PITCH, MAX_PITCH);

    // 移動方向
    float forwardX  =  std::sin(game.yaw);
    float forwardZ  =  std::cos(game.yaw);
    float rightX    =  std::cos(game.yaw);
    float rightZ    = -std::sin(game.yaw);

    float moveX =
        (forwardX * input.moveY + rightX   * input.moveX) *
        MOVE_SPEED *
        deltaTime;

    float moveZ =
        (forwardZ * input.moveY + rightZ   * input.moveX) *
        MOVE_SPEED *
        deltaTime;

    // A押下
    bool jumpPressed = input.jump && !game.jumpHeld;

    game.jumpHeld = input.jump;

    // View押下
    bool modeTogglePressed = input.toggleMode && !game.modeToggleHeld;

    game.modeToggleHeld = input.toggleMode;

    // モード切替
    if (modeTogglePressed) {

        if (game.mode == GameMode::Survival) {
            
            game.mode = GameMode::Creative;

            game.velocityY = 0.0f;
            game.onGround = false;

        } else {

            if (!playerCollidesWithWorld(
                    game.world,
                    game.cameraX,
                    game.cameraY,
                    game.cameraZ)) {

                game.mode = GameMode::Survival;

                game.velocityY = 0.0f;
                game.onGround = false;
            }
        }
    }

    // Creative
    if (game.mode == GameMode::Creative) {

        game.cameraX += moveX;
        game.cameraZ += moveZ;

        if (input.jump) {
            game.cameraY += CREATIVE_VERTICAL_SPEED * deltaTime;
        }

        if (input.descend) {
            game.cameraY -= CREATIVE_VERTICAL_SPEED * deltaTime;
        }

        game.velocityY = 0.0f;
        game.onGround = false;

        return;
    }

    // ---- Survival ----

    // X
    float newX =
        game.cameraX + moveX;

    if (!playerCollidesWithWorld(
            game.world,
            newX,
            game.cameraY,
            game.cameraZ)) {

        game.cameraX = newX;
    }

    // Z
    float newZ =
        game.cameraZ + moveZ;

    if (!playerCollidesWithWorld(
            game.world,
            game.cameraX,
            game.cameraY,
            newZ)) {

        game.cameraZ = newZ;
    }

    // ジャンプ
    if (jumpPressed && game.onGround) {

        game.velocityY = JUMP_SPEED;
        game.onGround = false;

    }

    // 重力
    game.velocityY -= GRAVITY * deltaTime;

    game.velocityY = std::max(game.velocityY, -MAX_FALL_SPEED);

    float newY = game.cameraY + game.velocityY * deltaTime;

    if (!playerCollidesWithWorld(
            game.world,
            game.cameraX,
            newY,
            game.cameraZ)) {

        game.cameraY = newY;
        game.onGround = false;

    } else {

        if (game.velocityY < 0.0f) {
            game.onGround = true;
        }

        game.velocityY = 0.0f;
    }
}