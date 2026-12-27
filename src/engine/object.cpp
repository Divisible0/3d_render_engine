#include "engine/object.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


Object::Object(const std::vector<float>& vertices, GLenum m) {
    mesh = std::make_unique<Mesh>(vertices, m);

    if (m != GL_TRIANGLES) return;
    for (size_t i = 0; i + 29 < vertices.size(); i += 30) {
        auto corner = [&](size_t j) { return glm::vec3(vertices[j], vertices[j + 1], vertices[j + 2]); };
        triangles.push_back({corner(i), corner(i + 10), corner(i + 20)});
    }
}

void Object::move(float x, float y, float z) {
    position += glm::vec3(x, y, z);
}

void Object::setPosition(float x, float y, float z) {
    position = glm::vec3(x, y, z);
}

void Object::setScale(float x, float y, float z) {
    scale = glm::vec3(x, y, z);
}

void Object::rotate(float phi, float theta, float psi) {
    rotation += glm::vec3(phi, theta, psi);
}

void Object::update(float dt) {
    rotation += turning * dt;
}

glm::mat4 Object::modelMatrix() const {
    glm::mat4 model(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(rotation[0]), glm::vec3(1, 0, 0));
    model = glm::rotate(model, glm::radians(rotation[1]), glm::vec3(0, 1, 0));
    model = glm::rotate(model, glm::radians(rotation[2]), glm::vec3(0, 0, 1));
    model = glm::scale(model, scale);
    return model;
}

void Object::draw(unsigned int shader) {
    glm::mat4 model = modelMatrix();
    glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, glm::value_ptr(model));
    mesh->draw();

}
