#pragma once

#include <glm/glm.hpp>

class Observer
{
public:
    Observer() = default;

    void setTarget(const glm::vec3& target);
    void setUpVector(const glm::vec3& upVector);
    void setDistanceLimits(float minDistance, float maxDistance);
    void setOrbit(float yawRadians, float pitchRadians, float distance);
    void orbit(float yawDeltaRadians, float pitchDeltaRadians);
    void zoom(float deltaDistance);
    void follow(const glm::vec3& target);
    void lookAtFrom(const glm::vec3& position, const glm::vec3& target, const glm::vec3& upVector);

    [[nodiscard]] glm::vec3 position() const;
    [[nodiscard]] const glm::vec3& target() const;
    [[nodiscard]] float distance() const;
    [[nodiscard]] glm::mat4 viewMatrix() const;

private:
    void clampPitch();

    glm::vec3 target_ {0.0f, 0.0f, 0.0f};
    glm::vec3 upVector_ {0.0f, 1.0f, 0.0f};
    float yawRadians_ = 0.7f;
    float pitchRadians_ = 0.45f;
    float distance_ = 10.0f;
    float minDistance_ = 2.5f;
    float maxDistance_ = 35.0f;
};
