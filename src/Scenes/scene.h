#ifndef SCENE_H
#define SCENE_H

#include "Graphics/camera.h"

class Renderer;
class Entity;

class Scene
{
public:
    Scene(Camera &&camera);
    virtual ~Scene() = default;

    virtual void processInput() = 0;
    virtual void update() = 0;
    virtual void draw(Renderer &renderer) = 0;

    Camera& getCamera();

protected:

    Camera camera;
};

#endif // SCENE_H
