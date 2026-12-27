/* --- This was made by Claude --- */

#include "engine/trails.h"

static const float maxError = 0.02f;

static void makeLineBuffer(unsigned int& VAO, unsigned int& VBO) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);
}

Trails::Trails(const std::vector<glm::vec3>& starts) {
    makeLineBuffer(tipVAO, tipVBO);
    makeLineBuffer(VAO, VBO);
    glBufferData(GL_ARRAY_BUFFER, starts.size() * maxPoints * sizeof(glm::vec3), nullptr, GL_DYNAMIC_DRAW);

    for (size_t i = 0; i < starts.size(); i++) {
        trails.push_back({starts[i], starts[i], starts[i]});
        store(i, starts[i]);
    }
}

Trails::~Trails() {
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &tipVBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &tipVAO);
}

void Trails::store(int i, glm::vec3 pos) {
    Trail& trail = trails[i];
    newPoints.push_back({i * maxPoints + trail.points, pos});
    trail.points++;
    trail.last = pos;
    trail.direction = glm::vec3(0.0f);
}

void Trails::moveTo(int i, glm::vec3 pos) {
    Trail& trail = trails[i];

    glm::vec3 path = pos - trail.last;
    glm::vec3 closest = trail.direction * glm::max(glm::dot(path, trail.direction), 0.0f);
    bool bends = trail.direction != glm::vec3(0.0f) && glm::distance(path, closest) > maxError;

    if (bends && trail.points < maxPoints - 1) {
        store(i, trail.tip);
        path = pos - trail.last;
    }

    if (trail.direction == glm::vec3(0.0f) && glm::length(path) > maxError) trail.direction = glm::normalize(path);
    trail.tip = pos;
}

void Trails::finish(int i) {
    Trail& trail = trails[i];
    glm::vec2 sideways(trail.tip.x - trail.start.x, trail.tip.z - trail.start.z);

    if (glm::length(sideways) < 0.01f) trail.points = 0;
    else store(i, trail.tip);
}

void Trails::upload() {
    if (newPoints.empty()) return;
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    void* memory = glMapBufferRange(GL_ARRAY_BUFFER, 0, trails.size() * maxPoints * sizeof(glm::vec3),
        GL_MAP_WRITE_BIT | GL_MAP_UNSYNCHRONIZED_BIT);
    if (!memory) return;

    glm::vec3* points = static_cast<glm::vec3*>(memory);
    for (const NewPoint& point : newPoints) points[point.index] = point.pos;
    glUnmapBuffer(GL_ARRAY_BUFFER);
    newPoints.clear();
}

void Trails::draw() {
    glVertexAttrib4f(1, 1.0f, 1.0f, 1.0f, 1.0f);

    upload();

    std::vector<int> first;
    std::vector<int> count;
    std::vector<glm::vec3> tips;
    for (size_t i = 0; i < trails.size(); i++) {
        const Trail& trail = trails[i];
        if (trail.points == 0) continue;
        first.push_back(i * maxPoints);
        count.push_back(trail.points);
        if (trail.tip != trail.last) {
            tips.push_back(trail.last);
            tips.push_back(trail.tip);
        }
    }

    glBindVertexArray(VAO);
    glMultiDrawArrays(GL_LINE_STRIP, first.data(), count.data(), first.size());

    glBindBuffer(GL_ARRAY_BUFFER, tipVBO);
    glBufferData(GL_ARRAY_BUFFER, tips.size() * sizeof(glm::vec3), tips.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(tipVAO);
    glDrawArrays(GL_LINES, 0, tips.size());
}
