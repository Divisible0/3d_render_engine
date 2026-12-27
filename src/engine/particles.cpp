#include "engine/particles.h"
#include <algorithm>
#include <cmath>
#include <cstddef>

static const float surfaceGap = 0.01f;

static glm::vec3 transform(const glm::mat4& matrix, glm::vec3 point) {
    return glm::vec3(matrix * glm::vec4(point, 1.0f));
}

static float worldUnit(glm::vec3 scale) {
    scale = glm::abs(scale);
    return 1.0f / std::max(std::min({scale.x, scale.y, scale.z}), 0.000001f);
}


Collider::Collider(const Object& object) :
    object(&object),
    scale(object.scale),
    grid(object.triangles, worldUnit(object.scale)),
    toLocal(glm::inverse(object.modelMatrix())),
    carry(1.0f),
    carryBack(1.0f) {}

void Collider::update() {
    glm::mat4 toLocalBefore = toLocal;
    glm::mat4 toWorld = object->modelMatrix();
    toLocal = glm::inverse(toWorld);

    moved = toLocal != toLocalBefore;
    carry = moved ? toWorld * toLocalBefore : glm::mat4(1.0f);
    carryBack = moved ? glm::inverse(carry) : glm::mat4(1.0f);

    if (scale != object->scale) {
        scale = object->scale;
        grid = TriangleGrid(object->triangles, worldUnit(scale));
    }
}

Hit Collider::findHit(glm::vec3 from, glm::vec3 to) const {
    Hit hit = grid.findHit(transform(toLocal, from), transform(toLocal, to));
    if (hit.found) hit.normal = glm::normalize(glm::transpose(glm::mat3(toLocal)) * hit.normal);
    return hit;
}

glm::vec3 Collider::surfaceVelocity(glm::vec3 point, float dt) const {
    if (!moved) return glm::vec3(0.0f);
    return (point - transform(carryBack, point)) / dt;
}


ParticleSystem::ParticleSystem() {

    const float spacing = 0.25f;
    const float spacingY = 5.0f;
    const float halfWidth = 5.0f;
    const float halfDepth = 3.0f;
    std::vector<TrailPoint> starts;
    for (float age = 0.0f; age < lifetime; age += spacingY / glm::length(airVelocity)) {
        for (float x = -halfWidth; x <= halfWidth; x += spacing) {
            for (float z = -halfDepth; z <= halfDepth; z += spacing) {
                glm::vec3 start(x, startHeight, z);
                glm::vec3 pos = start + airVelocity * age;
                starts.push_back({pos, glm::length(airVelocity), time});
                particles.push_back({pos, airVelocity, glm::vec4(1.0f), start, age});
                if (pos.y <= 0.0f) particles.back().cutOff = true;
            }
        }
    }
    trails = std::make_unique<Trails>(starts);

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
}

void ParticleSystem::addObject(const Object& object) {
    colliders.push_back(Collider(object));

    for (Particle& p : particles) {
        if (colliders.back().findHit(p.start, p.pos).found) p.cutOff = true;
    }
}

void ParticleSystem::removeObject(const Object& object) {
    colliders.erase(std::remove_if(colliders.begin(), colliders.end(),
        [&](const Collider& collider) { return collider.object == &object; }), colliders.end());
}

void ParticleSystem::moveParticle(int i, glm::vec3 from, glm::vec3 move, const Collider* only, float dt) {
    Particle& p = particles[i];
    p.pos = from;

    const Collider* touched = nullptr;
    auto findHit = [&](glm::vec3 start, glm::vec3 end) {
        Hit nearest;
        for (const Collider& collider : colliders) {
            if (only && only != &collider) continue;
            Hit hit = collider.findHit(start, end);
            if (hit.found && (!nearest.found || hit.time < nearest.time)) {
                nearest = hit;
                touched = &collider;
            }
        }
        return nearest;
    };

    for (int bounce = 0; bounce < 5; bounce++) {
        Hit hit = findHit(p.pos, p.pos + move);
        if (!hit.found) {
            p.pos += move;
            break;
        }

        trails->begin(i, trailLead);

        glm::vec3 surface = p.pos + move * hit.time;
        glm::vec3 relative = p.vel - touched->surfaceVelocity(surface, dt);
        p.vel -= std::min(glm::dot(relative, hit.normal), 0.0f) * hit.normal;

        glm::vec3 contact = surface + hit.normal * surfaceGap;
        if (!findHit(p.pos, contact).found) {
            p.pos = contact;
            if (!only) trails->moveTo(i, {p.pos, glm::length(p.vel), time});
        }

        move *= 1.0f - hit.time;
        move -= glm::dot(move, hit.normal) * hit.normal;
    }
}

void ParticleSystem::restart(int i) {
    Particle& p = particles[i];
    if (!p.landed && !p.cutOff) trails->finish(i);

    p.age -= lifetime;
    p.pos = p.start + airVelocity * p.age;
    p.vel = airVelocity;
    p.landed = false;
    p.cutOff = false;
    trails->restart(i, {p.pos, glm::length(p.vel), time});
}

void ParticleSystem::update(float dt) { // This was done by Claude
    time += dt;
    for (Collider& collider : colliders) collider.update();

    for (size_t i = 0; i < particles.size(); i++) {
        Particle& p = particles[i];
        p.age += dt;
        if (p.age >= lifetime) {
            restart(i);
            continue;
        }
        if (p.landed || p.cutOff) continue;

        for (const Collider& collider : colliders) {
            if (!collider.moved) continue;
            glm::vec3 carried = transform(collider.carry, p.pos);
            moveParticle(i, carried, p.pos - carried, &collider, dt);
        }

        p.vel += (acceleration + (airVelocity - p.vel) * airPull) * dt;
        glm::vec3 move = p.vel * dt;
        if (p.pos.y + move.y < 0.0f) move *= std::max(p.pos.y, 0.0f) / -move.y;
        moveParticle(i, p.pos, move, nullptr, dt);

        if (p.pos.y < 0.001f) {
            p.pos.y = 0.0f;
            p.landed = true;
        }
        p.cutOff = std::abs(p.pos.x) > cutoffX || std::abs(p.pos.z) > cutoffZ;

        trails->moveTo(i, {p.pos, glm::length(p.vel), time});
        if (p.landed || p.cutOff) trails->finish(i);
    }
}

void ParticleSystem::draw() {
    if (!showParticles) return;

    std::vector<Particle> visible;
    for (const Particle& p : particles) {
        if (!p.cutOff) visible.push_back(p);
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, visible.size() * sizeof(Particle), visible.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glPointSize(5.0f);
    glDrawArrays(GL_POINTS, 0, visible.size());
}
