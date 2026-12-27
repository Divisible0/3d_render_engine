#include "engine/particles.h"
#include <glm/glm.hpp>
#include <GL/glew.h>
#include <vector>


ParticleSystem::ParticleSystem() {

    // one flat layer above the rocket, slightly larger than it (9 wide, 4.8 deep)
    const float spacing = 0.5f;
    const float halfWidth = 5.0f;
    const float halfDepth = 3.0f;
    for (float x = -halfWidth; x <= halfWidth; x += spacing) {
        for (float z = -halfDepth; z <= halfDepth; z += spacing) {
            particles.push_back({glm::vec3(x, 60.0f, z), glm::vec3(0.0f, -10.0f, 0.0f), glm::vec4(1.0f)});
            trails.push_back({particles.back()});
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


void ParticleSystem::addObject(const Object& object) {
    colliders.push_back({&object, TriangleGrid(object.triangles)});
}

// first surface of any object on the straight path between two points
Hit ParticleSystem::findHit(glm::vec3 from, glm::vec3 to) const {
    Hit nearest;
    for (const Collider& collider : colliders) {
        // move the path into the object's coordinates instead of moving all its triangles
        glm::mat4 toLocal = glm::inverse(collider.object->modelMatrix());
        Hit hit = collider.grid.findHit(glm::vec3(toLocal * glm::vec4(from, 1.0f)), glm::vec3(toLocal * glm::vec4(to, 1.0f)));

        if (hit.found && (!nearest.found || hit.time < nearest.time)) {
            nearest = hit;
            nearest.normal = glm::normalize(glm::transpose(glm::mat3(toLocal)) * hit.normal); // back to the world
        }
    }
    return nearest;
}

void ParticleSystem::update(float dt) { // This was done by Claude
    for (size_t i = 0; i < particles.size(); i++) {
        Particle& p = particles[i];
        if (p.pos.y <= 0.0f) continue;

        auto remember = [&]() {
            if (glm::distance(p.pos, trails[i].back().pos) > 0.02f) trails[i].push_back(p);
        };

        p.vel += acceleration * dt;
        glm::vec3 move = p.vel * dt;

        for (int bounce = 0; bounce < 5; bounce++) {
            Hit hit = findHit(p.pos, p.pos + move);
            if (!hit.found) {
                p.pos += move;
                break;
            }

            glm::vec3 contact = p.pos + move * hit.time + hit.normal * 0.01f;
            if (!findHit(p.pos, contact).found) {
                p.pos = contact;
                remember();
            }

            // slide along the surface: remove the part going into it
            move *= 1.0f - hit.time;
            move -= glm::dot(move, hit.normal) * hit.normal;
            p.vel -= glm::dot(p.vel, hit.normal) * hit.normal;
        }

        remember();
    }
}

void ParticleSystem::draw() {
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, particles.size() * sizeof(Particle), particles.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glPointSize(5.0f);
    glDrawArrays(GL_POINTS, 0, particles.size());

    for (const std::vector<Particle>& trail : trails) {
        glBufferData(GL_ARRAY_BUFFER, trail.size() * sizeof(Particle), trail.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_LINE_STRIP, 0, trail.size());
    }
}
