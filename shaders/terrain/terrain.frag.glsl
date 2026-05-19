#version 330 core

in struct fragment_data
{
    vec3 position; // world-space position
    vec3 normal;   // world-space normal
    vec3 color;    // vertex color (ignored)
    vec2 uv;
} fragment;

out vec4 FragColor;

// Simple hash-based pseudo random
float rand01(vec2 co){ return fract(sin(dot(co, vec2(12.9898,78.233))) * 43758.5453); }

void main()
{
    float h = fragment.position.z;
    float slope = clamp(1.0 - abs(fragment.normal.z), 0.0, 1.0);

    // thresholds (tweak to match your height scale)
    float seaLevel  = 0.5;
    float sandMax   = 1.2;
    float grassMax  = 4.0;
    float rockMax   = 8.0;
    float snowStart = 9.5;

    // band weights (using GLSL smoothstep)
    float w_sea   = 1.0 - smoothstep(seaLevel, seaLevel + 0.5, h);
    float w_sand  = smoothstep(seaLevel - 0.3, sandMax, h) * (1.0 - smoothstep(sandMax, sandMax + 1.0, h));
    float w_grass = smoothstep(sandMax - 0.5, grassMax, h) * (1.0 - smoothstep(grassMax, grassMax + 2.0, h));
    float w_rock  = smoothstep(grassMax, rockMax, h);
    float w_snow  = smoothstep(snowStart, snowStart + 4.0, h);

    // slope bias
    w_rock += slope * 0.7;
    w_snow += slope * 0.2 * smoothstep(rockMax - 2.0, rockMax + 2.0, h);

    float sum = w_sea + w_sand + w_grass + w_rock + w_snow;
    vec3 col;
    if (sum <= 1e-6) {
        col = vec3(0.12, 0.55, 0.20); // fallback grass
    } else {
        w_sea  /= sum;
        w_sand /= sum;
        w_grass/= sum;
        w_rock /= sum;
        w_snow /= sum;

        vec3 color_sea   = vec3(0.05, 0.15, 0.40);
        vec3 color_sand  = vec3(0.76, 0.70, 0.50);
        vec3 color_grass = vec3(0.12, 0.55, 0.20);
        vec3 color_rock  = vec3(0.45, 0.45, 0.48);
        vec3 color_snow  = vec3(0.95, 0.95, 0.98);

        col = w_sea * color_sea
            + w_sand * color_sand
            + w_grass * color_grass
            + w_rock * color_rock
            + w_snow * color_snow;
    }

    // small procedural tint to avoid banding
    float tint = 0.02 * (rand01(fragment.position.xy * 0.1) - 0.5);
    col = clamp(col + vec3(tint), vec3(0.0), vec3(1.0));

    FragColor = vec4(col, 1.0);
}
