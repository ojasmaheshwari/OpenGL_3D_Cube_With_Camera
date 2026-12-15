#ifndef APPLICATION_H
#define APPLICATION_H

#include "Graphics/camera.h"
#include "Graphics/renderer.h"

class GLFWwindow;
class Scene;

class Application
{
public:
    Application();
    ~Application();

    void run();

    Scene* getScene();
    void setScene(Scene *scene);

    float getDeltaTime() const;
    unsigned int getWidth() const;
    unsigned int getHeight() const;
    GLFWwindow* getWindow();

private:

    void initializeGlfwAndGLAD();

    void processInput();
    void update();
    void draw();

    GLFWwindow *window;

    const unsigned int width = 800;
    const unsigned int height = 600;
    const char *title = "Application";

    bool running = true;

    Scene *currentScene;
    Renderer renderer;

    // Delta time
    float prevTime = 0;
    float deltaTime = 0;
};

#endif // APPLICATION_H
