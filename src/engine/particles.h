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
    glm::vec4 color;
    glm::vec3 start;
    float age;
    bool landed = false;
    bool cutOff = false;
};

struct Collider {
    const Object* object;
    glm::vec3 scale;
    TriangleGrid grid;

    glm::mat4 toLocal;
    glm::mat4 carry;
    glm::mat4 carryBack;
    bool moved = false;

    Collider(const Object& object);
    void update();
    Hit findHit(glm::vec3 from, glm::vec3 to) const;
    glm::vec3 surfaceVelocity(glm::vec3 point, float dt) const;
};

struct ParticleSystem {
    std::vector<Particle> particles;
    std::unique_ptr<Trails> trails;
    std::vector<Collider> colliders;
    float time = 0.0f;
    glm::vec3 acceleration = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 airVelocity = glm::vec3(0.0f, -10.0f, 0.0f);
    float airPull = 1.0f;

    bool showParticles = false;
    float startHeight = 60.0f;
    float lifetime = 8.0f;
    float trailLead = 3.0f;
    float trailFade = 1.0f;
    float trailOpacity = 0.8f;
    float maxSpeed = 10.0f;
    float cutoffX = 10.0f;
    float cutoffZ = 10.0f;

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
    void restart(int i);
    void moveParticle(int i, glm::vec3 from, glm::vec3 move, const Collider* only, float dt);
};
