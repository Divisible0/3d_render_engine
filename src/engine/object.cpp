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

// Box the object never leaves while it turns
Box Object::reach() const {
    glm::mat3 rotations[3];
    for (int axis = 0; axis < 3; axis++) {
        glm::vec3 direction(0.0f);
        direction[axis] = 1.0f;
        rotations[axis] = glm::mat3(glm::rotate(glm::mat4(1.0f), glm::radians(rotation[axis]), direction));
    }

    Box box;
    for (const Triangle& triangle : triangles) {
        for (glm::vec3 corner : {triangle.a, triangle.b, triangle.c}) {
            glm::vec3 center = corner * scale;
            glm::vec3 halfSize(0.0f);

            // Same order as in modelMatrix
            for (int axis : {2, 1, 0}) {
                if (turning[axis] == 0.0f) {
                    const glm::mat3& r = rotations[axis];
                    center = r * center;
                    halfSize = glm::mat3(glm::abs(r[0]), glm::abs(r[1]), glm::abs(r[2])) * halfSize;
                    continue;
                }

                // It gets to every angle, so the corner can be anywhere on a circle
                int u = (axis + 1) % 3;
                int v = (axis + 2) % 3;
                glm::vec3 farthest = glm::abs(center) + halfSize;
                center[u] = center[v] = 0.0f;
                halfSize[u] = halfSize[v] = glm::length(glm::vec2(farthest[u], farthest[v]));
            }
            box.add(position + center - halfSize);
            box.add(position + center + halfSize);
        }
    }
    return box;
}

void Object::draw(unsigned int shader) {
    glm::mat4 model = modelMatrix();
    glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, glm::value_ptr(model));
    mesh->draw();

}
