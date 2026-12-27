/* --- This was made by Claude --- */

#pragma once
#include <limits>
#include <glm/glm.hpp>

// Box along the axes, empty until points are added
struct Box {
    glm::vec3 min = glm::vec3(std::numeric_limits<float>::max());
    glm::vec3 max = glm::vec3(std::numeric_limits<float>::lowest());

    void add(glm::vec3 point) {
        min = glm::min(min, point);
        max = glm::max(max, point);
    }

    glm::vec3 center() const { return (min + max) / 2.0f; }
    glm::vec3 halfSize() const { return (max - min) / 2.0f; }
    float longestSide() const { return glm::max(max.x - min.x, glm::max(max.y - min.y, max.z - min.z)); }
    Box grown(float margin) const { return {min - margin, max + margin}; }
};
