#include <cmath>

#include "interaction.hpp"
#include "game.hpp"
#include "player.hpp"


static BlockTarget raycastBlock(
    const GameState& game)
{
    constexpr float MAX_DISTANCE = 6.0f;
    constexpr float STEP = 0.05f;

    float cosPitch = std::cos(game.player.pitch);

    float dirX =  std::sin(game.player.yaw) * cosPitch;
    float dirY = -std::sin(game.player.pitch);
    float dirZ =  std::cos(game.player.yaw) * cosPitch;

    int previousX = 0;
    int previousY = 0;
    int previousZ = 0;

    bool hasPreviousAir = false;

    for (float distance = STEP;
         distance <= MAX_DISTANCE;
         distance += STEP) {

        float px = game.player.x + dirX * distance;
        float py = game.player.y + dirY * distance;
        float pz = game.player.z + dirZ * distance;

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
    game.interaction.target =
        raycastBlock(game);

    const bool inventoryPressed =
        input.inventory && !game.interaction.inventoryHeld;

    game.interaction.inventoryHeld = input.inventory;

    if (inventoryPressed) {

        switch (game.interaction.selectedBlock) {

        case BlockType::Grass:
            game.interaction.selectedBlock = BlockType::Dirt;
            break;

        case BlockType::Dirt:
            game.interaction.selectedBlock = BlockType::Stone;
            break;

        default:
            game.interaction.selectedBlock = BlockType::Grass;
            break;

        }

    }

    // RT
    bool breakPressed =
        input.breakBlock &&
        !game.interaction.breakHeld;

    game.interaction.breakHeld =
        input.breakBlock;

    // LT
    bool placePressed =
        input.placeBlock &&
        !game.interaction.placeHeld;

    game.interaction.placeHeld =
        input.placeBlock;

    // 破壊
    if (breakPressed &&
        game.interaction.target.valid) {

        setBlock(
            game.world,
            game.interaction.target.x,
            game.interaction.target.y,
            game.interaction.target.z,
            BlockType::Air
        );

        game.interaction.target =
            raycastBlock(game);
    }

    // 設置、自分埋め込み対策
    if (placePressed &&
        game.interaction.target.valid) {

        int placeX = game.interaction.target.placeX;
        int placeY = game.interaction.target.placeY;
        int placeZ = game.interaction.target.placeZ;

        setBlock(
            game.world,
            placeX,
            placeY,
            placeZ,
            game.interaction.selectedBlock
        );

        // Survivalで自分自身と重なったら
        // 設置を取り消す
        if (game.mode == GameMode::Survival &&
            playerCollidesWithWorld(
                game.world,
                game.player.x,
                game.player.y,
                game.player.z)) {

            setBlock(
                game.world,
                placeX,
                placeY,
                placeZ,
                BlockType::Air
            );
        }

        game.interaction.target =
            raycastBlock(game);
    }

}