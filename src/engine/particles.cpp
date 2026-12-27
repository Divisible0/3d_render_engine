#include "engine/particles.h"
#include "engine/style.h"
#include <algorithm>
#include <cmath>

static const float surfaceGap = 0.01f; // meters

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
    toLocal(glm::inverse(object.modelMatrix())) {}

void Collider::update() {
    glm::mat4 toLocalBefore = toLocal;
    glm::mat4 toWorld = object->modelMatrix();
    toLocal = glm::inverse(toWorld);

    moved = toLocal != toLocalBefore;
    if (moved) {
        carry = toWorld * toLocalBefore;
        carryBack = glm::inverse(carry);
    }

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


ParticleSystem::ParticleSystem(const AirSettings& air, const ParticleSettings& settings, const Box& model) : air(air), settings(settings) {
    createStream(model);

    particles.resize(layerAges.size() * starts.size());
    trails = std::make_unique<Trails>(particles.size(), glm::length(streamVelocity), model.longestSide());
    for (size_t layer = 0; layer < layerAges.size(); layer++) startLayer(layer);

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);
}

ParticleSystem::~ParticleSystem() {
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void ParticleSystem::createStream(const Box& model) {

    // Speed the undisturbed air settles at
    streamVelocity = air.velocity;
    if (air.pull > 0.0f) streamVelocity += air.acceleration / air.pull;
    float speed = glm::length(streamVelocity);
    if (speed == 0.0f) return;

    // Axes of a layer, which always faces the wind
    glm::vec3 forward = streamVelocity / speed;
    bool vertical = std::abs(forward.y) > 0.999f;
    glm::vec3 right = vertical ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    glm::vec3 up = glm::normalize(glm::cross(right, forward));

    // Box around the model above the ground, at least one step away so that nothing starts inside the model
    Box box = model.grown(std::max(settings.margin, speed * timeStep));
    box.min.y = std::max(box.min.y, 0.0f);

    // Size of the box as seen from the wind
    glm::vec3 center = box.center();
    glm::vec3 halfSize = box.halfSize();
    float halfLength = glm::dot(glm::abs(forward), halfSize);
    int columns = glm::dot(glm::abs(right), halfSize) / settings.spacing;
    int rows = glm::dot(glm::abs(up), halfSize) / settings.spacing;

    for (int column = -columns; column <= columns; column++) {
        for (int row = -rows; row <= rows; row++) {
            starts.push_back(center - forward * halfLength + (right * float(column) + up * float(row)) * settings.spacing);
        }
    }

    // Time to cross the box, plus some for particles slowed by a collision
    lifetime = 2.0f * halfLength / speed + std::min(2.0f / air.pull, 10.0f);
    for (float age = 0.0f; age < lifetime; age += settings.layerSpacing / speed) layerAges.push_back(age);
}

void ParticleSystem::startLayer(size_t layer) {
    for (size_t column = 0; column < starts.size(); column++) {
        int i = layer * starts.size() + column;
        glm::vec3 pos = starts[column] + streamVelocity * layerAges[layer];

        trails->finish(i);
        particles[i] = {pos, streamVelocity, pos.y > 0.0f};
        trails->moveTo(i, pos, streamVelocity);
    }
}

void ParticleSystem::addObject(const Object& object) {
    colliders.push_back(Collider(object));

    // Leave out particles that would start inside or behind the object, searched in short steps to stay fast
    for (size_t i = 0; i < particles.size(); i++) {
        Particle& p = particles[i];
        glm::vec3 start = starts[i % starts.size()];
        int steps = 1 + glm::distance(start, p.pos);
        glm::vec3 step = (p.pos - start) / float(steps);
        for (int k = 0; k < steps && p.flying; k++) {
            glm::vec3 from = start + step * float(k);
            p.flying = !colliders.back().findHit(from, from + step).found;
        }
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

        trails->begin(i, p.vel);

        // The surface only takes away the velocity towards it
        p.pos += move * hit.time;
        glm::vec3 relative = p.vel - touched->surfaceVelocity(p.pos, dt);
        p.vel -= std::min(glm::dot(relative, hit.normal), 0.0f) * hit.normal;

        // Keep a small gap where there is space for it
        glm::vec3 contact = p.pos + hit.normal * surfaceGap;
        if (!findHit(p.pos, contact).found) p.pos = contact;
        if (!only) trails->moveTo(i, p.pos, p.vel);

        // Slide along the surface with the rest of the move
        move *= 1.0f - hit.time;
        move -= glm::dot(move, hit.normal) * hit.normal;
    }
}

void ParticleSystem::update(float dt) { // This was done by Claude
    trails->time += dt;
    for (Collider& collider : colliders) collider.update();

    // The pull of the air gets weaker during a step, this makes the resulting velocity exact
    float pullTime = air.pull > 0.0f ? -std::expm1(-air.pull * dt) / air.pull : dt;

    for (size_t layer = 0; layer < layerAges.size(); layer++) {
        layerAges[layer] += dt;
        if (layerAges[layer] >= lifetime) {
            layerAges[layer] -= lifetime;
            startLayer(layer);
            continue;
        }

        size_t first = layer * starts.size();
        for (size_t i = first; i < first + starts.size(); i++) {
            if (particles[i].flying) updateParticle(i, dt, pullTime);
        }
    }
}

void ParticleSystem::updateParticle(int i, float dt, float pullTime) {
    Particle& p = particles[i];

    // Moving objects push the particle
    for (const Collider& collider : colliders) {
        if (!collider.moved) continue;
        glm::vec3 carried = transform(collider.carry, p.pos);
        moveParticle(i, carried, p.pos - carried, &collider, dt);
    }

    // The air carries the particle, at most down to the ground
    glm::vec3 velocityBefore = p.vel;
    p.vel += (air.acceleration + (air.velocity - p.vel) * air.pull) * pullTime;
    glm::vec3 move = (velocityBefore + p.vel) / 2.0f * dt;
    if (p.pos.y + move.y < 0.0f) move *= std::max(p.pos.y, 0.0f) / -move.y;
    moveParticle(i, p.pos, move, nullptr, dt);
    trails->moveTo(i, p.pos, p.vel);

    // It stops on the ground
    if (p.pos.y < 0.001f) {
        p.flying = false;
        trails->finish(i);
    }
}

void ParticleSystem::draw(const Box& visible) {
    if (!showParticles) return;

    std::vector<glm::vec3> points;
    for (const Particle& p : particles) {
        bool inside = glm::clamp(p.pos, visible.min, visible.max) == p.pos;
        if (p.flying && inside) points.push_back(p.pos);
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(glm::vec3), points.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glVertexAttrib4f(1, 1.0f, 1.0f, 1.0f, 1.0f);
    glPointSize(5.0f);
    glDrawArrays(GL_POINTS, 0, points.size());
}
