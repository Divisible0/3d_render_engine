#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>
#include "engine/object.h"
#include "engine/trianglegrid.h"

struct Particle {
    glm::vec3 pos;
    glm::vec3 vel;
    glm::vec4 color;
};

// something particles collide with
struct Collider {
    const Object* object;
    TriangleGrid grid; // in the object's own coordinates
};

struct ParticleSystem {
    std::vector<Particle> particles;
    std::vector<std::vector<Particle>> trails; // every position each particle has been at
    std::vector<Collider> colliders;
    glm::vec3 acceleration = glm::vec3(0.0f, -9.81f, 0.0f);

    unsigned int VAO;
    unsigned int VBO;

    ParticleSystem();
    ~ParticleSystem();

    void addObject(const Object& object);
    Hit findHit(glm::vec3 from, glm::vec3 to) const;
    void update(float dt);
    void draw();
};