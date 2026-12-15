#ifndef ENTITY_H
#define ENTITY_H

#include "Graphics/mesh.h"
#include "Math/transform.h"

class Renderer;
class Scene;

class Entity
{
public:
    Entity(const Scene &scene);
    virtual ~Entity() = default;

    virtual void draw(Renderer &renderer) = 0;

    Transform& getTransform();
    const Transform& getTransform() const;

protected:
    const Scene &scene;

    Mesh mesh;
    Transform transform;
};

#endif // ENTITY_H
