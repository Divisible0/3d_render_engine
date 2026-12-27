#pragma once
#include <memory>
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "engine/box.h"
#include "engine/object.h"
#include "engine/simulation.h"
#include "engine/trails.h"
#include "engine/trianglegrid.h"

const float timeStep = 1.0f / 120.0f;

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
    AirSettings air;
    ParticleSettings settings;

    // Calculated from the settings and the model: every layer has the same starts but its own age
    glm::vec3 streamVelocity;
    float lifetime = 0.0f;
    std::vector<glm::vec3> starts;
    std::vector<float> layerAges;

    std::vector<Particle> particles;
    std::vector<Collider> colliders;
    std::unique_ptr<Trails> trails;

    unsigned int VAO;
    unsigned int VBO;

    ParticleSystem(const AirSettings& air, const ParticleSettings& settings, const Box& model);
    ~ParticleSystem();

    ParticleSystem(const ParticleSystem&) = delete;
    ParticleSystem& operator=(const ParticleSystem&) = delete;

    void addObject(const Object& object);
    void removeObject(const Object& object);
    void update(float dt);
    void draw(const Box& visible);

private:
    void createStream(const Box& model);
    void startLayer(size_t layer);
    void updateParticle(int i, float dt, float pullTime);
    void moveParticle(int i, glm::vec3 from, glm::vec3 move, const Collider* only, float dt);
};
