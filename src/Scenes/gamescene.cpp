#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "gamescene.h"
#include "Graphics/texture.h"
#include "Math/transform.h"
#include "Application/application.h"

GameScene::GameScene(Application &app)
    :   app(app),
        shader("shaders/vertex.glsl", "shaders/fragment.glsl"),
        camera(app.getWidth(), app.getHeight()),
        texture0("res/container.jpg", GL_RGB, 0),
        texture1("res/awesomeface.png", GL_RGBA, 1, true)
{
    vertices = std::vector<float>({
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
    });

    mesh = std::move(Mesh(vertices));
    mesh.setAttribute(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    mesh.setAttribute(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

    texture0.bind();
    texture1.bind();

    shader.use();
    shader.setInt("texture0", 0);
    shader.setInt("texture1", 1);

    camera.registerCallbacks(app.getWindow());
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

void GameScene::draw()
{
    shader.use();

    Transform transform;
    transform.rotate((float)glfwGetTime() * 50.0f, 1, 0, 0);
    transform.translate(0, 0, -2);
    transform.scale(0.75, 0.75, 0.75);

    shader.setMat4("mvp", camera.getVPMatrix() * transform.getModel());

    mesh.draw();
}