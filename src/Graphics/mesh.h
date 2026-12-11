#ifndef MESH_H
#define MESH_H

#include <span>
#include <glad/glad.h>

class Mesh
{
public:
    Mesh();
    Mesh(std::span<const float> vertices);
    ~Mesh();

    Mesh(Mesh &&other) noexcept;
    Mesh& operator=(Mesh &&other) noexcept;

    Mesh(Mesh &other) = delete;
    Mesh operator=(Mesh &other) = delete;

    void bind();
    void draw();

    void setAttribute(
        GLuint index,
        GLint size,
        GLenum type,
        GLboolean normalized,
        GLsizei stride,
        void* pointer
    );

private:
    unsigned int VAO = 0;
    unsigned int VBO = 0;

    // Number of floats used by each vertex
    unsigned int numComponents = 0;
    std::span<const float> vertices;
};

#endif // MESH_H
