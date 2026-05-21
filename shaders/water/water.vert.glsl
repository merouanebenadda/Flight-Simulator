#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;
layout(location = 3) in vec2 uv;

out struct fragment_data
{
    vec3 position; // world-space position
    vec3 normal;   // world-space normal
    vec3 color;    // vertex color (ignored)
    vec2 uv;
} fragment;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 world_pos = model * vec4(position, 1.0);
    fragment.position = world_pos.xyz;
    fragment.normal = mat3(transpose(inverse(model))) * normal; // correct normal for non-uniform scaling
    fragment.color = color;
    fragment.uv = uv;

    gl_Position = projection * view * world_pos;
}