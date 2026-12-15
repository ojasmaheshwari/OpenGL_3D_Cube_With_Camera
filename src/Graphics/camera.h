#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>

class GLFWwindow;

class Camera
{
public:
    Camera(unsigned int screen_width, unsigned int screen_height);

    void moveTo(float x, float y, float z);
    void moveForward();
    void moveLeft();
    void moveRight();
    void moveBackward();

    void rotate(float pitch, float yaw);
    void zoom(float value);

    void setFov(float fovA);
    void setNear(float nearA);
    void setFar(float farA);
    void setSpeed(float speedA);
    void setSensitivity(float sensitivityA);

    void glfw_keyboard_callback(GLFWwindow *window, float deltaTime);
    void glfw_mouse_callback(GLFWwindow *window, double xpos, double ypos);
    void glfw_scroll_callback(GLFWwindow *window, double xoffset, double yoffset);

    void registerCallbacks(GLFWwindow *window);

    const glm::mat4& getVPMatrix() const;
    const glm::mat4& getViewMatrix() const;
    const glm::mat4& getProjectionMatrix() const;

private:

    glm::mat4 view;
    glm::mat4 projection;
    glm::mat4 VP;

    float fov = 45.0f;
    float near = 0.1f;
    float far = 100.0f;
    unsigned int screen_width;
    unsigned int screen_height;

    glm::vec3 cameraPos{0.0f, 0.0f, 0.0f};
    glm::vec3 cameraFront{0.0f, 0.0f, -1.0f};
    glm::vec3 cameraUp{0.0f, 1.0f, 0.0f};

    float speed = 2.5f;
    float sensitivity = 0.1f;

    void build();

    float currentPitch = 0.0f;
    float currentYaw = -90.0f;

    // whether it's the first mouse movement
    bool firstMouse = true;
    float lastMouseX;
    float lastMouseY;
};

#endif // CAMERA_H
