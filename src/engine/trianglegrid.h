#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "engine/triangle.h"

struct Hit {
    bool found = false;
    float time = 1.0f;   // 0 = at the start of the path, 1 = at the end
    glm::vec3 normal = glm::vec3(0.0f);    // points to the side the path comes from
};

// Divides the space around a mesh into boxes (cells) and remembers which triangles
// are in each one, so a path only has to be checked against the triangles near it.
struct TriangleGrid {
    const std::vector<Triangle>& triangles; // belongs to the object, not copied

    glm::vec3 origin;     // corner of the first cell
    glm::ivec3 size;      // number of cells in x, y and z
    glm::vec3 cellSize;

    // the triangles of cell i are cellTriangles[cellStart[i]] up to cellTriangles[cellStart[i + 1]]
    std::vector<int> cellStart;
    std::vector<int> cellTriangles;

    TriangleGrid(const std::vector<Triangle>& triangles);

    // first triangle on the straight path between two points
    Hit findHit(glm::vec3 from, glm::vec3 to) const;

    glm::ivec3 cellAt(glm::vec3 point) const;
    int cellIndex(int x, int y, int z) const;
};
