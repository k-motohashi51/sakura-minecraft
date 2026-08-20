#include <Arduino.h>

#include "framebuffer.hpp"
#include "graphics.hpp"
#include "lcd.hpp"
#include "renderer3d.hpp"
#include "world.hpp"
#include "sakura_input.hpp"


static World world;

static Camera3D camera =
{
    {
        12.0f,
        5.0f,
        12.0f
    },
    0.0f,
    0.0f
};

static RenderSettings settings;

static unsigned long previousMs = 0;


void setup()
{
    lcdInit();

    sakuraInputInit();

    generateWorld(
        world
    );

    settings.renderDistanceChunks = 1;

    previousMs = millis();
}


void loop()
{
    unsigned long currentMs =
        millis();

    float deltaTime =
        static_cast<float>(
            currentMs - previousMs
        ) * 0.001f;

    previousMs = currentMs;

    // 長時間停止後などの大ジャンプ防止
    if (deltaTime > 0.25f) {
        deltaTime = 0.25f;
    }

    GamepadState input =
        readSakuraInput();

    constexpr float LOOK_SPEED =
        2.0f;

    constexpr float MAX_PITCH =
        1.3f;

    camera.yaw +=
        input.lookX *
        LOOK_SPEED *
        deltaTime;

    camera.pitch -=
        input.lookY *
        LOOK_SPEED *
        deltaTime;

    if (camera.pitch > MAX_PITCH) {
        camera.pitch = MAX_PITCH;
    }

    if (camera.pitch < -MAX_PITCH) {
        camera.pitch = -MAX_PITCH;
    }

    if (camera.yaw >= TWO_PI) {
        camera.yaw -= TWO_PI;
    }

    clearScreen(
        framebuffer,
        COLOR8_BACKGROUND
    );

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