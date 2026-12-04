#include "objects/polygon.h"


std::vector<float> Polygon::defVertices(float x, float y, float z, float radius, int edges) {

    std::vector<float> vertices = {};
    vertices.insert(vertices.end(), {x, y, z, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f});

    for(int i = 0; i <= edges; i += 1) {
        
        float theta = 2.0f * 3.1415926f * float(i) / float(edges);
        float ex = radius * cos(theta);
        float ey = radius * sin(theta);

        vertices.insert(vertices.end(), {ex, ey, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f});
    }

    return vertices;
}

Polygon::Polygon(float x, float y, float z, float radius, int edges)
    : Object(defVertices(x, y, z, radius, edges), GL_TRIANGLE_FAN) {}

void Polygon::update(float dt) {
    double t = glfwGetTime();
    double s = sin(t * 2);
    float sc = (float) s;

    scale.x = sc;
    scale.y = sc;
}