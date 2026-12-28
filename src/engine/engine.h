#pragma once
#include <memory>
#include <vector>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "engine/camera.h"
#include "engine/object.h"
#include "engine/grid.h"
#include "engine/particles.h"
#include "engine/simulation.h"

struct Engine {
    GLFWwindow* window;
    std::vector<std::unique_ptr<Object>> objects;
    Box visible; // nothing is drawn outside of it, except the models and the grid
    std::unique_ptr<Grid> grid;

    Camera camera;
    double mouseX = 0.0;
    double mouseY = 0.0;

    glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);

    int WIDTH = 800;
    int HEIGHT = 600;
    unsigned int shader;
    unsigned int gridShader;
    double lastFrameTime;
    float unsimulatedTime = 0.0f;

    std::unique_ptr<ParticleSystem> particles;
    unsigned int particleShader;
    unsigned int trailShader;

    Engine();
    ~Engine();

    void load(const Simulation& simulation); // has to be called before run

    void addObject(std::unique_ptr<Object> object);
    void removeObject(Object* object);

    void run();
    void update(float dt);
    void updateCamera();
    void draw();
    void drawGrid();
    void updateProjection(unsigned int program);
    void updateLight();
    void drawParticles();
    void drawTrails();
};
