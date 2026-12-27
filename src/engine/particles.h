#pragma once
#include <memory>
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "engine/object.h"
#include "engine/trails.h"
#include "engine/trianglegrid.h"

struct Particle {
    glm::vec3 pos;
    glm::vec3 vel;
    bool flying;
};

struct Collider {
    const Object* object;
    glm::vec3 scale;
    TriangleGrid grid;

    glm::mat4 toLocal;
    glm::mat4 carry = glm::mat4(1.0f);
    glm::mat4 carryBack = glm::mat4(1.0f);
    bool moved = false;

    Collider(const Object& object);
    void update();
    Hit findHit(glm::vec3 from, glm::vec3 to) const;
    glm::vec3 surfaceVelocity(glm::vec3 point, float dt) const;
};

struct ParticleSystem {

    // Air
    glm::vec3 acceleration = glm::vec3(0.0f, 1.5f, 0.0f);
    glm::vec3 airVelocity = glm::vec3(0.0f, -10.0f, 0.0f);
    float airPull = 1.0f;

    // Box filled with particles
    float startHeight = 60.0f;
    float halfWidth = 5.0f;
    float halfDepth = 3.0f;
    float spacing = 0.25f;
    float layerSpacing = 5.0f;

    // Calculated from the values above: every layer has the same starts but its own age
    glm::vec3 streamVelocity;
    float lifetime = 0.0f;
    std::vector<glm::vec3> starts;
    std::vector<float> layerAges;

    std::vector<Particle> particles;
    std::vector<Collider> colliders;
    std::unique_ptr<Trails> trails;

    unsigned int VAO;
    unsigned int VBO;

    ParticleSystem();
    ~ParticleSystem();

    ParticleSystem(const ParticleSystem&) = delete;
    ParticleSystem& operator=(const ParticleSystem&) = delete;

    void addObject(const Object& object);
    void removeObject(const Object& object);
    void update(float dt);
    void draw();

private:
    void createStream();
    void startLayer(size_t layer);
    void updateParticle(int i, float dt, float pullTime);
    void moveParticle(int i, glm::vec3 from, glm::vec3 move, const Collider* only, float dt);
};
