/* --- This was made by Claude --- */

#pragma once
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>

struct Trail {
    glm::vec3 start;
    glm::vec3 last;
    glm::vec3 tip;
    glm::vec3 direction = glm::vec3(0.0f);
    int points = 0;
};

struct Trails {
    static const int maxPoints = 128;
    std::vector<Trail> trails;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int tipVAO;
    unsigned int tipVBO;

    Trails(const std::vector<glm::vec3>& starts);
    ~Trails();

    Trails(const Trails&) = delete;
    Trails& operator=(const Trails&) = delete;

    void moveTo(int i, glm::vec3 pos);
    void finish(int i);
    void draw();

private:
    struct NewPoint {
        int index;
        glm::vec3 pos;
    };
    std::vector<NewPoint> newPoints;

    void store(int i, glm::vec3 pos);
    void upload();
};
