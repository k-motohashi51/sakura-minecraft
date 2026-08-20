#include <Arduino.h>

#include "framebuffer.hpp"
#include "graphics.hpp"
#include "lcd.hpp"
#include "renderer3d.hpp"
#include "world.hpp"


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

    // 自動でゆっくり回転
    camera.yaw +=
        0.5f *
        deltaTime;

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