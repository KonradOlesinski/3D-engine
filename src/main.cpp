#include "Engine.hpp"
#include "GameObject.hpp"
#include "Lighting.hpp"
#include "Observer.hpp"
#include "PrimitiveRenderer.hpp"

#include <array>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

#include <glm/ext/matrix_transform.hpp>
#include <glm/geometric.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <GL/gl.h>

struct DemoState;

namespace
{
bool consumeKeyPress(const Engine& engine, std::array<bool, 512>& keyLatch, int key)
{
    if (key < 0 || key >= static_cast<int>(keyLatch.size())) {
        return false;
    }

    const bool isDown = engine.isKeyDown(key);
    const bool wasPressed = isDown && !keyLatch[static_cast<std::size_t>(key)];
    keyLatch[static_cast<std::size_t>(key)] = isDown;
    return wasPressed;
}

std::string buildWindowTitle(const DemoState& demoState, const Engine& engine);
}

struct DemoState
{
    Observer observer;
    LightingSystem lighting;
    GameObject sceneRoot {"Root"};
    Player* player = nullptr;
    GameObject* earthOrbit = nullptr;
    GameObject* moonOrbit = nullptr;
    TexturedCubeObject* transformCube = nullptr;
    TexturedPyramidObject* playerMarker = nullptr;
    TexturedSphereObject* lightMarker = nullptr;
    TexturedSphereObject* sun = nullptr;
    TexturedPyramidObject* temple = nullptr;
    float elapsedTime = 0.0f;
    float earthOrbitDegrees = 0.0f;
    float moonOrbitDegrees = 0.0f;
    float lightOrbitDegrees = 0.0f;
    bool followPlayer = true;
    std::array<bool, 512> keyLatch {};
    glm::vec2 lastMousePos {0.0f, 0.0f};
    bool firstMouse = true;
    std::string titleBase = "Silnik 3D";
};

