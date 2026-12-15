#include "renderer.h"

#include <glm/ext/matrix_transform.hpp>

Renderer::Renderer()
{}

void Renderer::init()
{
    shader.load("shaders/vertex.glsl", "shaders/fragment.glsl");
}

void Renderer::beginFrame(Camera &camera)
{
    view = &(camera.getViewMatrix());
    projection = &(camera.getProjectionMatrix());
}

void Renderer::draw(Mesh &mesh, Transform &transform, std::vector<Texture> &textures)
{
    // Bind all textures to their texture slots
    for (Texture &texture : textures) {
        texture.bind();
    }

    shader.use();

    // Set texture uniforms
    for (Texture &texture : textures) {
        shader.setInt(texture.getName(), texture.getIndex());
    }

    glm::mat4 mvp = transform.getModel();
    if (view) {
        mvp = (*view) * mvp;
    }
    if (projection) {
        mvp = (*projection) * mvp;
    }

    shader.setMat4("mvp", mvp);

    mesh.draw();
}