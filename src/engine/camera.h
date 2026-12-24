#pragma once
#include <glm/glm.hpp>

struct Camera {
    glm::vec3 target = glm::vec3(0.0f, 24.0f, 0.0f);
    float distance = 67.0f;
    float yaw = 18.0f;
    float pitch = -12.0f;
    float fov = 45.0f;

    glm::vec3 position() const;
    glm::mat4 view() const;
    glm::mat4 projection(float aspectRatio) const;

    void orbit(float dx, float dy);
    void pan(float dx, float dy);
    void zoom(float scroll);
};
