#pragma once

#include <vector>

#include <cgp/cgp.hpp>

using namespace cgp;

struct UpdateContext {
    vec3 camera_position;
    const input_devices* inputs;
};

class Plane {
public:
    // Physical properties
    float mass = 1000.0f; // in kg
    float length = 15.0f;

    // Spatial coordinates
    vec3 position;
    vec3 forward;
    vec3 up;
    vec3 right;

    // Velocity
    vec3 velocity;
    float pitchRate;
    float yawRate;
    float rollRate;

    // Acceleration
    vec3 acceleration;

    // Engines state
    float right_engine_throttle;
    float left_engine_throttle;

    // Flaps state
    int flaps_mode; // 0: retracted, 1: half, 2: full
    float flaps_position; // angle of the flaps to ensure smooth transition between modes

    // Ailerons state
    float aileron_position;

    // Elevator state
    float elevator_position; 

    // Rudder state
    float rudder_position; 

    // Landing gear state
    bool landing_gear_deployed;

    // Mesh
    mesh_drawable drawable;
    float radius = 0.5f;
    float height = 2.0f;

    // Collision probes (relative positions to the plane's center, in the plane's local frame)
    std::vector<vec3> collision_probes;
    bool plane_crashed = false;

    // Constructor
    Plane() {
        position = {0.0f, 0.0f, 50.0f};
        forward = {1.0f, 0.0f, 0.0f};
        up = {0.0f, 0.0f, 1.0f};
        right = {1.0f, 0.0f, 0.0f};

        velocity = {0.0f, 0.0f, 0.0f};
        acceleration = {0.0f, 0.0f, 0.0f};
        pitchRate = 0.0f;
        yawRate = 0.0f;
        rollRate = 0.0f;

        right_engine_throttle = 0.0f; // Between 0.0 and 1.0
        left_engine_throttle = 0.0f; // Between 0.0 and 1.0

        flaps_mode = 0;
        flaps_position = 0.0f;

        aileron_position = 0.0f;
        elevator_position = 0.0f;
        rudder_position = 0.0f;

        landing_gear_deployed = true;

        // Define collision probes
        collision_probes.push_back({0.0f, 0.0f, -radius}); // Bottom center
        collision_probes.push_back({0.0f, length / 2.0f, 0.0f}); // Nose
        collision_probes.push_back({0.0f, -length / 2.0f, 0.0f}); // Tail
        collision_probes.push_back({radius, 0.0f, 0.0f}); // Right wing
        collision_probes.push_back({-radius, 0.0f, 0.0f}); // Left wing
        collision_probes.push_back({0.0f, -length/2.0f, 1.0f}); // Rudder
    };



    void update(float dt, const UpdateContext& context);
    bool check_collision();
};