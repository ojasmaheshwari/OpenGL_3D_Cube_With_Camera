#ifndef SCENE_H
#define SCENE_H

class Scene
{
public:
    Scene();
    virtual ~Scene() = default;

    virtual void processInput() = 0;
    virtual void update() = 0;
    virtual void draw() = 0;
};

#endif // SCENE_H
