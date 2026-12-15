#include "transform.h"
#include <glm/gtc/matrix_transform.hpp>

Transform::Transform()
    :   model(1.0f)
{
}

void Transform::scale(float a, float b, float c)
{
    scale_x = a;
    scale_y = b;
    scale_z = c;

    build();
}

void Transform::rotate(float angle, float x, float y, float z)
{
    rotate_angle = angle;
    rotate_x = x;
    rotate_y = y;
    rotate_z = z;

    build();
}

void Transform::translate(float a, float b, float c)
{
    translate_x = a;
    translate_y = b;
    translate_z = c;

    build();
}

const glm::mat4& Transform::getModel() const
{
    return model;
}

void Transform::build()
{
    // Scale, rotate, translate
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(translate_x, translate_y, translate_z));
    model = glm::rotate(model, glm::radians(rotate_angle), glm::vec3(rotate_x, rotate_y, rotate_z));
    model = glm::scale(model, glm::vec3(scale_x, scale_y, scale_z));
}

const glm::vec3 Transform::getPosition() const
{
    return glm::vec3(translate_x, translate_y, translate_z);
}