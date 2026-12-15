#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "gamescene.h"
#include "Application/application.h"
#include "Entities/cube.h"
#include "Graphics/renderer.h"

GameScene::GameScene(Application &app)
    :   Scene(Camera(app.getWidth(), app.getHeight())),
        app(app)
{
    camera.moveTo(0, 0, 4.0f);
    camera.registerCallbacks(app.getWindow());
    camera.setSpeed(5.0f);

    entities.emplace_back(
        new Cube(*this)
    );
}

GameScene::~GameScene()
{}

void GameScene::processInput()
{
    camera.glfw_keyboard_callback(app.getWindow(), app.getDeltaTime());
}

void GameScene::update()
{
}

void GameScene::draw(Renderer &renderer)
{
    entities[0]->getTransform().rotate(glfwGetTime() * 45.0f, 1.0f, 0.5f, 1.0f);
    for (auto &entity : entities) {
        entity->draw(renderer);
    }
}