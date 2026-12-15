#include "application.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdexcept>

#include "Scenes/gamescene.h"

Application::Application()
{
    initializeGlfwAndGLAD();
    renderer.init();

    currentScene = new GameScene(*this);
}

Application::~Application()
{
    delete currentScene;
}

void Application::initializeGlfwAndGLAD()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (window == NULL) {
        glfwTerminate();
        throw std::runtime_error("[Application] glfwCreateWindow() failed");
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        throw std::runtime_error("[Application] Failed to initialize GLAD");
    }

    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);

    // glfwSetFramebufferSizeCallback(window, );

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
}

void Application::run()
{
    while (running && !glfwWindowShouldClose(window)) {
        processInput();
        update();
        draw();
    }
}

Scene* Application::getScene()
{
    return currentScene;
}

void Application::setScene(Scene *scene)
{
    if (currentScene) delete currentScene;
    currentScene = scene;
}

void Application::processInput()
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        running = false;
        glfwSetWindowShouldClose(window, true);
    }

    currentScene->processInput();
}

void Application::update()
{
    float currentTime = glfwGetTime();
    deltaTime = currentTime - prevTime;
    prevTime = currentTime;

    currentScene->update();
}

void Application::draw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderer.beginFrame(currentScene->getCamera());

    currentScene->draw(renderer);

    glfwSwapBuffers(window);
    glfwPollEvents();
}

float Application::getDeltaTime() const
{
    return deltaTime;
}

unsigned int Application::getWidth() const
{
    return width;
}

unsigned int Application::getHeight() const
{
    return height;
}

GLFWwindow* Application::getWindow()
{
    return window;
}