#include "Observer.hpp"

#include <algorithm>
#include <cmath>

#include <glm/ext/matrix_transform.hpp>
#include <glm/geometric.hpp>

namespace
{
constexpr float kMaxPitchRadians = 1.48f;
}

void Observer::setTarget(const glm::vec3& target)
{
    target_ = target;
}

void Observer::setUpVector(const glm::vec3& upVector)
{
    if (glm::length(upVector) < 0.0001f) {
        upVector_ = glm::vec3(0.0f, 1.0f, 0.0f);
        return;
    }

    upVector_ = glm::normalize(upVector);
}

void Observer::setDistanceLimits(float minDistance, float maxDistance)
{
    minDistance_ = std::max(0.1f, minDistance);
    maxDistance_ = std::max(minDistance_, maxDistance);
    distance_ = std::clamp(distance_, minDistance_, maxDistance_);
}

void Observer::setOrbit(float yawRadians, float pitchRadians, float distance)
{
    yawRadians_ = yawRadians;
    pitchRadians_ = pitchRadians;
    clampPitch();
    distance_ = std::clamp(distance, minDistance_, maxDistance_);
}

void Observer::orbit(float yawDeltaRadians, float pitchDeltaRadians)
{
    yawRadians_ += yawDeltaRadians;
    pitchRadians_ += pitchDeltaRadians;
    clampPitch();
}

void Observer::zoom(float deltaDistance)
{
    distance_ = std::clamp(distance_ + deltaDistance, minDistance_, maxDistance_);
}

void Observer::follow(const glm::vec3& target)
{
    target_ = target;
}

void Observer::lookAtFrom(const glm::vec3& position, const glm::vec3& target, const glm::vec3& upVector)
{
    target_ = target;
    setUpVector(upVector);

    const glm::vec3 offset = position - target_;
    distance_ = std::max(glm::length(offset), 0.001f);

    yawRadians_ = std::atan2(offset.z, offset.x);
    pitchRadians_ = std::asin(std::clamp(offset.y / distance_, -1.0f, 1.0f));

    distance_ = std::clamp(distance_, minDistance_, maxDistance_);
    clampPitch();
}

glm::vec3 Observer::position() const
{
    const float cosPitch = std::cos(pitchRadians_);
    return target_ + glm::vec3(
        cosPitch * std::cos(yawRadians_) * distance_,
        std::sin(pitchRadians_) * distance_,
        cosPitch * std::sin(yawRadians_) * distance_
    );
}

const glm::vec3& Observer::target() const
{
    return target_;
}

float Observer::distance() const
{
    return distance_;
}

glm::mat4 Observer::viewMatrix() const
{
    return glm::lookAt(position(), target_, upVector_);
}

void Observer::clampPitch()
{
    pitchRadians_ = std::clamp(pitchRadians_, -kMaxPitchRadians, kMaxPitchRadians);
}
