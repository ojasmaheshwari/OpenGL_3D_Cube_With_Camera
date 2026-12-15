#ifndef RENDERER_H
#define RENDERER_H

#include "mesh.h"
#include "shader.h"
#include "Math/transform.h"
#include "texture.h"
#include "camera.h"

class Renderer
{
public:
    Renderer();

    void beginFrame(Camera &camera);
    void draw(Mesh &mesh, Transform &transform, std::vector<Texture> &textures);
    void init();

private:

    Shader shader;

    const glm::mat4 *view = nullptr;
    const glm::mat4 *projection = nullptr;
};

#endif // RENDERER_H
