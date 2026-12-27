#pragma once
#include <memory>
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "engine/mesh.h"
#include "engine/triangle.h"

struct Object {
    std::unique_ptr<Mesh> mesh;
    std::vector<Triangle> triangles; // in the object's own coordinates
    
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);
    glm::vec3 rotation = glm::vec3(0.0f);


    Object(const std::vector<float>& vertices, GLenum m = GL_TRIANGLES);
    virtual ~Object() = default;

    void move(float x, float y, float z);
    void setPosition(float x, float y, float z);
    void setScale(float x, float y, float z);
    void rotate(float phi, float theta, float psi);

    virtual void update(float dt) {}
    glm::mat4 modelMatrix() const;
    void draw(unsigned int shader);

};
