#pragma once

#include "cgp/cgp.hpp"
#include "environment.hpp"
#include "sun.hpp"
#include "moon.hpp"

struct skymanager_structure {
    sun_structure sun;
    moon_structure moon;

    float time_of_day = 0.0f; // in hours, range [0, 24]
    float day_length = 60.0f; // duration of a full day in seconds

    void initialize();
    void update(float dt, vec3 const& camera_position);
    void draw(cgp::environment_generic_structure const& environment);
};