#include "entity.h"

Entity::Entity(const Scene &scene)
    :   scene(scene)
{}

Transform& Entity::getTransform()
{
    return transform;
}

const Transform& Entity::getTransform() const
{
    return transform;
}