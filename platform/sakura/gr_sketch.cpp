#include <Arduino.h>

#include "framebuffer.hpp"
#include "graphics.hpp"
#include "lcd.hpp"
#include "renderer3d.hpp"
#include "world.hpp"


static World world;


void setup()
{
    lcdInit();

    generateWorld(
        world
    );

    clearScreen(
        framebuffer,
        COLOR8_BACKGROUND
    );

    Camera3D camera{
        {
            4.0f,
            5.0f,
            4.0f
        },
        0.0f,
        0.0f
    };

    RenderSettings settings{};

    settings.renderDistanceChunks = 1;

    renderVoxelWorld(
        world,
        camera,
        settings,
        framebuffer
    );

    lcdPresentFramebuffer2x(
        framebuffer
    );
}


void loop()
{
}