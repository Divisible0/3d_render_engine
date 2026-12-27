#include "engine/trianglegrid.h"
#include <algorithm>
#include <cmath>

static const float tolerance = 0.002f; // triangles overlap a bit, so nothing slips through the seams
static const float padding = 0.01f;    // more than the tolerance, so no cell misses a triangle

TriangleGrid::TriangleGrid(const std::vector<Triangle>& triangles) : triangles(triangles) {

    // box around the whole mesh
    glm::vec3 low(0.0f);
    glm::vec3 high(0.0f);
    if (!triangles.empty()) low = high = triangles[0].a;
    for (const Triangle& t : triangles) {
        low = glm::min(low, glm::min(t.a, glm::min(t.b, t.c)));
        high = glm::max(high, glm::max(t.a, glm::max(t.b, t.c)));
    }
    low -= padding;
    high += padding;

    // about as many cells as triangles
    glm::vec3 extent = high - low;
    float edge = std::cbrt(extent.x * extent.y * extent.z / std::max<size_t>(triangles.size(), 1));
    origin = low;
    size = glm::clamp(glm::ivec3(glm::ceil(extent / edge)), glm::ivec3(1), glm::ivec3(256));
    cellSize = extent / glm::vec3(size);

    auto forEachCell = [&](const Triangle& t, auto action) {
        glm::ivec3 first = cellAt(glm::min(t.a, glm::min(t.b, t.c)) - padding);
        glm::ivec3 last = cellAt(glm::max(t.a, glm::max(t.b, t.c)) + padding);
        for (int z = first.z; z <= last.z; z++)
            for (int y = first.y; y <= last.y; y++)
                for (int x = first.x; x <= last.x; x++) action(cellIndex(x, y, z));
    };

    // count the triangles per cell, turn the counts into start positions, then fill in
    cellStart.assign(size.x * size.y * size.z + 1, 0);
    for (const Triangle& t : triangles) forEachCell(t, [&](int cell) { cellStart[cell + 1]++; });
    for (size_t i = 1; i < cellStart.size(); i++) cellStart[i] += cellStart[i - 1];

    cellTriangles.resize(cellStart.back());
    std::vector<int> next = cellStart;
    for (size_t i = 0; i < triangles.size(); i++) {
        forEachCell(triangles[i], [&](int cell) { cellTriangles[next[cell]++] = i; });
    }
}

glm::ivec3 TriangleGrid::cellAt(glm::vec3 point) const {
    glm::vec3 cell = glm::floor((point - origin) / cellSize);
    return glm::ivec3(glm::clamp(cell, glm::vec3(0.0f), glm::vec3(size - 1)));
}

int TriangleGrid::cellIndex(int x, int y, int z) const {
    return x + size.x * (y + size.y * z);
}

static void checkTriangle(glm::vec3 from, glm::vec3 to, const Triangle& t, Hit& nearest) {
    glm::vec3 n = glm::cross(t.b - t.a, t.c - t.a);
    float length = glm::length(n);
    if (length == 0.0f) return; // no area
    n /= length;

    float d0 = glm::dot(from - t.a, n); // distance before the step
    float d1 = glm::dot(to - t.a, n);   // distance after the step
    bool crossed = (d0 > 0.0f && d1 <= 0.0f) || (d0 < 0.0f && d1 >= 0.0f);
    if (!crossed) return;

    float time = d0 / (d0 - d1);
    if (nearest.found && time >= nearest.time) return;

    // is the crossing point inside all 3 edges?
    glm::vec3 point = from + (to - from) * time;
    auto outside = [&](glm::vec3 start, glm::vec3 end) {
        glm::vec3 edge = end - start;
        return glm::dot(glm::cross(edge, point - start), n) < -tolerance * glm::length(edge);
    };
    if (outside(t.a, t.b) || outside(t.b, t.c) || outside(t.c, t.a)) return;

    nearest = {true, time, d0 > 0.0f ? n : -n};
}

Hit TriangleGrid::findHit(glm::vec3 from, glm::vec3 to) const {
    Hit nearest;

    // nothing to do if the path stays outside the box around the mesh
    glm::vec3 low = glm::min(from, to);
    glm::vec3 high = glm::max(from, to);
    glm::vec3 end = origin + cellSize * glm::vec3(size);
    if (glm::any(glm::lessThan(high, origin)) || glm::any(glm::greaterThan(low, end))) return nearest;

    // every cell the path could touch
    glm::ivec3 first = cellAt(low);
    glm::ivec3 last = cellAt(high);
    for (int z = first.z; z <= last.z; z++) {
        for (int y = first.y; y <= last.y; y++) {
            for (int x = first.x; x <= last.x; x++) {
                int cell = cellIndex(x, y, z);
                for (int i = cellStart[cell]; i < cellStart[cell + 1]; i++) {
                    checkTriangle(from, to, triangles[cellTriangles[i]], nearest);
                }
            }
        }
    }
    return nearest;
}
