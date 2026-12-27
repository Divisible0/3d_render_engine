/* --- This was made by Claude --- */

#pragma once
#include <glm/glm.hpp>

// These values only change the picture, never the simulation

const bool showParticles = false;

// Nothing is drawn further away from the center than this
const float cutoffX = 10.0f;
const float cutoffZ = 10.0f;

const float trailLead = 3.0f;
const float trailFade = 1.0f;
const float trailOpacity = 0.8f;

// Colors from standing still to maxSpeed
const float maxSpeed = 10.0f;
const glm::vec3 colormap[] = {
    glm::vec3(0, 72, 255) / 255.0f,
    glm::vec3(0, 200, 255) / 255.0f,
    glm::vec3(0, 225, 78) / 255.0f,
    glm::vec3(255, 230, 0) / 255.0f,
    glm::vec3(255, 47, 0) / 255.0f
};
const int colormapSize = sizeof(colormap) / sizeof(colormap[0]);
