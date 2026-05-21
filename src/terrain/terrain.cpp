
#include "terrain.hpp"

using namespace cgp;


float terrain_structure::to_world(float u) const{
    return (u - 0.5f) * length;
}

float terrain_structure::to_normalized(float x) const
{
    return x / length + 0.5f;
}

/*
Terrain is an island with a gaussian shape, and some noise on top representing mountains.
*/
float terrain_structure::evaluate_height(float x, float y) const
{
    // Set the terrain to have a gaussian shape
    float d2 = x*x + y*y;
    float z = exp(-d2 / 100.0f);

    if (d2 > 10000.0f) // Set a limit to the terrain height
        return -5.0f;

    // Mountains generation
    float land_level = 1.0f;

    // Mountain centers
    vec2 centers[5] = {
        { 50.0f, 10.0f },
        { -15.0f, 25.0f },
        { 5.0f, -20.0f },
        { -10.0f, -75.0f },
        { 20.0f, -5.0f }
    };

    float mountain_heights[5] = { 3.0f, 4.0f, 2.5f, 3.5f, 4.5f };

    float perlin_attenuation = 0.0f; // Attenuation of the noise with distance to the center
    for (int i = 0; i < 5; ++i) {
        float d_center = norm(vec2(x, y) - centers[i]);
        perlin_attenuation += mountain_heights[i] * exp(-d_center * d_center / 50.0f);
    }

    z = land_level + 10.0f * z + 1.0f * perlin_attenuation * noise_perlin({ x,y }, 4, 0.5f, 2.0f);
    
    return z;
}

float terrain_structure::evaluate_height_normalized(float u, float v) const {
    return evaluate_height(to_world(u), to_world(v));
}

mesh terrain_structure::create_mesh() const
{
    mesh terrain;
    terrain.position.resize(N*N);

    // Fill terrain geometry
    for(int ku=0; ku<N; ++ku)
    {
        for(int kv=0; kv<N; ++kv)
        {
            // Compute local parametric coordinates (u,v) in [0,1]
            float u = ku/(N-1.0f);
            float v = kv/(N-1.0f);

            // Compute the real coordinates (x,y) of the terrain
            float x = to_world(u);
            float y = to_world(v);

            // Compute the surface height function at the given sampled coordinate
            float z = evaluate_height(x, y);

            // Store vertex coordinates
            terrain.position[kv+N*ku] = {x, y, z};
        }
    }

    // Generate triangle organization
    for(int ku=0; ku<N-1; ++ku)
    {
        for(int kv=0; kv<N-1; ++kv)
        {
            unsigned int idx = kv + N*ku;

            uint3 triangle_1 = {idx, idx+1+N, idx+1};
            uint3 triangle_2 = {idx, idx+N, idx+1+N};

            terrain.connectivity.push_back(triangle_1);
            terrain.connectivity.push_back(triangle_2);
        }
    }

        // --- Biome coloring (height + slope) ---
    // After normals are available, compute per-vertex color by blending bands.
    // Adjust thresholds below to taste (units follow your height function).
    float seaLevel  = 0.5f;
    float sandMax   = 1.2f;
    float grassMax  = 4.0f;
    float rockMax   = 8.0f;
    float snowStart = 9.5f;

    auto smoothstep = [](float edge0, float edge1, float x) {
        if (edge1 <= edge0) return 0.0f;
        float t = (x - edge0) / (edge1 - edge0);
        if (t <= 0.0f) return 0.0f;
        if (t >= 1.0f) return 1.0f;
        // cubic smoothstep
        return t * t * (3.0f - 2.0f * t);
    };

    // Ensure normals present and allocate color buffer
    terrain.normal_update();
    terrain.color.resize(terrain.position.size());

    // Define palette
    vec3 color_sea   = vec3(0.05f, 0.15f, 0.40f);
    vec3 color_sand  = vec3(0.76f, 0.70f, 0.50f);
    vec3 color_grass = vec3(0.12f, 0.55f, 0.20f);
    vec3 color_rock  = vec3(0.45f, 0.45f, 0.48f);
    vec3 color_snow  = vec3(0.95f, 0.95f, 0.98f);

    for (size_t k = 0; k < terrain.position.size(); ++k) {
        float h = terrain.position[k].z;             // height
        vec3 n = terrain.normal[k];                  // normal (world-space in this mesh)
        float slope = clamp(1.0f - fabs(n.z), 0.0f, 1.0f); // 0 flat, 1 vertical

        // Band contributors (smooth)
        float w_sea   = 1.0f - smoothstep(seaLevel, seaLevel + 0.5f, h);
        float w_sand  = smoothstep(seaLevel - 0.3f, sandMax, h) * (1.0f - smoothstep(sandMax, sandMax + 1.0f, h));
        float w_grass = smoothstep(sandMax - 0.5f, grassMax, h) * (1.0f - smoothstep(grassMax, grassMax + 2.0f, h));
        float w_rock  = smoothstep(grassMax, rockMax, h);
        float w_snow  = smoothstep(snowStart, snowStart + 4.0f, h);

        // slope bias: prefer rock on steep slopes
        w_rock += slope * 0.7f;
        // tiny slope bias for snow on very steep high peaks
        w_snow += slope * 0.2f * smoothstep(rockMax - 2.0f, rockMax + 2.0f, h);

        // normalize weights
        float sum = w_sea + w_sand + w_grass + w_rock + w_snow;
        if (sum <= 1e-6f) {
            // fallback: grass
            terrain.color[k] = color_grass;
            continue;
        }
        w_sea  /= sum;
        w_sand /= sum;
        w_grass/= sum;
        w_rock /= sum;
        w_snow /= sum;

        // final color
        vec3 col = w_sea * color_sea
                 + w_sand * color_sand
                 + w_grass * color_grass
                 + w_rock * color_rock
                 + w_snow * color_snow;

        // Add a tiny procedural tint/noise to avoid banding
        float tint = 0.02f * (noise_perlin(vec2(terrain.position[k].x * 0.1f, terrain.position[k].y * 0.1f)));
        terrain.color[k] = clamp(col + vec3{tint, tint, tint}, vec3{0.0f, 0.0f, 0.0f}, vec3{1.0f, 1.0f, 1.0f});
    }
    // --- end biome coloring ---

    terrain.fill_empty_field();

    return terrain;
}

std::vector<cgp::vec3> terrain_structure::generate_positions(int N_positions) const{
    // To do
};