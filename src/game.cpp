// game.cpp

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "game.hpp"
#include "graphics.hpp"
#include "renderer3d.hpp"

static constexpr float PLAYER_HALF_WIDTH = 0.30f;
static constexpr float PLAYER_FEET_OFFSET = 1.50f;  // カメラ（目）から足まで
static constexpr float PLAYER_HEAD_OFFSET = 0.30f;  // カメラ（目）から頭頂部まで

static bool playerCollidesWithWorld(
    const World& world,
    float cameraX,
    float cameraY,
    float cameraZ)
{
    // プレイヤーのAABB
    float playerMinX =
        cameraX - PLAYER_HALF_WIDTH;

    float playerMaxX =
        cameraX + PLAYER_HALF_WIDTH;

    float playerMinY =
        cameraY - PLAYER_FEET_OFFSET;

    float playerMaxY =
        cameraY + PLAYER_HEAD_OFFSET;

    float playerMinZ =
        cameraZ - PLAYER_HALF_WIDTH;

    float playerMaxZ =
        cameraZ + PLAYER_HALF_WIDTH;

    // プレイヤー周辺にある可能性のある
    // ブロック座標を求める
    int minBlockX =
        static_cast<int>(
            std::floor(playerMinX + 0.5f)
        );

    int maxBlockX =
        static_cast<int>(
            std::floor(playerMaxX + 0.5f)
        );

    int minBlockY =
        static_cast<int>(
            std::floor(playerMinY + 0.5f)
        );

    int maxBlockY =
        static_cast<int>(
            std::floor(playerMaxY + 0.5f)
        );

    int minBlockZ =
        static_cast<int>(
            std::floor(playerMinZ + 0.5f)
        );

    int maxBlockZ =
        static_cast<int>(
            std::floor(playerMaxZ + 0.5f)
        );

    for (int y = minBlockY; y <= maxBlockY; ++y) {
        for (int z = minBlockZ; z <= maxBlockZ; ++z) {
            for (int x = minBlockX; x <= maxBlockX; ++x) {

                BlockType block =
                    getBlock(
                        world,
                        x,
                        y,
                        z
                    );

                if (!isSolid(block)) {
                    continue;
                }

                // ブロックは整数座標を中心として
                // ±0.5の立方体
                float blockMinX =
                    static_cast<float>(x) - 0.5f;

                float blockMaxX =
                    static_cast<float>(x) + 0.5f;

                float blockMinY =
                    static_cast<float>(y) - 0.5f;

                float blockMaxY =
                    static_cast<float>(y) + 0.5f;

                float blockMinZ =
                    static_cast<float>(z) - 0.5f;

                float blockMaxZ =
                    static_cast<float>(z) + 0.5f;

                bool overlapX =
                    playerMaxX > blockMinX &&
                    playerMinX < blockMaxX;

                bool overlapY =
                    playerMaxY > blockMinY &&
                    playerMinY < blockMaxY;

                bool overlapZ =
                    playerMaxZ > blockMinZ &&
                    playerMinZ < blockMaxZ;

                if (overlapX &&
                    overlapY &&
                    overlapZ) {
                    return true;
                }
            }
        }
    }

    return false;
}

