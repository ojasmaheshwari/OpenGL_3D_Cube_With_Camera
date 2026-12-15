#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/glm.hpp>

class Transform
{
public:
    Transform();

    void scale(float a, float b, float c);
    void rotate(float angle, float x, float y, float z);
    void translate(float a, float b, float c);

    const glm::mat4& getModel() const;

    const glm::vec3 getPosition() const;

private:
    glm::mat4 model;

    // scaling coefficients
    float scale_x = 1.0f;
    float scale_y = 1.0f;
    float scale_z = 1.0f;

    // rotation coefficients
    float rotate_angle = 0.0f;
    float rotate_x = 1.0f;
    float rotate_y = 0.0f;
    float rotate_z = 0.0f;

    // translation coefficients
    float translate_x = 0.0f;
    float translate_y = 0.0f;
    float translate_z = 0.0f;

    void build();
};

#endif // TRANSFORM_H
