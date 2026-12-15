#ifndef CUBE_H
#define CUBE_H

#include "entity.h"
#include "Graphics/texture.h"

class Scene;

class Cube : public Entity
{
public:
    Cube(const Scene &scene);

    void draw(Renderer &renderer) override;

private:

    std::vector<Texture> textures;
};

#endif // CUBE_H
