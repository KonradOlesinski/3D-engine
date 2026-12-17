#pragma once

#include <glm/glm.hpp>

enum class LightType
{
    Directional,
    Point,
    Spotlight
};

enum class ShadingModel
{
    Flat,
    Smooth
};

struct Material
{
    glm::vec4 ambient {0.22f, 0.22f, 0.22f, 1.0f};
    glm::vec4 diffuse {0.75f, 0.75f, 0.75f, 1.0f};
    glm::vec4 specular {0.45f, 0.45f, 0.45f, 1.0f};
    glm::vec4 emission {0.0f, 0.0f, 0.0f, 1.0f};
    float shininess = 32.0f;
    bool colorTracksAmbientAndDiffuse = false;
};

struct LightSource
{
    bool enabled = true;
    LightType type = LightType::Point;
    glm::vec4 ambient {0.08f, 0.08f, 0.08f, 1.0f};
    glm::vec4 diffuse {0.95f, 0.95f, 0.92f, 1.0f};
    glm::vec4 specular {1.0f, 1.0f, 1.0f, 1.0f};
    glm::vec3 position {6.0f, 7.5f, 6.0f};
    glm::vec3 direction {-0.55f, -1.0f, -0.45f};
    float constantAttenuation = 1.0f;
    float linearAttenuation = 0.06f;
    float quadraticAttenuation = 0.01f;
    float spotCutoffDegrees = 28.0f;
    float spotExponent = 38.0f;
};

struct LightingSettings
{
    bool enabled = true;
    bool normalizeNormals = true;
    bool useTwoSidedLighting = false;
    glm::vec4 globalAmbient {0.20f, 0.20f, 0.23f, 1.0f};
    ShadingModel shadingModel = ShadingModel::Smooth;
    LightSource primaryLight;
};

class LightingSystem
{
public:
    LightingSettings& settings();
    const LightingSettings& settings() const;

    void apply() const;

    static void applyMaterial(const Material& material);

private:
    LightingSettings settings_;
};

const char* toString(LightType type);
const char* toString(ShadingModel model);
