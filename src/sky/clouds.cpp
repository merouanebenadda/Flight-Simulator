#include <vector>
#include <random>

#include "clouds.hpp"
#include "environment.hpp"

void cloud_manager::initialize(int N_clouds) {
    // Initialize cloud texture (billboard)
    drawable.initialize_data_on_gpu(mesh_primitive_quadrangle());
    drawable.texture.load_and_initialize_texture_2d_on_gpu(project::path + "assets/clouds/cloud53.png", GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);

    // Initialize cloud instances with random positions, scales, and alpha values
    std::random_device rd;  // Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); // Standard mersenne_twister_engine seeded with rd()

    clouds.resize(N_clouds);
    for (cloud_instance& cloud : clouds) {
        cloud.position = vec3{
            std::uniform_real_distribution<float>(-200.0f, 200.0f)(gen),
            std::uniform_real_distribution<float>(-200.0f, 200.0f)(gen),
            std::uniform_real_distribution<float>(50.0f, 150.0f)(gen)
        };
        cloud.scale = std::uniform_real_distribution<float>(20.0f, 50.0f)(gen);
        cloud.alpha = std::uniform_real_distribution<float>(0.5f, 1.0f)(gen);
    }
}


void cloud_manager::update(float dt) {
    return;
}

void cloud_manager::draw(cgp::environment_generic_structure const& environment) {
    // For each cloud instance, draw a cluster of clouds
    for (const cloud_instance& cloud : clouds) {
        for (int i = 0; i < 10; ++i) {
            // Random offset for each cloud in the cluster
            vec3 offset = vec3{
                std::sin(i * 1.2f) * 10.0f,
                std::cos(i * 1.5f) * 10.0f,
                std::sin(i * 0.8f) * 5.0f
            };

            // Set model transformation for the cloud
            drawable.model.translation = cloud.position + offset;
            drawable.model.set_scaling(cloud.scale);
            drawable.material.alpha = cloud.alpha;

            // Draw the cloud
            cgp::draw(drawable, environment);
        }
    }
}