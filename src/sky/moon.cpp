#include "moon.hpp"

void moon_structure::initialize(float day_length)
{
    frequency = 1.0f / day_length; // Frequency of moon movement based on day length

    // Initialize moon drawable from assets
    cgp::mesh moon_mesh = cgp::mesh_load_file_obj(project::path + "assets/shapes/sphere.obj");

    drawable.initialize_data_on_gpu(moon_mesh);
    drawable.model.set_scaling(50.0f);                      // tweak size
    drawable.material.texture_settings.active = false;     // don't sample a texture
    drawable.material.color = vec3{0.8f, 0.8f, 0.9f};     // cool moon color
    drawable.material.phong.ambient = 1.0f;
    drawable.material.phong.diffuse = 0.0f;
    drawable.material.phong.specular = 0.0f;
    drawable.material.alpha = 1.0f;
}

void moon_structure::update(float dt, vec3 const& camera_position)
{
    // Update moon position based on time of day or other parameters
    float time = glfwGetTime(); // Get current time in seconds
    altitude = fmod(time * frequency * 360.0f + 180.0f, 360.0f);
    //azimuth = fmod(time * 10.0f, 360.0f); // Rotate azimuth continuously

    // Update moon mesh position based on altitude and azimuth
    float radius = 500.0f; // Distance of the moon from the origin
    float alt_rad = altitude * Pi / 180.0f;
    float az_rad = azimuth * Pi / 180.0f;
    drawable.model.translation = camera_position + vec3{
        radius * cos(alt_rad) * cos(az_rad),
        radius * cos(alt_rad) * sin(az_rad),
        radius * sin(alt_rad)
    };
}