static BlockTarget raycastBlock(
    const GameState& game)
{
    constexpr float MAX_DISTANCE = 6.0f;
    constexpr float STEP = 0.05f;

    float cosPitch = std::cos(game.pitch);

    float dirX =
        std::sin(game.yaw) * cosPitch;

    float dirY =
        -std::sin(game.pitch);

    float dirZ =
        std::cos(game.yaw) * cosPitch;

    int previousX = 0;
    int previousY = 0;
    int previousZ = 0;

    bool hasPreviousAir = false;

    for (float distance = STEP;
         distance <= MAX_DISTANCE;
         distance += STEP) {

        float px =
            game.cameraX +
            dirX * distance;

        float py =
            game.cameraY +
            dirY * distance;

        float pz =
            game.cameraZ +
            dirZ * distance;

        int blockX =
            static_cast<int>(
                std::floor(px + 0.5f)
            );

        int blockY =
            static_cast<int>(
                std::floor(py + 0.5f)
            );

        int blockZ =
            static_cast<int>(
                std::floor(pz + 0.5f)
            );

        BlockType block =
            getBlock(
                game.world,
                blockX,
                blockY,
                blockZ
            );

        if (isSolid(block)) {

            BlockTarget result{};

            result.valid = true;

            result.x = blockX;
            result.y = blockY;
            result.z = blockZ;

            if (hasPreviousAir) {
                result.placeX = previousX;
                result.placeY = previousY;
                result.placeZ = previousZ;
            } else {
                result.valid = false;
            }

            return result;
        }

        // 今いる場所はAirなので、
        // 次にブロックへ当たったときの設置候補にする
        previousX = blockX;
        previousY = blockY;
        previousZ = blockZ;

        hasPreviousAir = true;
    }

    return {};
}

void gameInit(GameState& game)
{
    generateWorld(game.world);
}

