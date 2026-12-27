/* --- This was made by Claude --- */

#include "engine/trianglegrid.h"
#include <algorithm>
#include <cmath>

TriangleGrid::TriangleGrid(const std::vector<Triangle>& triangles, float worldUnit) : triangles(&triangles) {

    tolerance = 0.001f * worldUnit;
    const float padding = 5.0f * tolerance;

    glm::vec3 low(0.0f);
    glm::vec3 high(0.0f);
    if (!triangles.empty()) low = high = triangles[0].a;
    for (const Triangle& t : triangles) {
        low = glm::min(low, glm::min(t.a, glm::min(t.b, t.c)));
        high = glm::max(high, glm::max(t.a, glm::max(t.b, t.c)));
    }
    low -= padding;
    high += padding;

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

static void checkTriangle(glm::vec3 from, glm::vec3 to, const Triangle& t, float tolerance, Hit& nearest) {
    glm::vec3 n = glm::cross(t.b - t.a, t.c - t.a);
    float length = glm::length(n);
    if (length == 0.0f) return;
    n /= length;

    // Distances to the surface, positive on the side the path starts on
    float side = glm::dot(from - t.a, n) < 0.0f ? -1.0f : 1.0f;
    float d0 = side * glm::dot(from - t.a, n);
    float d1 = side * glm::dot(to - t.a, n);

    // Hit slightly before the surface, so that rounding errors never end up behind it
    if (d1 >= tolerance || d1 >= d0) return;
    float time = std::max(d0 - tolerance, 0.0f) / (d0 - d1);
    if (nearest.found && time >= nearest.time) return;

    // The triangle has to be where the path meets the surface, or below its end
    glm::vec3 point = from + (to - from) * std::min(d0 / (d0 - d1), 1.0f);
    point -= glm::dot(point - t.a, n) * n;
    auto outside = [&](glm::vec3 start, glm::vec3 end) {
        glm::vec3 edge = end - start;
        return glm::dot(glm::cross(edge, point - start), n) < -tolerance * glm::length(edge);
    };
    if (outside(t.a, t.b) || outside(t.b, t.c) || outside(t.c, t.a)) return;

    glm::vec3 low = glm::min(t.a, glm::min(t.b, t.c)) - tolerance;
    glm::vec3 high = glm::max(t.a, glm::max(t.b, t.c)) + tolerance;
    if (glm::any(glm::lessThan(point, low)) || glm::any(glm::greaterThan(point, high))) return;

    nearest = {true, time, side * n};
}

Hit TriangleGrid::findHit(glm::vec3 from, glm::vec3 to) const {
    Hit nearest;

    glm::vec3 low = glm::min(from, to);
    glm::vec3 high = glm::max(from, to);
    glm::vec3 end = origin + cellSize * glm::vec3(size);
    if (glm::any(glm::lessThan(high, origin)) || glm::any(glm::greaterThan(low, end))) return nearest;

    glm::ivec3 first = cellAt(low);
    glm::ivec3 last = cellAt(high);
    for (int z = first.z; z <= last.z; z++) {
        for (int y = first.y; y <= last.y; y++) {
            for (int x = first.x; x <= last.x; x++) {
                int cell = cellIndex(x, y, z);
                for (int i = cellStart[cell]; i < cellStart[cell + 1]; i++) {
                    checkTriangle(from, to, (*triangles)[cellTriangles[i]], tolerance, nearest);
                }
            }
        }
    }
    return nearest;
}
