/* --- This was made by Claude --- */

#include "engine/trails.h"
#include <cstddef>

static const float maxError = 0.005f;
static const float maxSpeedError = 0.3f;

static void makeLineBuffer(unsigned int& VAO, unsigned int& VBO) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)offsetof(TrailPoint, speed));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)offsetof(TrailPoint, time));
    glEnableVertexAttribArray(2);
}

Trails::Trails(const std::vector<TrailPoint>& starts) {
    makeLineBuffer(tipVAO, tipVBO);
    makeLineBuffer(VAO, VBO);
    glBufferData(GL_ARRAY_BUFFER, starts.size() * maxPoints * sizeof(TrailPoint), nullptr, GL_DYNAMIC_DRAW);

    for (const TrailPoint& start : starts) trails.push_back({start, start, start});
}

Trails::~Trails() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &tipVBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &tipVAO);
}

void Trails::store(int i, TrailPoint point) {
    Trail& trail = trails[i];
    newPoints.push_back({i * maxPoints + trail.points, point});
    trail.points++;
    trail.last = point;
    trail.direction = glm::vec3(0.0f);
}

void Trails::restart(int i, TrailPoint start) {
    trails[i].start = start;
    trails[i].tip = start;
}

void Trails::begin(int i, float lead) {
    Trail& trail = trails[i];
    if (trail.tracing) return;
    trail.tracing = true;
    trail.points = 0;

    TrailPoint hit = trail.tip;
    TrailPoint first = trail.start;
    float length = glm::distance(hit.pos, first.pos);
    if (length > lead) {
        float back = lead / length;
        first.pos = glm::mix(hit.pos, first.pos, back);
        first.time = glm::mix(hit.time, first.time, back);
    }
    first.speed = hit.speed;

    store(i, first);
    moveTo(i, hit);
}

void Trails::moveTo(int i, TrailPoint point) {
    Trail& trail = trails[i];
    if (!trail.tracing) {
        trail.tip = point;
        return;
    }

    if (trail.direction != glm::vec3(0.0f) && trail.points < maxPoints - 1) {
        glm::vec3 path = point.pos - trail.last.pos;
        glm::vec3 closest = trail.direction * glm::max(glm::dot(path, trail.direction), 0.0f);
        float expectedSpeed = trail.last.speed + trail.speedChange * glm::length(path);
        bool bends = glm::distance(path, closest) > maxError;
        bool speedBends = glm::abs(point.speed - expectedSpeed) > maxSpeedError;
        if (bends || speedBends) store(i, trail.tip);
    }

    glm::vec3 path = point.pos - trail.last.pos;
    float length = glm::length(path);
    if (trail.direction == glm::vec3(0.0f) && length > maxError) {
        trail.direction = path / length;
        trail.speedChange = (point.speed - trail.last.speed) / length;
    }
    trail.tip = point;
}

void Trails::finish(int i) {
    Trail& trail = trails[i];
    if (!trail.tracing) {
        trail.points = 0;
        return;
    }
    trail.tracing = false;

    glm::vec2 sideways(trail.tip.pos.x - trail.start.pos.x, trail.tip.pos.z - trail.start.pos.z);

    if (glm::length(sideways) < 0.01f) trail.points = 0;
    else store(i, trail.tip);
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
    upload();

    std::vector<int> first;
    std::vector<int> count;
    std::vector<TrailPoint> tips;
    for (size_t i = 0; i < trails.size(); i++) {
        const Trail& trail = trails[i];
        if (trail.points == 0) continue;
        first.push_back(i * maxPoints);
        count.push_back(trail.points);
        if (trail.tracing && trail.tip.pos != trail.last.pos) {
            tips.push_back(trail.last);
            tips.push_back(trail.tip);
        }
    }

    glBindVertexArray(VAO);
    glMultiDrawArrays(GL_LINE_STRIP, first.data(), count.data(), first.size());

    glBindBuffer(GL_ARRAY_BUFFER, tipVBO);
    glBufferData(GL_ARRAY_BUFFER, tips.size() * sizeof(TrailPoint), tips.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(tipVAO);
    glDrawArrays(GL_LINES, 0, tips.size());
}
