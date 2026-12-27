/* --- This was made by Claude --- */

#pragma once
#include <glm/glm.hpp>

// These values only change the picture, never the simulation

const bool showParticles = false;

// Lengths as part of the longest side of the model: how far around it something is drawn
// and how long before the first collision a trail starts
const float cutoffMargin = 0.15f;
const float trailLead = 0.06f;

const float trailFade = 1.0f; // seconds
const float trailOpacity = 0.8f;

// Colors from standing still to the speed of the undisturbed air
const glm::vec3 colormap[] = {
    glm::vec3(0, 72, 255) / 255.0f,
    glm::vec3(0, 200, 255) / 255.0f,
    glm::vec3(0, 225, 78) / 255.0f,
    glm::vec3(255, 230, 0) / 255.0f,
    glm::vec3(255, 47, 0) / 255.0f
};
const int colormapSize = sizeof(colormap) / sizeof(colormap[0]);
