/* --- This was made by Claude --- */

#include "engine/trails.h"
#include "engine/style.h"
#include <cstddef>

// As part of the model size and of maxSpeed
static const float maxError = 0.0001f;
static const float maxSpeedError = 0.03f;

Trails::Trails(size_t count, float maxSpeed, float modelSize) : trails(count), maxSpeed(maxSpeed), modelSize(modelSize) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, count * maxPoints * sizeof(TrailPoint), nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)offsetof(TrailPoint, speed));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)offsetof(TrailPoint, time));
    glEnableVertexAttribArray(2);
}

Trails::~Trails() {
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Trails::store(int i, TrailPoint point) {
    Trail& trail = trails[i];
    newPoints.push_back({i * maxPoints + trail.points, point});
    trail.points++;
    trail.last = point;
    trail.direction = glm::vec3(0.0f);

    // When the memory is full, continue at its beginning and overwrite the oldest points
    if (trail.points == maxPoints) {
        newPoints.push_back({i * maxPoints, point});
        trail.points = 1;
        trail.wrapped = true;
    }
}

void Trails::begin(int i, glm::vec3 velocity) {
    Trail& trail = trails[i];
    if (trail.tracing) return;
    trail.tracing = true;
    trail.points = 0;
    trail.wrapped = false;

    // Until the first collision the path is straight, so its beginning can be calculated
    TrailPoint hit = trail.tip;
    float leadTime = trailLead * modelSize / glm::length(velocity);
    store(i, {hit.pos - velocity * leadTime, hit.speed, hit.time - leadTime});
    store(i, hit);
}

void Trails::moveTo(int i, glm::vec3 pos, glm::vec3 velocity) {
    Trail& trail = trails[i];
    TrailPoint point = {pos, glm::length(velocity), time};

    // Only store a point where the path or the speed bends
    if (trail.tracing && trail.direction != glm::vec3(0.0f)) {
        glm::vec3 path = point.pos - trail.last.pos;
        glm::vec3 closest = trail.direction * glm::max(glm::dot(path, trail.direction), 0.0f);
        float expectedSpeed = trail.last.speed + trail.speedChange * glm::length(path);
        bool bends = glm::distance(path, closest) > maxError * modelSize;
        bool speedBends = glm::abs(point.speed - expectedSpeed) > maxSpeedError * maxSpeed;
        if (bends || speedBends) store(i, trail.tip);
    }

    // Direction and speed change expected from here on
    if (trail.tracing && trail.direction == glm::vec3(0.0f)) {
        glm::vec3 path = point.pos - trail.last.pos;
        float length = glm::length(path);
        if (length > maxError * modelSize) {
            trail.direction = path / length;
            trail.speedChange = (point.speed - trail.last.speed) / length;
        }
    }
    trail.tip = point;
}

void Trails::finish(int i) {
    if (!trails[i].tracing) return;
    store(i, trails[i].tip);
    trails[i].tracing = false;
}

void Trails::upload() {
    if (newPoints.empty()) return;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    void* memory = glMapBufferRange(GL_ARRAY_BUFFER, 0, trails.size() * maxPoints * sizeof(TrailPoint),
        GL_MAP_WRITE_BIT);
    if (!memory) return;

    TrailPoint* points = static_cast<TrailPoint*>(memory);
    for (const NewPoint& added : newPoints) points[added.index] = added.point;
    glUnmapBuffer(GL_ARRAY_BUFFER);
    newPoints.clear();
}

void Trails::draw() {
    std::vector<int> first;
    std::vector<int> count;
    for (size_t i = 0; i < trails.size(); i++) {
        const Trail& trail = trails[i];
        bool faded = !trail.tracing && trail.last.time < time - trailFade;
        if (trail.points == 0 || faded) continue;

        // The moving end is written behind the stored points
        int begin = i * maxPoints;
        if (trail.tracing) newPoints.push_back({begin + trail.points, trail.tip});
        first.push_back(begin);
        count.push_back(trail.points + trail.tracing);

        // Older part of a trail that continued at the beginning
        if (trail.wrapped) {
            first.push_back(begin + trail.points + 1);
            count.push_back(maxPoints - trail.points - 1);
        }
    }
    upload();

    glBindVertexArray(VAO);
    glMultiDrawArrays(GL_LINE_STRIP, first.data(), count.data(), first.size());
}
