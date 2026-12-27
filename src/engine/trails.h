/* --- This was made by Claude --- */

#pragma once
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct TrailPoint {
    glm::vec3 pos;
    float speed;
};

struct Trail {
    glm::vec3 start;
    TrailPoint last;
    TrailPoint tip;
    glm::vec3 direction = glm::vec3(0.0f);
    float speedChange = 0.0f;
    int points = 0;
};

struct Trails {
    static const int maxPoints = 512;
    std::vector<Trail> trails;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int tipVAO;
    unsigned int tipVBO;

    Trails(const std::vector<TrailPoint>& starts);
    ~Trails();

    Trails(const Trails&) = delete;
    Trails& operator=(const Trails&) = delete;

    void begin(int i, float lead);
    void moveTo(int i, TrailPoint point);
    void finish(int i);
    void draw();

private:
    struct NewPoint {
        int index;
        TrailPoint point;
    };
    std::vector<NewPoint> newPoints;

    void store(int i, TrailPoint point);
    void upload();
};
