#pragma once

#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>

struct Transform
{
    glm::vec3 position {0.0f, 0.0f, 0.0f};
    glm::vec3 rotationDegrees {0.0f, 0.0f, 0.0f};
    glm::vec3 scale {1.0f, 1.0f, 1.0f};

    [[nodiscard]] glm::mat4 matrix() const
    {
        glm::mat4 result(1.0f);
        result = glm::translate(result, position);
        result = glm::rotate(result, glm::radians(rotationDegrees.x), glm::vec3(1.0f, 0.0f, 0.0f));
        result = glm::rotate(result, glm::radians(rotationDegrees.y), glm::vec3(0.0f, 1.0f, 0.0f));
        result = glm::rotate(result, glm::radians(rotationDegrees.z), glm::vec3(0.0f, 0.0f, 1.0f));
        result = glm::scale(result, scale);
        return result;
    }

    void translate(const glm::vec3& delta)
    {
        position += delta;
    }

    void rotate(const glm::vec3& deltaDegrees)
    {
        rotationDegrees += deltaDegrees;
    }

    void scaleBy(const glm::vec3& scaleFactor)
    {
        scale *= scaleFactor;
    }
};