int main()
{
    EngineConfig config;
    config.windowTitle = "Silnik 3D - OpenGL";
    config.width = 1280;
    config.height = 720;
    config.targetFps = 60;
    config.enableDepthBuffer = true;
    config.enableDoubleBuffer = true;
    config.projection = ProjectionType::Perspective;
    config.clearColor = glm::vec4(0.05f, 0.07f, 0.10f, 1.0f);

    Engine engine(config);
    DemoState demoState;

    demoState.observer.setDistanceLimits(4.0f, 26.0f);
    demoState.observer.lookAtFrom(
        glm::vec3(9.0f, 6.5f, 9.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    demoState.lighting.settings().globalAmbient = glm::vec4(0.22f, 0.22f, 0.26f, 1.0f);
    demoState.lighting.settings().shadingModel = ShadingModel::Smooth;
    demoState.lighting.settings().primaryLight.type = LightType::Point;
    demoState.lighting.settings().primaryLight.position = glm::vec3(5.5f, 7.0f, 5.5f);
    demoState.lighting.settings().primaryLight.direction = glm::vec3(-0.55f, -1.0f, -0.45f);
    demoState.lighting.settings().primaryLight.constantAttenuation = 1.0f;
    demoState.lighting.settings().primaryLight.linearAttenuation = 0.055f;
    demoState.lighting.settings().primaryLight.quadraticAttenuation = 0.009f;

    TexturedPlaneObject& ground = demoState.sceneRoot.emplaceChild<TexturedPlaneObject>(
        "Ground",
        30.0f,
        30.0f,
        "assets/textures/texture_grass.ppm"
    );
    ground.transform().position = glm::vec3(0.0f, -0.02f, 0.0f);
    ground.material().ambient = glm::vec4(0.92f, 0.92f, 0.92f, 1.0f);
    ground.material().diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    ground.material().specular = glm::vec4(0.08f, 0.08f, 0.08f, 1.0f);
    ground.material().shininess = 6.0f;
    ground.setTextureScale(11.0f);

    TexturedSphereObject& sun = demoState.sceneRoot.emplaceChild<TexturedSphereObject>(
        "Sun",
        1.15f,
        32,
        20,
        "assets/textures/texture_sun.ppm"
    );
    sun.transform().position = glm::vec3(0.0f, 2.3f, 0.0f);
    sun.material().ambient = glm::vec4(0.94f, 0.90f, 0.82f, 1.0f);
    sun.material().diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    sun.material().specular = glm::vec4(0.26f, 0.22f, 0.10f, 1.0f);
    sun.material().emission = glm::vec4(0.35f, 0.22f, 0.04f, 1.0f);
    sun.material().shininess = 8.0f;
    sun.setTextureScale(1.0f);
    demoState.sun = &sun;

    GameObject& earthOrbit = sun.emplaceChild<GameObject>("EarthOrbit");
    TexturedSphereObject& earth = earthOrbit.emplaceChild<TexturedSphereObject>(
        "Earth",
        0.55f,
        28,
        18,
        "assets/textures/texture_earth.ppm"
    );
    earth.transform().position = glm::vec3(4.2f, 0.0f, 0.0f);
    earth.material().ambient = glm::vec4(0.82f, 0.86f, 0.92f, 1.0f);
    earth.material().diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    earth.material().specular = glm::vec4(0.50f, 0.72f, 0.80f, 1.0f);
    earth.material().shininess = 46.0f;
    earth.setTextureScale(1.0f);
    demoState.earthOrbit = &earthOrbit;

    GameObject& moonOrbit = earth.emplaceChild<GameObject>("MoonOrbit");
    TexturedSphereObject& moon = moonOrbit.emplaceChild<TexturedSphereObject>(
        "Moon",
        0.22f,
        18,
        12,
        "assets/textures/texture_moon.ppm"
    );
    moon.transform().position = glm::vec3(1.35f, 0.0f, 0.0f);
    moon.material().ambient = glm::vec4(0.84f, 0.84f, 0.84f, 1.0f);
    moon.material().diffuse = glm::vec4(0.98f, 0.98f, 0.98f, 1.0f);
    moon.material().specular = glm::vec4(0.55f, 0.55f, 0.58f, 1.0f);
    moon.material().shininess = 24.0f;
    moon.setTextureScale(1.0f);
    demoState.moonOrbit = &moonOrbit;

    Player& player = demoState.sceneRoot.emplaceChild<Player>("Player", 1.2f);
    player.transform().position = glm::vec3(-5.0f, 0.8f, -3.5f);
    player.loadTextureFromFile("assets/textures/texture_player.ppm");
    player.material().ambient = glm::vec4(0.92f, 0.92f, 0.92f, 1.0f);
    player.material().diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    player.material().specular = glm::vec4(0.65f, 0.65f, 0.65f, 1.0f);
    player.material().shininess = 64.0f;
    player.setTextureScale(1.0f);
    demoState.player = &player;

    TexturedPyramidObject& playerMarker = player.emplaceChild<TexturedPyramidObject>(
        "PlayerMarker",
        0.55f,
        0.70f,
        "assets/textures/texture_chevron.ppm"
    );
    playerMarker.transform().position = glm::vec3(0.0f, 0.72f, 0.0f);
    playerMarker.material().ambient = glm::vec4(0.92f, 0.92f, 0.92f, 1.0f);
    playerMarker.material().diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    playerMarker.material().specular = glm::vec4(0.80f, 0.82f, 0.45f, 1.0f);
    playerMarker.material().emission = glm::vec4(0.08f, 0.10f, 0.02f, 1.0f);
    playerMarker.material().shininess = 18.0f;
    playerMarker.setTextureScale(1.0f);
    demoState.playerMarker = &playerMarker;

    TexturedCubeObject& transformCube = demoState.sceneRoot.emplaceChild<TexturedCubeObject>(
        "TransformCube",
        1.6f,
        "assets/textures/texture_crate.ppm"
    );
    transformCube.transform().position = glm::vec3(3.8f, 1.1f, 2.7f);
    transformCube.material().ambient = glm::vec4(0.80f, 0.80f, 0.80f, 1.0f);
    transformCube.material().diffuse = glm::vec4(0.96f, 0.96f, 0.96f, 1.0f);
    transformCube.material().specular = glm::vec4(0.60f, 0.60f, 0.60f, 1.0f);
    transformCube.material().shininess = 52.0f;
    transformCube.setTextureScale(1.0f);
    transformCube.setDrawOutline(true);
    demoState.transformCube = &transformCube;

    TexturedPyramidObject& temple = demoState.sceneRoot.emplaceChild<TexturedPyramidObject>(
        "Temple",
        2.4f,
        2.8f,
        "assets/textures/texture_stone.ppm"
    );
    temple.transform().position = glm::vec3(0.5f, 0.0f, -5.2f);
    temple.material().ambient = glm::vec4(0.90f, 0.90f, 0.90f, 1.0f);
    temple.material().diffuse = glm::vec4(0.98f, 0.98f, 0.98f, 1.0f);
    temple.material().specular = glm::vec4(0.35f, 0.28f, 0.22f, 1.0f);
    temple.material().shininess = 20.0f;
    temple.setTextureScale(1.0f);
    demoState.temple = &temple;

    TexturedSphereObject& lightMarker = demoState.sceneRoot.emplaceChild<TexturedSphereObject>(
        "LightMarker",
        0.22f,
        16,
        12,
        "assets/textures/texture_glow.ppm"
    );
    lightMarker.material().ambient = glm::vec4(0.95f, 0.95f, 0.90f, 1.0f);
    lightMarker.material().diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    lightMarker.material().specular = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    lightMarker.material().emission = glm::vec4(0.55f, 0.50f, 0.20f, 1.0f);
    lightMarker.material().shininess = 2.0f;
    lightMarker.setTextureScale(1.0f);
    demoState.lightMarker = &lightMarker;

    std::cout << "Sterowanie demo:\n";
    std::cout << "  LPM + ruch myszy  - orbitowanie kamera\n";
    std::cout << "  rolka myszy       - zoom kamery\n";
    std::cout << "  W/A/S/D           - ruch graczem\n";
    std::cout << "  L                 - zmiana typu swiatla (kierunkowe / punktowe / stozkowe)\n";
    std::cout << "  1 / 2             - cieniowanie flat / smooth\n";
    std::cout << "  TAB               - przelacz fokus kamery (gracz / centrum sceny)\n";
    std::cout << "  P                 - zmiana rzutowania\n";
    std::cout << "  ESC               - wyjscie\n";

    engine.setUpdateCallback([&](float deltaTime) {
        demoState.elapsedTime += deltaTime;
        demoState.earthOrbitDegrees += 24.0f * deltaTime;
        demoState.moonOrbitDegrees += 85.0f * deltaTime;
        demoState.lightOrbitDegrees += 42.0f * deltaTime;

        glm::vec2 currentMousePos = engine.mousePosition();
        if (demoState.firstMouse) {
            demoState.lastMousePos = currentMousePos;
            demoState.firstMouse = false;
        }
        glm::vec2 mouseDelta = currentMousePos - demoState.lastMousePos;
        demoState.lastMousePos = currentMousePos;

        if (engine.isMouseButtonDown(GLFW_MOUSE_BUTTON_LEFT)) {
            const float mouseSensitivity = 0.005f;
            demoState.observer.orbit(-mouseDelta.x * mouseSensitivity, mouseDelta.y * mouseSensitivity);
        }

        if (consumeKeyPress(engine, demoState.keyLatch, GLFW_KEY_1)) {
            demoState.lighting.settings().shadingModel = ShadingModel::Flat;
        }
        if (consumeKeyPress(engine, demoState.keyLatch, GLFW_KEY_2)) {
            demoState.lighting.settings().shadingModel = ShadingModel::Smooth;
        }
        if (consumeKeyPress(engine, demoState.keyLatch, GLFW_KEY_TAB)) {
            demoState.followPlayer = !demoState.followPlayer;
        }
        if (consumeKeyPress(engine, demoState.keyLatch, GLFW_KEY_L)) {
            LightType& lightType = demoState.lighting.settings().primaryLight.type;
            if (lightType == LightType::Directional) {
                lightType = LightType::Point;
            } else if (lightType == LightType::Point) {
                lightType = LightType::Spotlight;
            } else {
                lightType = LightType::Directional;
            }
        }

        demoState.observer.zoom(-engine.consumeScrollDeltaY() * 0.65f);

        if (demoState.player != nullptr) {
            demoState.player->handleInput(engine, deltaTime);
        }

        if (demoState.followPlayer && demoState.player != nullptr) {
            demoState.observer.follow(demoState.player->transform().position + glm::vec3(0.0f, 0.9f, 0.0f));
        } else {
            demoState.observer.follow(glm::vec3(0.0f, 1.8f, 0.0f));
        }

        if (demoState.earthOrbit != nullptr) {
            demoState.earthOrbit->transform().rotationDegrees.y = demoState.earthOrbitDegrees;
        }
        if (demoState.moonOrbit != nullptr) {
            demoState.moonOrbit->transform().rotationDegrees.y = demoState.moonOrbitDegrees;
        }
        if (demoState.sun != nullptr) {
            demoState.sun->transform().rotationDegrees.y += 10.0f * deltaTime;
        }
        if (demoState.temple != nullptr) {
            demoState.temple->transform().rotationDegrees.y = std::sin(demoState.elapsedTime * 0.35f) * 10.0f;
        }
        if (demoState.playerMarker != nullptr) {
            demoState.playerMarker->transform().rotationDegrees.y += 120.0f * deltaTime;
            demoState.playerMarker->transform().position.y = 0.72f + std::sin(demoState.elapsedTime * 2.8f) * 0.10f;
        }
        if (demoState.transformCube != nullptr) {
            demoState.transformCube->transform().position = glm::vec3(
                3.6f + std::sin(demoState.elapsedTime * 0.8f) * 1.3f,
                1.0f + std::sin(demoState.elapsedTime * 1.7f) * 0.55f,
                2.3f + std::cos(demoState.elapsedTime * 0.55f) * 1.0f
            );
            demoState.transformCube->transform().rotationDegrees = glm::vec3(
                20.0f + std::sin(demoState.elapsedTime * 1.1f) * 35.0f,
                demoState.elapsedTime * 80.0f,
                std::cos(demoState.elapsedTime * 0.9f) * 25.0f
            );
            demoState.transformCube->transform().scale = glm::vec3(
                1.0f + 0.30f * std::sin(demoState.elapsedTime * 1.9f),
                1.0f + 0.22f * std::cos(demoState.elapsedTime * 1.3f),
                1.0f + 0.18f * std::sin(demoState.elapsedTime * 1.5f + 0.6f)
            );
        }

        LightSource& light = demoState.lighting.settings().primaryLight;
        if (light.type == LightType::Directional) {
            const float phase = glm::radians(demoState.lightOrbitDegrees);
            light.direction = glm::normalize(glm::vec3(
                -0.55f + std::sin(phase) * 0.25f,
                -1.0f,
                -0.45f + std::cos(phase) * 0.20f
            ));
            if (demoState.lightMarker != nullptr) {
                demoState.lightMarker->transform().position = -light.direction * 7.0f + glm::vec3(0.0f, 1.5f, 0.0f);
            }
        } else if (light.type == LightType::Point) {
            const float orbitRadians = glm::radians(demoState.lightOrbitDegrees);
            light.position = glm::vec3(
                std::cos(orbitRadians) * 6.0f,
                4.8f + std::sin(orbitRadians * 1.7f) * 1.3f,
                std::sin(orbitRadians) * 6.0f
            );
            light.direction = glm::normalize(-light.position + glm::vec3(0.0f, 1.5f, 0.0f));
            if (demoState.lightMarker != nullptr) {
                demoState.lightMarker->transform().position = light.position;
            }
        } else {
            const glm::vec3 spotlightTarget = demoState.player != nullptr
                ? demoState.player->transform().position + glm::vec3(0.0f, 0.4f, 0.0f)
                : glm::vec3(0.0f, 0.5f, 0.0f);
            light.position = spotlightTarget + glm::vec3(0.0f, 4.0f, 0.0f);
            light.direction = glm::normalize(spotlightTarget - light.position);
            light.spotCutoffDegrees = 24.0f;
            light.spotExponent = 52.0f;
            if (demoState.lightMarker != nullptr) {
                demoState.lightMarker->transform().position = light.position;
            }
        }

        glfwSetWindowTitle(engine.window(), buildWindowTitle(demoState, engine).c_str());
        demoState.sceneRoot.update(deltaTime);
    });

    engine.setRenderCallback([&](Engine& currentEngine) {
        currentEngine.clear();

        currentEngine.setViewMatrix(demoState.observer.viewMatrix());

        currentEngine.setModelMatrix(glm::mat4(1.0f));
        currentEngine.applyMatrices();
        demoState.lighting.apply();

        const bool lightingWasEnabled = glIsEnabled(GL_LIGHTING) == GL_TRUE;
        if (lightingWasEnabled) {
            glDisable(GL_LIGHTING);
        }

        PrimitiveRenderer::drawAxes(4.0f);

        if (lightingWasEnabled) {
            glEnable(GL_LIGHTING);
        }

        demoState.sceneRoot.render(currentEngine);
    });

    engine.run();
    return 0;
}

namespace
{
std::string buildWindowTitle(const DemoState& demoState, const Engine& engine)
{
    std::ostringstream title;
    title
        << demoState.titleBase
        << " | kamera: " << (demoState.followPlayer ? "gracz" : "centrum")
        << " | swiatlo: " << toString(demoState.lighting.settings().primaryLight.type)
        << " | cieniowanie: " << toString(demoState.lighting.settings().shadingModel)
        << " | rzutowanie: " << (engine.projectionType() == ProjectionType::Perspective ? "perspective" : "ortho");
    return title.str();
}
}
