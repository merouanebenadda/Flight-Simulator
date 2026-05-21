#pragma once

#include <vector>

#include "cgp/cgp.hpp"

struct cloud_instance {
    cgp::vec3 position;
    float scale;
    float alpha;
};

struct cloud_manager {
    cgp::mesh_drawable drawable;
    std::vector<cloud_instance> clouds;
    

    void initialize(int N_clouds);
    void update(float dt);
    void draw(cgp::environment_generic_structure const& environment);
};