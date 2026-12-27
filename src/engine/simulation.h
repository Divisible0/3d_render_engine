/* --- This was made by Claude --- */

#pragma once
#include <string>
#include <glm/glm.hpp>

// Everything that depends on what is simulated, filled from a file in simulations/

struct ModelSettings {
    std::string file;
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 turning = glm::vec3(0.0f);
    float scale = 1.0f;
};

struct AirSettings {
    glm::vec3 velocity = glm::vec3(0.0f);
    glm::vec3 acceleration = glm::vec3(0.0f);
    float pull = 1.0f;
};

struct ParticleSettings {
    float startHeight = 0.0f;
    float halfWidth = 0.0f;
    float halfDepth = 0.0f;
    float spacing = 0.0f;
    float layerSpacing = 0.0f;
};

struct Simulation {
    ModelSettings model;
    AirSettings air;
    ParticleSettings particles;
};

Simulation loadSimulation(const std::string& path);
