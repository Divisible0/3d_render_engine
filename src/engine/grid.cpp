#include "engine/grid.h"

static std::vector<float> floorSquare(float size) {
    std::vector<float> vertices;
    const float corners[6][2] = { {-1, -1}, {-1, 1}, {1, 1}, {-1, -1}, {1, 1}, {1, -1} };
    for (auto& corner : corners) {
        vertices.insert(vertices.end(), {corner[0] * size, 0.0f, corner[1] * size, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f});
    }
    return vertices;
}

Grid::Grid() : Object(floorSquare(500.0f)) {}
