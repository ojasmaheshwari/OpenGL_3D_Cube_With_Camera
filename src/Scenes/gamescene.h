#ifndef GAMESCENE_H
#define GAMESCENE_H

#include "scene.h"
#include "Graphics/shader.h"
#include "Graphics/mesh.h"
#include "Graphics/camera.h"
#include "Graphics/texture.h"

#include <vector>

class Application;

class GameScene : public Scene
{
public:
    GameScene(Application &app);
    ~GameScene();

    void processInput() override;
    void update() override;
    void draw() override;

private:

    Application &app;

    std::vector<float> vertices;

    Shader shader;
    Mesh mesh;
    Camera camera;

    Texture texture0;
    Texture texture1;
};

#endif // GAMESCENE_H
