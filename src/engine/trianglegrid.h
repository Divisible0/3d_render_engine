/* --- This was made by Claude --- */

#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "engine/triangle.h"

struct Hit {
    bool found = false;
    float time = 1.0f;
    glm::vec3 normal = glm::vec3(0.0f);
};

struct TriangleGrid {
    const std::vector<Triangle>* triangles;

    float tolerance;

    glm::vec3 origin;
    glm::ivec3 size;
    glm::vec3 cellSize;

    std::vector<int> cellStart;
    std::vector<int> cellTriangles;

    TriangleGrid(const std::vector<Triangle>& triangles, float worldUnit);
    TriangleGrid(const std::vector<Triangle>&& triangles, float worldUnit) = delete;

    Hit findHit(glm::vec3 from, glm::vec3 to) const;

    glm::ivec3 cellAt(glm::vec3 point) const;
    int cellIndex(int x, int y, int z) const;
};
