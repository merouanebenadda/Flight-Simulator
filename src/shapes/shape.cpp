#include <math.h>
#include <cmath>

#include "shape.hpp"

using namespace cgp;

const float PI = 3.14159265358979323846f;


mesh plane_structure::create_cylinder_mesh(float radius, float height) const
{
    mesh m;
    // To do: fill this mesh ...
    // ...
    // To add a position:
    //   m.position.push_back(vec3{x,y,z})
    // Or in pre-allocating the buffer:
    //   m.position.resize(maximalSize);
    //   m.position[index] = vec3{x,y,z}; (with 0<= index < maximalSize)
    //
    // Similar with the triangle connectivity:
    //  m.connectivity.push_back(uint3{index_1, index_2, index_3});

    int resolution = 32; // number of samples

    float step =  -2*PI / resolution; // angular step for sampling the circle

    // Loop to create the vertices of the cylinder
    for (int k = 0; k < resolution; ++k){
        float angle = k*step; // current angle

        // Compute the x and y coordinates of the circle at the current angle
        float x = radius * std::cos(angle);
        float y = radius * std::sin(angle);

        // Add the bottom vertex of the cylinder
        m.position.push_back(vec3{x, y, 0.0f});

        // Add the top vertex of the cylinder
        m.position.push_back(vec3{x, y, height});
    }

    // Loop to create the triangle connectivity of the cylinder
    for (int k = 0; k < m.position.size(); k = k+2){
        int idx_bottom1 = k%m.position.size();
        int idx_top1 = (k+1)%m.position.size();
        int idx_bottom2 = (k+2)%m.position.size();
        int idx_top2 = (k+3)%m.position.size();

        m.connectivity.push_back(uint3{idx_bottom1, idx_top1, idx_bottom2});
        m.connectivity.push_back(uint3{idx_bottom2, idx_top1,idx_top2});
    }

    // Need to call fill_empty_field() before returning the mesh
    //  this function fill all empty buffer with default values (ex. normals, colors, etc).
    m.fill_empty_field();

    return m;
}