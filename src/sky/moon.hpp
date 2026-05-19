#pragma once

#include "cgp/cgp.hpp"
#include "environment.hpp"

struct moon_structure {
    float altitude = 180.0f; // in degrees, range [0, 360]
    float azimuth = 0.0f;     // in degrees, range [0, 360]
    float frequency;

    // Drawable
    cgp::mesh_drawable drawable;

    void initialize(float day_length);
    void update(float dt, vec3 const& camera_position);
};