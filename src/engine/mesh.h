#pragma once
#include <vector>
#include <GL/glew.h>

struct Mesh {
    unsigned int VAO; 
    unsigned int VBO;
    int vertexCount;
    GLenum mode;

    Mesh(const std::vector<float>& vertices, GLenum mode);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw();
};
