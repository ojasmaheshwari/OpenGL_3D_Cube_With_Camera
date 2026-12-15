#ifndef GAMESCENE_H
#define GAMESCENE_H

#include "scene.h"
#include "Entities/entity.h"

#include <vector>

class Application;

class GameScene : public Scene
{
public:
    GameScene(Application &app);
    ~GameScene();

    void processInput() override;
    void update() override;
    void draw(Renderer &renderer) override;

private:

    Application &app;

    std::vector<Entity*> entities;

    std::array<glm::vec3, 27> cubeTranslations;
};

#endif // GAMESCENE_H
