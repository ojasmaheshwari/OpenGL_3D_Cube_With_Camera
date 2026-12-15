#include "scene.h"

Scene::Scene(Camera &&camera)
    :   camera(std::move(camera))
{}

Camera& Scene::getCamera()
{
    return camera;
}