void gameUpdate(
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
    game.yaw +=
        input.lookX *
        LOOK_SPEED *
        deltaTime;

    game.pitch -=
        input.lookY *
        LOOK_SPEED *
        deltaTime;

    game.pitch = std::clamp(
        game.pitch,
        -MAX_PITCH,
        MAX_PITCH
    );

    // 移動方向
    float forwardX =
        std::sin(game.yaw);

    float forwardZ =
        std::cos(game.yaw);

    float rightX =
        std::cos(game.yaw);

    float rightZ =
        -std::sin(game.yaw);

    // 移動量
    float moveX =
        (
            forwardX * input.moveY +
            rightX   * input.moveX
        ) *
        MOVE_SPEED *
        deltaTime;

    float moveZ =
        (
            forwardZ * input.moveY +
            rightZ   * input.moveX
        ) *
        MOVE_SPEED *
        deltaTime;

    bool jumpPressed = input.jump && !game.jumpHeld;
    game.jumpHeld = input.jump;

    bool modeTogglePressed = input.toggleMode && !game.modeToggleHeld;
    game.modeToggleHeld = input.toggleMode;

    if (modeTogglePressed) {

        if (game.mode == GameMode::Survival) {

            game.mode = GameMode::Creative;

            game.velocityY = 0.0f;
            game.onGround = false;

        } else {

            // ブロック内部にいる場合は
            // Survivalへ戻さない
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

    // モード別移動
    if (game.mode == GameMode::Creative) {

        // Creativeでは衝突・重力なし
        game.cameraX += moveX;
        game.cameraZ += moveZ;

        // A: 上昇
        if (input.jump) {
            game.cameraY +=
                CREATIVE_VERTICAL_SPEED *
                deltaTime;
        }

        // B: 下降
        if (input.descend) {
            game.cameraY -=
                CREATIVE_VERTICAL_SPEED *
                deltaTime;
        }

        game.velocityY = 0.0f;
        game.onGround = false;

    } else {

        // ---- X方向 ----

        float newX =
            game.cameraX + moveX;

        if (!playerCollidesWithWorld(
                game.world,
                newX,
                game.cameraY,
                game.cameraZ)) {

            game.cameraX = newX;
        }

        // ---- Z方向 ----

        float newZ =
            game.cameraZ + moveZ;

        if (!playerCollidesWithWorld(
                game.world,
                game.cameraX,
                game.cameraY,
                newZ)) {

            game.cameraZ = newZ;
        }

        // ---- ジャンプ ----

        if (jumpPressed &&
            game.onGround) {

            game.velocityY = JUMP_SPEED;
            game.onGround = false;
        }

        // ---- Y方向（重力） ----

        game.velocityY -=
            GRAVITY * deltaTime;

        game.velocityY =
            std::max(
                game.velocityY,
                -MAX_FALL_SPEED
            );

        float newY =
            game.cameraY +
            game.velocityY * deltaTime;

        if (!playerCollidesWithWorld(
                game.world,
                game.cameraX,
                newY,
                game.cameraZ)) {

            // 衝突しないので落下
            game.cameraY = newY;
            game.onGround = false;

        } else {

            // 下向きに移動中なら着地
            if (game.velocityY < 0.0f) {
                game.onGround = true;
            }

            // 地面にぶつかったので落下停止
            game.velocityY = 0.0f;
        }
    }

    // ブロック選択
    game.target =
        raycastBlock(game);

    // RT
    bool breakPressed =
        input.breakBlock &&
        !game.breakHeld;

    game.breakHeld =
        input.breakBlock;

    // LT
    bool placePressed =
        input.placeBlock &&
        !game.placeHeld;

    game.placeHeld =
        input.placeBlock;

    // 破壊
    if (breakPressed &&
        game.target.valid) {

        setBlock(
            game.world,
            game.target.x,
            game.target.y,
            game.target.z,
            BlockType::Air
        );

        game.target =
            raycastBlock(game);
    }

    // 設置、自分埋め込み対策
    if (placePressed &&
        game.target.valid) {

        int placeX = game.target.placeX;
        int placeY = game.target.placeY;
        int placeZ = game.target.placeZ;

        setBlock(
            game.world,
            placeX,
            placeY,
            placeZ,
            BlockType::Grass
        );

        // Survivalで自分自身と重なったら
        // 設置を取り消す
        if (game.mode == GameMode::Survival &&
            playerCollidesWithWorld(
                game.world,
                game.cameraX,
                game.cameraY,
                game.cameraZ)) {

            setBlock(
                game.world,
                placeX,
                placeY,
                placeZ,
                BlockType::Air
            );
        }

        game.target =
            raycastBlock(game);
    }

    // fps表示用
    game.fpsTime += deltaTime;
    ++game.fpsFrames;

    if (game.fpsTime >= 0.5f) {

        game.fps =
            static_cast<int>(
                game.fpsFrames /
                game.fpsTime +
                0.5f
            );

        game.fpsTime = 0.0f;
        game.fpsFrames = 0;
    }
}

void gameRender(
    const GameState& game,
    uint32_t* framebuffer)
{
    clearScreen(
        framebuffer,
        0x202020
    );

    Camera3D camera{
        {
            game.cameraX,
            game.cameraY,
            game.cameraZ
        },
        game.yaw,
        game.pitch
    };

    renderVoxelWorld(
        game.world,
        camera,
        framebuffer
    );

    int centerX = GAME_WIDTH / 2;
    int centerY = GAME_HEIGHT / 2;

    // ブロックを狙っていれば黄色
    // 何もなければ白
    uint32_t crosshairColor =
        game.target.valid
            ? 0xFFFF00
            : 0xFFFFFF;

    drawLine(
        framebuffer,
        centerX - 2,
        centerY,
        centerX + 2,
        centerY,
        crosshairColor
    );

    drawLine(
        framebuffer,
        centerX,
        centerY - 2,
        centerX,
        centerY + 2,
        crosshairColor
    );

    char buffer[64];

    // モード表示
    const char* modeText =
        game.mode == GameMode::Creative
            ? "MODE:CREATIVE"
            : "MODE:SURVIVAL";

    drawText(
        framebuffer,
        2,
        2,
        modeText,
        0xFFFFFF
    );

    // 座標表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "X:%.1f Y:%.1f Z:%.1f",
        static_cast<double>(game.cameraX),
        static_cast<double>(game.cameraY),
        static_cast<double>(game.cameraZ)
    );

    drawText(
        framebuffer,
        2,
        10,
        buffer,
        0xFFFFFF
    );

    // FPS表示
    std::snprintf(
        buffer,
        sizeof(buffer),
        "FPS:%d",
        game.fps
    );

    drawText(
        framebuffer,
        2,
        18,
        buffer,
        0xFFFFFF
    );
}