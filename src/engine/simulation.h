/* --- This was made by Claude --- */

#pragma once
#include <string>
#include <glm/glm.hpp>

// Everything that depends on what is simulated, filled from an .aero_sim file
// Units: meters, seconds and degrees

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
    float spacing = 0.0f;
    float layerSpacing = 0.0f;
    float margin = 0.0f;
};

struct Simulation {
    ModelSettings model;
    AirSettings air;
    ParticleSettings particles;
};

// Throws std::runtime_error if something is wrong with the file
Simulation loadSimulation(const std::string& path);
