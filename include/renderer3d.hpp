#pragma once

#include <cstdint>

#include "math3d.hpp"
#include "world.hpp"
#include "render_settings.hpp"

struct Camera3D
{
    Vec3 position;

    float yaw;
    float pitch;
};

void renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    const RenderSettings& settings,
    uint32_t* framebuffer
);