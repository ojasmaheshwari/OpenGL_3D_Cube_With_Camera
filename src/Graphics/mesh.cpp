#include "mesh.h"
#include <cassert>

Mesh::Mesh() = default;

Mesh::Mesh(std::span<const float> vertices)
    :   vertices(vertices)
{
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size_bytes(), vertices.data(), GL_STATIC_DRAW);
}

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

Mesh::Mesh(Mesh &&other) noexcept
    :   VAO(other.VAO),
        VBO(other.VBO),
        numComponents(other.numComponents),
        vertices(other.vertices)
{
    other.VAO = 0;
    other.VBO = 0;
}

Mesh& Mesh::operator=(Mesh &&other) noexcept
{
    if (this == &other) {
        return *this;
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    VAO = other.VAO;
    VBO = other.VBO;
    numComponents = other.numComponents;
    vertices = other.vertices;

    other.VAO = 0;
    other.VBO = 0;

    return *this;
}

void Mesh::bind()
{
    glBindVertexArray(VAO);
}

void Mesh::draw()
{
    assert(numComponents != 0);

    bind();
    glDrawArrays(GL_TRIANGLES, 0, vertices.size() / numComponents);
}

void Mesh::setAttribute(
    GLuint index,
    GLint size,
    GLenum type,
    GLboolean normalized,
    GLsizei stride,
    void *pointer
)
{
    glVertexAttribPointer(index, size, type, normalized, stride, pointer);
    glEnableVertexAttribArray(index);

    numComponents += size;
}