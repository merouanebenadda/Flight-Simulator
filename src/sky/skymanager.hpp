#pragma once

#include "cgp/cgp.hpp"
#include "environment.hpp"
#include "sun.hpp"
#include "moon.hpp"
#include "clouds.hpp"

struct skymanager_structure {
    // Objects
    skybox_drawable skybox;
    sun_structure sun;
    moon_structure moon;
    cloud_manager clouds;

    // Time properties
    float time_of_day = 6.0f; // in hours, range [0, 24]
    float day_length = 60.0f; // duration of a full day in seconds
    bool day_night_cycle_enabled = true;

    void initialize();
    void update(float dt, vec3 const& camera_position);
    void draw_sky(cgp::environment_generic_structure const& environment);
    void draw_clouds(cgp::environment_generic_structure const& environment); // Draw clouds separately after terrain rendering to avoid depth issues
};