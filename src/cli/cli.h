#pragma once
#include <glm/glm.hpp>

struct Cli {
    glm::vec3* cameraPos;
    glm::vec3* cameraFront;
    glm::vec3* lightPos;
    glm::vec3* lightColor;
    void run();
};