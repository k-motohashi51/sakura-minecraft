#include "game_hud.hpp"

#include "game.hpp"
#include "graphics.hpp"
#include "block_color.hpp"


void renderGameHud(
    const GameState& game,
    Color8* framebuffer)
{
    // -------------------------
    // Crosshair
    // -------------------------

    const int centerX = GAME_WIDTH / 2;
    const int centerY = GAME_HEIGHT / 2;

    const Color8 crosshairColor =
        game.interaction.target.valid
            ? COLOR8_YELLOW
            : COLOR8_WHITE;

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

    // -------------------------
    // Hotbar
    // -------------------------

    static constexpr BlockType HOTBAR_BLOCKS[3] = {
        BlockType::Grass,
        BlockType::Dirt,
        BlockType::Stone
    };

    constexpr int SLOT_SIZE = 12;
    constexpr int SLOT_GAP = 2;
    constexpr int SLOT_COUNT = 3;

    constexpr int HOTBAR_WIDTH =
        SLOT_SIZE * SLOT_COUNT + SLOT_GAP * (SLOT_COUNT - 1);

    const int hotbarX = (GAME_WIDTH - HOTBAR_WIDTH) / 2;
    const int hotbarY = GAME_HEIGHT - SLOT_SIZE - 2;

    for (int i = 0; i < SLOT_COUNT; ++i) {
        const int slotX = hotbarX + i * (SLOT_SIZE + SLOT_GAP);

        const Color8 borderColor =
            HOTBAR_BLOCKS[i] == game.interaction.selectedBlock
                ? COLOR8_YELLOW
                : COLOR8_DARK_GRAY;

        drawRect(
            framebuffer,
            slotX,
            hotbarY,
            SLOT_SIZE,
            SLOT_SIZE,
            borderColor
        );

        drawRect(
            framebuffer,
            slotX + 1,
            hotbarY + 1,
            SLOT_SIZE - 2,
            SLOT_SIZE - 2,
            getBlockBaseColor(HOTBAR_BLOCKS[i])
        );
    }
}
