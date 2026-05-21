#include "plane.hpp"
#include "terrain/terrain.hpp"

using namespace cgp;

void Plane::update(float dt, const UpdateContext& context)
{
    if (plane_crashed)
        return;

    if (check_collision()) {
        plane_crashed = true;
        return;
    }

    float throttle_step = 0.5f * dt;
    if (context.inputs->keyboard.is_pressed('z'))
        right_engine_throttle = std::min(right_engine_throttle + throttle_step, 1.0f);
    if (context.inputs->keyboard.is_pressed('s'))
        right_engine_throttle = std::max(right_engine_throttle - throttle_step, 0.0f);

    float pitch_input = 0.0f;
    float roll_input = 0.0f;
    float yaw_input = 0.0f;

    if (context.inputs->keyboard.is_pressed(GLFW_KEY_UP))
        pitch_input += 1.0f;
    if (context.inputs->keyboard.is_pressed(GLFW_KEY_DOWN))
        pitch_input -= 1.0f;
    if (context.inputs->keyboard.is_pressed('d'))
        roll_input += 1.0f;
    if (context.inputs->keyboard.is_pressed('q'))
        roll_input -= 1.0f;
    if (context.inputs->keyboard.is_pressed(GLFW_KEY_LEFT))
        yaw_input += 1.0f;
    if (context.inputs->keyboard.is_pressed(GLFW_KEY_RIGHT))
        yaw_input -= 1.0f;

    float pitch_speed = 1.2f;
    float roll_speed = 1.8f;
    float yaw_assist = 0.8f;

    rotation_transform pitch_rot = rotation_transform::from_axis_angle(right, pitch_speed * pitch_input * dt);
    rotation_transform roll_rot  = rotation_transform::from_axis_angle(forward, roll_speed * roll_input * dt);
    rotation_transform yaw_rot   = rotation_transform::from_axis_angle(up, yaw_input * dt);

    forward = normalize(yaw_rot * pitch_rot * roll_rot * forward);
    up = normalize(yaw_rot * pitch_rot * roll_rot * up);
    right = normalize(cross(forward, up));
    up = normalize(cross(right, forward));

    float target_speed = 5.0f + 30.0f * right_engine_throttle;
    float speed_along_forward = dot(velocity, forward);
    speed_along_forward += (target_speed - speed_along_forward) * 0.5f * dt;

    // Small drag / dampening
    velocity *= (1.0f - 0.2f * dt);
    velocity = speed_along_forward * forward + velocity - dot(velocity, forward) * forward;

    position += velocity * dt;

    drawable.model.translation = position;
    drawable.model.rotation = rotation_transform::from_frame_transform(
        {0.0f, 0.0f, 1.0f},
        {1.0f, 0.0f, 0.0f},
        right,
        forward);
}

bool Plane::check_collision() {
    for (const vec3& probe : collision_probes) {
        vec3 world_probe = position + probe.x * right + probe.y * forward + probe.z * up;
        if (world_probe.z < terrain_structure().evaluate_height(world_probe.x, world_probe.y))
            return true;
    }
    return false;
}