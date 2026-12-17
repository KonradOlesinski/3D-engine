#include "Lighting.hpp"

#include <algorithm>

#include <GL/gl.h>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace
{
GLenum toGlShadingModel(ShadingModel model)
{
    return model == ShadingModel::Flat ? GL_FLAT : GL_SMOOTH;
}

glm::vec3 safeNormalize(const glm::vec3& value, const glm::vec3& fallback)
{
    const float length = glm::length(value);
    if (length < 0.0001f) {
        return fallback;
    }

    return value / length;
}
}

LightingSettings& LightingSystem::settings()
{
    return settings_;
}

const LightingSettings& LightingSystem::settings() const
{
    return settings_;
}

void LightingSystem::apply() const
{
    glShadeModel(toGlShadingModel(settings_.shadingModel));

    if (settings_.normalizeNormals) {
        glEnable(GL_NORMALIZE);
    } else {
        glDisable(GL_NORMALIZE);
    }

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, glm::value_ptr(settings_.globalAmbient));
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, settings_.useTwoSidedLighting ? GL_TRUE : GL_FALSE);

    if (!settings_.enabled || !settings_.primaryLight.enabled) {
        glDisable(GL_LIGHT0);
        glDisable(GL_LIGHTING);
        return;
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    const LightSource& light = settings_.primaryLight;
    glLightfv(GL_LIGHT0, GL_AMBIENT, glm::value_ptr(light.ambient));
    glLightfv(GL_LIGHT0, GL_DIFFUSE, glm::value_ptr(light.diffuse));
    glLightfv(GL_LIGHT0, GL_SPECULAR, glm::value_ptr(light.specular));

    if (light.type == LightType::Directional) {
        const glm::vec3 vectorToLight = safeNormalize(-light.direction, glm::vec3(0.0f, 1.0f, 0.0f));
        const glm::vec4 directionalPosition(vectorToLight, 0.0f);
        glLightfv(GL_LIGHT0, GL_POSITION, glm::value_ptr(directionalPosition));
        glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.0f);
        glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.0f);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 180.0f);
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 0.0f);
    } else {
        const glm::vec4 positionalLight(light.position, 1.0f);
        glLightfv(GL_LIGHT0, GL_POSITION, glm::value_ptr(positionalLight));

        glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, std::max(0.0f, light.constantAttenuation));
        glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, std::max(0.0f, light.linearAttenuation));
        glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, std::max(0.0f, light.quadraticAttenuation));

        if (light.type == LightType::Spotlight) {
            const glm::vec3 direction = safeNormalize(light.direction, glm::vec3(0.0f, -1.0f, 0.0f));
            glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, glm::value_ptr(direction));
            glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, std::clamp(light.spotCutoffDegrees, 0.0f, 90.0f));
            glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, std::clamp(light.spotExponent, 0.0f, 128.0f));
        } else {
            glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 180.0f);
            glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 0.0f);
        }
    }
}

void LightingSystem::applyMaterial(const Material& material)
{
    const GLfloat shininess = std::clamp(material.shininess, 0.0f, 128.0f);

    if (material.colorTracksAmbientAndDiffuse) {
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glColor4fv(glm::value_ptr(material.diffuse));
    } else {
        glDisable(GL_COLOR_MATERIAL);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(material.ambient));
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(material.diffuse));
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(material.specular));
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(material.emission));
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

const char* toString(LightType type)
{
    switch (type) {
    case LightType::Directional:
        return "kierunkowe";
    case LightType::Point:
        return "punktowe";
    case LightType::Spotlight:
        return "stozkowe";
    }

    return "nieznane";
}

const char* toString(ShadingModel model)
{
    switch (model) {
    case ShadingModel::Flat:
        return "flat";
    case ShadingModel::Smooth:
        return "smooth";
    }

    return "nieznane";
}
