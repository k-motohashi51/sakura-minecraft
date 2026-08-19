#pragma once

#include <cstdint>

#include "math3d.hpp"
#include "world.hpp"

struct Camera3D
{
    Vec3 position;

    float yaw;
    float pitch;
};

void renderVoxelWorld(
    const World& world,
    const Camera3D& camera,
    uint32_t* framebuffer
);
