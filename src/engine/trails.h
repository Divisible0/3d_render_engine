/* --- This was made by Claude --- */

#pragma once
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct TrailPoint {
    glm::vec3 pos;
    float speed;
    float time;
};

struct Trail {
    TrailPoint last = {};
    TrailPoint tip = {};
    glm::vec3 direction = glm::vec3(0.0f);
    float speedChange = 0.0f;
    int points = 0;
    bool wrapped = false;
    bool tracing = false;
};

// Draws the paths of the particles, starting shortly before their first collision
struct Trails {
    static const int maxPoints = 128;
    std::vector<Trail> trails;
    float time = 0.0f;
    float maxSpeed; // speed at the end of the colormap
    float modelSize;

    unsigned int VAO;
    unsigned int VBO;

    Trails(size_t count, float maxSpeed, float modelSize);
    ~Trails();

    Trails(const Trails&) = delete;
    Trails& operator=(const Trails&) = delete;

    void begin(int i, glm::vec3 velocity);
    void moveTo(int i, glm::vec3 pos, glm::vec3 velocity);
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
