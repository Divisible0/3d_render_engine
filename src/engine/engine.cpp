#include "engine/engine.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Engine::Engine() {

    if (!glfwInit()) {
        std::cout << "GLFW didn't start" << std::endl;
        exit(EXIT_FAILURE);
    }

    //glfw version 3.3, core profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Hello World!", NULL, NULL);

    if (!window) {
        std::cout << "Window Failed" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);
    glewExperimental = GL_TRUE;
        
    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK && glewStatus != GLEW_ERROR_NO_GLX_DISPLAY) {
        std::cout << "GLEW didn't start: " << glewGetErrorString(glewStatus) << std::endl;
        exit(EXIT_FAILURE);
    }

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);

    shader = make_shader(
        "../shaders/vertex.txt",
        "../shaders/fragment.txt"
    );

    // triangle = new Triangle();
    // cube = new Cube();
    tree = new Tree();
}

Engine::~Engine() {
    
    // delete triangle;
    // delete cube;
    delete tree;
    glDeleteProgram(shader);
    glfwTerminate(); 
}

void Engine::run() {
    lastFrameTime = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {

        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastFrameTime;
        deltaTime = std::min(deltaTime, 0.1f);
        lastFrameTime = currentTime;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(shader);
        updateProjection();
        updateLight();
        draw(deltaTime);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void Engine::draw(float dt) {
    // triangle->update(dt);
    // cube->update(dt);
    tree->update(dt);
    // triangle->draw(shader);
    // cube->draw(shader);
    tree->draw(shader);
}

void Engine::updateProjection() {
    int width;
    int height;
    glfwGetFramebufferSize(window, &width, &height);
    if (height == 0) return;

    glViewport(0, 0, width, height);
    float aspectRatio = (float)width / (float)height;
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), cameraUp);
    glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
}

void Engine::updateLight() {
    glUniform3fv(glGetUniformLocation(shader, "lightPos"), 1, glm::value_ptr(lightPos));
    glUniform3fv(glGetUniformLocation(shader, "lightColor"), 1, glm::value_ptr(lightColor));
}
