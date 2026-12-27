#pragma once
#include <memory>
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "engine/box.h"
#include "engine/mesh.h"
#include "engine/triangle.h"

struct Object {
    std::unique_ptr<Mesh> mesh;
    std::vector<Triangle> triangles;
    
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 turning = glm::vec3(0.0f); // per second


    Object(const std::vector<float>& vertices, GLenum m = GL_TRIANGLES);

    void move(float x, float y, float z);
    void setPosition(float x, float y, float z);
    void setScale(float x, float y, float z);
    void rotate(float phi, float theta, float psi);

    void update(float dt);
    glm::mat4 modelMatrix() const;
    Box reach() const;
    void draw(unsigned int shader);

};
