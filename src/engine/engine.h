#pragma once
#include "config.h"
#include "objects/oak.h"
#include "objects/sls.h"
#include "engine/shader.h"

struct Engine {
    GLFWwindow* window;
    Oak* oak;
    SLS * sls;

    glm::vec3 cameraPos = glm::vec3(20.0f, 10.0f, 62.0f);
    glm::vec3 cameraFront = glm::vec3(0.0f, 24.0f, 0.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 lightPos = glm::vec3(-30.0f, 50.0f, 60.0f);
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