#pragma once
#include "config.h"
#include "objects/triangle.h"
#include "objects/polygon.h"
#include "objects/cube.h"
#include "objects/tree.h"
#include "engine/shader.h"

struct Engine {
    GLFWwindow* window;
    Triangle* triangle;
    Cube* cube;
    Tree* tree;
    // Circle* circle1;
    // Circle* circle2;

    glm::vec3 cameraPos = glm::vec3(0.5f, 0.5f, 3.0f);
    glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 lightPos = glm::vec3(2.0f, 2.0f, 2.0f);
    glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);

    int WIDTH = 800;
    int HEIGHT = 600;
    unsigned int shader;
    double lastFrameTime;

    Engine();
    ~Engine();

    void run();
    void draw(float dt);
    void updateProjection();
    void updateLight();
};