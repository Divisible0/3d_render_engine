#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

struct Particle {
    glm::vec3 pos;
    glm::vec3 vel;
    glm::vec3 start;
    glm::vec4 color;
};

struct ParticleSystem {
    std::vector<Particle> particles;
    glm::vec3 acceleration = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 boxMin;
    glm::vec3 boxMax;

    unsigned int VAO;
    unsigned int VBO;

    ParticleSystem(glm::vec3 boxMin, glm::vec3 boxMax, float spacing);
    ~ParticleSystem();

    void spawn(Particle& p);
    void update(float dt);
    void draw();
};