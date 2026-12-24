#pragma once
#include <memory>
#include <vector>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "engine/object.h"
#include "engine/grid.h"

struct Engine {
    GLFWwindow* window;
    std::vector<std::unique_ptr<Object>> objects;
    std::unique_ptr<Grid> grid;

    glm::vec3 cameraPos = glm::vec3(20.0f, 10.0f, 62.0f);
    glm::vec3 cameraTarget = glm::vec3(0.0f, 24.0f, 0.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);

    int WIDTH = 800;
    int HEIGHT = 600;
    unsigned int shader;
    unsigned int gridShader;
    double lastFrameTime;

    Engine();
    ~Engine();

    void run();
    void update(float dt);
    void draw();
    void drawGrid();
    void updateProjection(unsigned int program);
    void updateLight();
};
