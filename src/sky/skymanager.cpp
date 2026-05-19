#include "skymanager.hpp"

void skymanager_structure::initialize()
{
    sun.initialize(day_length);
    moon.initialize(day_length);
}

void skymanager_structure::update(float dt, vec3 const& camera_position)
{
    time_of_day += dt * day_length / 24.0f; // Advance time of day based on day_length
    if (time_of_day >= 24.0f)
        time_of_day -= 24.0f; // Wrap around to stay within [0, 24]
    
    sun.update(dt, camera_position);
    moon.update(dt, camera_position);
}

void skymanager_structure::draw(cgp::environment_generic_structure const& environment)
{
    cgp::draw(sun.drawable, environment);
    cgp::draw(moon.drawable, environment);
}