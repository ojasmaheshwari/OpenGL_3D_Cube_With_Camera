#include "camera.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/ext/matrix_transform.hpp>

Camera::Camera(unsigned int screen_width, unsigned int screen_height)
    :   screen_width(screen_width), screen_height(screen_height),
        view(glm::identity<glm::mat4>()),
        projection(glm::identity<glm::mat4>()),
        lastMouseX(screen_width / 2),
        lastMouseY(screen_height / 2)
{
    build();
}

const glm::mat4& Camera::getVPMatrix() const
{
    return VP;
}

const glm::mat4& Camera::getViewMatrix() const
{
    return view;
}

const glm::mat4& Camera::getProjectionMatrix() const
{
    return projection;
}

void Camera::build()
{
    projection = glm::perspective(
        glm::radians(fov),
        float(screen_width) / float(screen_height),
        near,
        far
    );
    view = glm::lookAt(
        cameraPos,
        cameraPos + cameraFront,
        cameraUp
    );
    VP = projection * view;
}

void Camera::moveTo(float x, float y, float z)
{
    cameraPos = glm::vec3(x, y, z);

    build();
}

void Camera::moveForward()
{
    cameraPos.z -= speed;

    build();
}

void Camera::moveLeft()
{
    cameraPos.x -= speed;

    build();
}

void Camera::moveRight()
{
    cameraPos.x += speed;

    build();
}

void Camera::moveBackward()
{
    cameraPos.z += speed;

    build();
}

void Camera::setFov(float fovA)
{
    fov = fovA;

    build();
}

void Camera::setNear(float nearA)
{
    near = nearA;

    build();
}

void Camera::setFar(float farA)
{
    far = farA;

    build();
}

void Camera::setSpeed(float speedA)
{
    speed = speedA;

    build();
}

void Camera::setSensitivity(float sensitivityA)
{
    sensitivity = sensitivityA;

    build();
}

void Camera::rotate(float pitch, float yaw)
{
    currentPitch += pitch;
    currentYaw += yaw;

    currentPitch = std::max(std::min(currentPitch, 89.0f), -89.0f);

    glm::vec3 direction;
    direction.x = cos(glm::radians(currentYaw)) * cos(glm::radians(currentPitch));
    direction.y = sin(glm::radians(currentPitch));
    direction.z = sin(glm::radians(currentYaw)) * cos(glm::radians(currentPitch));

    cameraFront = glm::normalize(direction);

    build();
}

void Camera::zoom(float value)
{
    fov += value;
    fov = std::max(std::min(fov, 45.0f), 1.0f);

    build();
}

void Camera::glfw_keyboard_callback(GLFWwindow *window, float deltaTime)
{
    glm::vec3 rightVec = glm::normalize(glm::cross(cameraFront, cameraUp));

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        cameraPos += cameraFront * speed * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        cameraPos -= cameraFront * speed * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        cameraPos -= rightVec * speed * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        cameraPos += rightVec * speed * deltaTime;
    }

    build();
}

void Camera::glfw_mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
    if (firstMouse) {
        lastMouseX = xpos;
        lastMouseY = ypos;
        firstMouse = false;
    }

    float xOffset = (xpos - lastMouseX) * sensitivity;
    float yOffset = (lastMouseY - ypos) * sensitivity;

    lastMouseX = xpos;
    lastMouseY = ypos;

    rotate(yOffset, xOffset);
}

void Camera::glfw_scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    zoom(yoffset);
}

void Camera::registerCallbacks(GLFWwindow *window)
{
    glfwSetWindowUserPointer(window, this);

    glfwSetCursorPosCallback(window,
        [](GLFWwindow *window, double xpos, double ypos) {
            auto *camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
            camera->glfw_mouse_callback(window, xpos, ypos);
        }
    );

    glfwSetScrollCallback(window,
        [](GLFWwindow *window, double xoffset, double yoffset) {
            auto *camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
            camera->glfw_scroll_callback(window, xoffset, yoffset);
        }
    );

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}