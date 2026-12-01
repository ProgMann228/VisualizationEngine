#pragma once

#include <glad/glad.h>

#include "Mesh.h"

class GPUMesh {

private:
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;

    GLsizei indexCount;

public:
    GPUMesh(const Mesh& mesh);
    ~GPUMesh();

    void draw() const;
};