#include "engine/particles.h"
#include <glm/glm.hpp>
#include <GL/glew.h>
#include <vector>


ParticleSystem::ParticleSystem(glm::vec3 boxMin, glm::vec3 boxMax, float spacing) {

    this->boxMin = boxMin;
    this->boxMax = boxMax;

    for (float x = boxMin.x; x <= boxMax.x; x += spacing) {
        for (float y = boxMin.y; y < boxMax.y; y += spacing) {
            for (float z = boxMin.z; z <= boxMax.z; z += spacing) {
                glm::vec3 point(x, y, z);
                particles.push_back({point, glm::vec3(0.0f, -10.0f, 0.0f), point, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)});
                
            }
        }
    }

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Particle), (void*)offsetof(Particle, color));
    glEnableVertexAttribArray(1);
}

ParticleSystem::~ParticleSystem() {
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
};


void ParticleSystem::spawn(Particle& p) {};

void ParticleSystem::update(float dt) {};

void ParticleSystem::draw() {
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, particles.size() * sizeof(Particle), particles.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glPointSize(3.0f);
    glDrawArrays(GL_POINTS, 0, particles.size());
};