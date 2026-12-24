#include "engine/engine.h"
#include "engine/shader.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Engine::Engine() {

    if (!glfwInit()) {
        std::cout << "GLFW didn't start" << std::endl;
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Viewport", NULL, NULL);

    if (!window) {
        std::cout << "Window Failed" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // VSync
    glewExperimental = GL_TRUE;
        
    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK && glewStatus != GLEW_ERROR_NO_GLX_DISPLAY) {
        std::cout << "GLEW didn't start: " << glewGetErrorString(glewStatus) << std::endl;
        exit(EXIT_FAILURE);
    }

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.247f, 0.247f, 0.247f, 1.0f);

    shader = make_shader(
        ROOT_DIR "shaders/vertex.txt",
        ROOT_DIR "shaders/fragment.txt"
    );

    gridShader = make_shader(
        ROOT_DIR "shaders/vertex.txt",
        ROOT_DIR "shaders/grid_fragment.txt"
    );

    grid = std::make_unique<Grid>();
}

Engine::~Engine() {
    grid.reset();
    objects.clear();
    glDeleteProgram(shader);
    glDeleteProgram(gridShader);
    glfwTerminate(); 
}

void Engine::run() {
    lastFrameTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {

        double currentTime = glfwGetTime();
        float deltaTime = std::min(currentTime - lastFrameTime, 0.1);
        lastFrameTime = currentTime;

        update(deltaTime);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(shader);
        updateProjection(shader);
        updateLight();
        draw();
        drawGrid();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

// input, UI, camera, light
void Engine::update(float dt) {
    for (auto& object : objects) {
        object->update(dt);
    }
}

void Engine::draw() {
    for (auto& object : objects) {
        object->draw(shader);
    }
}

void Engine::drawGrid() {
    glUseProgram(gridShader);
    updateProjection(gridShader);
    glUniform3fv(glGetUniformLocation(gridShader, "cameraPos"), 1, glm::value_ptr(cameraPos));
    grid->setPosition(cameraPos.x, 0.0f, cameraPos.z);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    grid->draw(gridShader);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Engine::updateProjection(unsigned int program) {
    int width;
    int height;
    glfwGetFramebufferSize(window, &width, &height);
    if (height == 0) return;

    glViewport(0, 0, width, height);
    float aspectRatio = (float)width / (float)height;
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 1000.0f);
    glm::mat4 view = glm::lookAt(cameraPos, cameraTarget, cameraUp);
    glUniformMatrix4fv(glGetUniformLocation(program, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
}

void Engine::updateLight() {
    glUniform3fv(glGetUniformLocation(shader, "lightPos"), 1, glm::value_ptr(cameraPos));
    glUniform3fv(glGetUniformLocation(shader, "lightColor"), 1, glm::value_ptr(lightColor));
}
