#include <cmath>

#include "interaction.hpp"
#include "game.hpp"
#include "player.hpp"


static BlockTarget raycastBlock(
    const GameState& game)
{
    constexpr float MAX_DISTANCE = 6.0f;
    constexpr float STEP = 0.05f;

    float cosPitch = std::cos(game.pitch);

    float dirX =  std::sin(game.yaw) * cosPitch;
    float dirY = -std::sin(game.pitch);
    float dirZ =  std::cos(game.yaw) * cosPitch;

    int previousX = 0;
    int previousY = 0;
    int previousZ = 0;

    bool hasPreviousAir = false;

    for (float distance = STEP;
         distance <= MAX_DISTANCE;
         distance += STEP) {

        float px = game.cameraX + dirX * distance;
        float py = game.cameraY + dirY * distance;
        float pz = game.cameraZ + dirZ * distance;

        int blockX = static_cast<int>(std::floor(px + 0.5f));
        int blockY = static_cast<int>(std::floor(py + 0.5f));
        int blockZ = static_cast<int>(std::floor(pz + 0.5f));

        BlockType block = getBlock(game.world, blockX, blockY, blockZ);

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

void updateBlockInteraction(
    GameState& game,
    const GamepadState& input)
{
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

}