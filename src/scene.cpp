#include "scene.hpp"
#include "shapes/shape.hpp"
#include "plane/plane.hpp"


using namespace cgp;

void deform_terrain(mesh& m)
{
	// Set the terrain to have a gaussian shape
	for (int k = 0; k < m.position.size(); ++k)
	{
		vec3& p = m.position[k];
		float d2 = p.x*p.x + p.y * p.y;
		float z = exp(-d2 / 4)-1;

		z = z + 0.05f*noise_perlin({ p.x,p.y });

		p = { p.x, p.y, z };
	}

	m.normal_update();
}


// Main initialization function called once at program startup
// Sets up the camera, 3D scene elements, and the image animation system
void scene_structure::initialize()
{
	
	std::cout << "Start function scene_structure::initialize()" << std::endl;

	// Set the behavior of the camera and its initial position
	// ********************************************** //
	camera_control.initialize(inputs, window); 
	camera_control.set_rotation_axis_z(); // camera rotates around z-axis
	//   look_at(camera_position, targeted_point, up_direction)
	camera_control.look_at(
		{ 5.0f, -4.0f, 3.5f } /* position of the camera in the 3D scene */,
		{0,0,0} /* targeted point in 3D scene */,
		{0,0,1} /* direction of the "up" vector */);

	camera_projection = camera_projection_perspective{
		50.0f * Pi/180, // Field of view
		1.0f,           // Aspect ratio
		0.01f,          // Depth min
		1000            // Depth max
	};


	// General information
	display_info();

	// Create 3D coordinate frame (x, y, z axes) for visual reference
	global_frame.initialize_data_on_gpu(mesh_primitive_frame());

	// Initialize the shapes of the scene
	// ***************************************** //

	gui.display_frame = true;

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

	// Initialize sky manager
	sky_manager.initialize();


	// Initialize terrain
	terrain_data.N = 2000;
	terrain_data.length = 1000.0f;
	mesh const terrain_mesh = terrain_data.create_mesh();
	// Load terrain shader that computes biome colors per-fragment (no lighting)
	opengl_shader_structure terrain_shader;
	terrain_shader.load(project::path + "shaders/mesh/mesh.vert.glsl", project::path + "shaders/terrain/terrain.frag.glsl");
	terrain_drawable.initialize_data_on_gpu(terrain_mesh, terrain_shader);
	terrain_drawable.material.color = { 0.6f,0.85f,0.5f }; // kept for compatibility but fragment shader ignores it
	terrain_drawable.material.phong.specular = 0.0f; // non-specular terrain material

	tree.initialize_data_on_gpu(mesh_load_file_obj(project::path + "assets/palm_tree/palm_tree.obj"));
	tree.model.rotation = rotation_transform::from_axis_angle({ 1,0,0 }, Pi / 2.0f);
	tree.texture.load_and_initialize_texture_2d_on_gpu(project::path + "assets/palm_tree/palm_tree.jpg", GL_REPEAT, GL_REPEAT);

	// Initialize plane
	plane_structure plane_data;
	plane.drawable.initialize_data_on_gpu(mesh_load_file_obj(project::path + "assets/plane/falcon.obj"));
	plane.drawable.texture.load_and_initialize_texture_2d_on_gpu(project::path + "assets/plane/f16_256.jpg");

	// Scale the plane mesh
	plane.drawable.model.set_scaling(0.5f);

	camera_control.look_at(camera_control.camera_model.position(), plane.position, {0,0,1});

	std::cout << "End function scene_structure::initialize()" << std::endl;
}




// This function is called permanently at every new frame
// Note that you should avoid having costly computation and large allocation defined there. This function is mostly used to call the draw() functions on pre-existing data.
void scene_structure::display_frame()
{
	// Set the light to the current position of the camera
    camera_projection.aspect_ratio = window.aspect_ratio();
	environment.camera_projection = camera_projection.matrix();
	environment.camera_view = camera_control.camera_model.matrix_view();
	environment.light = camera_control.camera_model.position();
	

	// Draw the 3D reference frame axes if enabled
	if (gui.display_frame)
		draw(global_frame, environment);

	// Update time
	timer.update();



	// Draw all the shapes

	// Must be called before drawing the other shapes and without writing in the Depth Buffer
	glDepthMask(GL_FALSE); // Enable depth writing for opaque objects
	draw(skybox, environment);
	sky_manager.draw(environment);
	glDepthMask(GL_TRUE); // Disable depth writing for transparent objects
	
	draw(terrain_drawable, environment);

	draw(plane.drawable, environment);

	if (gui.display_wireframe) {
		// draw_wireframe(terrain, environment);
		// draw_wireframe(water, environment);
	}


}


void scene_structure::display_gui()
{
	ImGui::Checkbox("Frame", &gui.display_frame);
	ImGui::Checkbox("Wireframe", &gui.display_wireframe);
}




void scene_structure::mouse_move_event()
{
	if (!inputs.keyboard.shift)
		camera_control.action_mouse_move();
	
}
void scene_structure::mouse_click_event()
{
	camera_control.action_mouse_click();
}
void scene_structure::keyboard_event()
{
	camera_control.action_keyboard();
}
void scene_structure::idle_frame()
{
	// Update plane position
	plane.update(inputs.time_interval, UpdateContext{ camera_control.camera_model.position(), &inputs });

	// Update sky manager 
	sky_manager.update(inputs.time_interval, camera_control.camera_model.position());

	float distance_behind = 8.0f;
    float height_above = 3.0f;

	// Update camera

	// Fixed camera position relative to the plane (third-person view)
	// (replaced by movable/orbit camera: update only the orbit center so
	//  mouse dragging rotates around the plane without resetting the camera)

	// Third person with movable camera: update the camera orbit center smoothly
	{
		vec3 desired_center = plane.position + 2.0f * plane.forward; // focus slightly ahead of the plane
		float smoothing = 0.1f; // 0 = instant, 1 = no change; tweak between 0.05-0.2

		// Smoothly interpolate the orbit center to avoid abrupt jumps
		camera_control.camera_model.center_of_rotation =
			(1.0f - smoothing) * camera_control.camera_model.center_of_rotation
			+ smoothing * desired_center;

		// Keep existing distance and orientation intact (do not call look_at each frame)
	}

	// Log plane position in console and clear previous line
	// Use an ANSI clear-line sequence then carriage return, print without newline and flush
	std::cout << "\x1b[2K\rPlane position: " << plane.position << std::flush;

	// Zoom with mouse wheel: adjust the camera distance to center
	// Positive scroll usually means wheel up; negate to make wheel-up zoom in
	if (std::abs(inputs.mouse.scroll) > 1e-6f) {
		float zoom_sensitivity = 0.1f; // tweak to change zoom speed
		float delta = -zoom_sensitivity * inputs.mouse.scroll;
		camera_control.camera_model.manipulator_scale_distance_to_center(delta);
		inputs.mouse.scroll = 0.0f; // consume scroll
	}

	camera_control.idle_frame();
	
}

void scene_structure::display_info()
{
	std::cout << "\nCAMERA CONTROL:" << std::endl;
	std::cout << "-----------------------------------------------" << std::endl;
	std::cout << camera_control.doc_usage() << std::endl;
	std::cout << "-----------------------------------------------\n" << std::endl;


	std::cout << "\nSCENE INFO:" << std::endl;
	std::cout << "-----------------------------------------------" << std::endl;
	std::cout << "Example of scene to start a project." << std::endl;
	std::cout << "-----------------------------------------------\n" << std::endl;
}