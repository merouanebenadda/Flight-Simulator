#include "skymanager.hpp"

void skymanager_structure::initialize()
{
    // Initialize skybox
    // Initialize skybox
	image_structure image_skybox_template = image_load_file(project::path+"assets/skybox/skybox.png");

	// Split the image into a grid of 4 x 3 sub-images
	std::vector<image_structure> image_grid = image_split_grid(image_skybox_template, 4, 3);
	std::cout << "Grid size: " << image_grid.size() << std::endl;

	skybox.initialize_data_on_gpu();

	int mapping[6] = { 1, 7, 10, 4, 5, 3 };
	std::vector<image_structure> faces(6);
	for (int i = 0; i < 6; ++i)
		faces[i] = image_grid[mapping[i]];

	// Some stuff to orient the skybox correctly 
    faces[3] = faces[3].mirror_vertical();
    faces[0] = faces[0].rotate_90_degrees_clockwise().mirror_vertical();
    faces[1] = faces[1].rotate_90_degrees_clockwise().mirror_horizontal();
	faces[2] = faces[2].mirror_horizontal();
	faces[5] = faces[5].mirror_vertical();
	skybox.texture.initialize_cubemap_on_gpu(faces[0], faces[1], faces[2], faces[3], faces[4], faces[5]);

    // Initialize clouds, sun & moon
    clouds.initialize(100);
    sun.initialize(day_length);
    moon.initialize(day_length);
}

void skymanager_structure::update(float dt, vec3 const& camera_position)
{
    if (!day_night_cycle_enabled)
        return;

    time_of_day += dt * 24.0f / day_length; // Advance time of day based on day_length
    if (time_of_day >= 24.0f)
        time_of_day -= 24.0f; // Wrap around to stay within [0, 24]
    
    // Update skybox lighting
    skybox.alpha_color_blending =
     (time_of_day >= 6.0f && time_of_day <= 18.0f) ? 0.0f : 0.95f; // No blending during the day, blend to dark at night
    skybox.color_blending = 
        (time_of_day >= 6.0f && time_of_day <= 18.0f) ? vec3{1.0f, 1.0f, 1.0f} : vec3{0.01f, 0.01f, 0.02f}; // Brighter during the day, darker at night

    // Update sun & moon
    sun.update(dt, camera_position);
    moon.update(dt, camera_position);
}

void skymanager_structure::draw_sky(cgp::environment_generic_structure const& environment)
{
	glDepthMask(GL_FALSE); // Disable depth writing
	cgp::draw(skybox, environment);
    cgp::draw(sun.drawable, environment);
    cgp::draw(moon.drawable, environment);
	glDepthMask(GL_TRUE); // Reenable depth writing
}


void skymanager_structure::draw_clouds(cgp::environment_generic_structure const& environment)
{
    glDisable(GL_DEPTH_TEST); 
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    clouds.draw(environment);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}