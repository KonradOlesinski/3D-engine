#include "Engine.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <stdexcept>
#include <thread>
#include <utility>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <GL/gl.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace
{
constexpr int kEscapeKey = GLFW_KEY_ESCAPE;
constexpr int kProjectionToggleKey = GLFW_KEY_P;
}

Engine::Engine(EngineConfig config)
    : config_(std::move(config))
{
}

Engine::~Engine()
{
    shutdown();
}

bool Engine::initialize()
{
    if (initialized_) {
        return true;
    }

    if (!glfwInit()) {
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_DOUBLEBUFFER, config_.enableDoubleBuffer ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_DEPTH_BITS, config_.enableDepthBuffer ? 24 : 0);

    GLFWmonitor* monitor = nullptr;
    if (config_.fullscreen) {
        monitor = glfwGetPrimaryMonitor();
        if (monitor != nullptr) {
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);
            if (mode != nullptr) {
                config_.width = mode->width;
                config_.height = mode->height;
            }
        }
    }

    window_ = glfwCreateWindow(
        config_.width,
        config_.height,
        config_.windowTitle.c_str(),
        monitor,
        nullptr
    );

    if (window_ == nullptr) {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window_);
    glfwSwapInterval(config_.enableDoubleBuffer ? 1 : 0);
    glfwSetWindowUserPointer(window_, this);

    if (config_.captureMouseCursor) {
        glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    setWindowCallbacks();
    initializeOpenGLState();
    updateProjectionMatrix();
    onResize(config_.width, config_.height);

    initialized_ = true;
    return true;
}

void Engine::run()
{
    if (!initialized_ && !initialize()) {
        throw std::runtime_error("Nie udalo sie zainicjalizowac silnika.");
    }

    using clock = std::chrono::steady_clock;
    const bool shouldLimitFps = config_.targetFps > 0;
    const auto targetFrameDuration = shouldLimitFps
        ? std::chrono::duration<double>(1.0 / static_cast<double>(config_.targetFps))
        : std::chrono::duration<double>(0.0);

    auto previousFrameTime = clock::now();

    while (window_ != nullptr && !glfwWindowShouldClose(window_)) {
        const auto frameStartTime = clock::now();
        const float deltaTime = std::chrono::duration<float>(frameStartTime - previousFrameTime).count();
        previousFrameTime = frameStartTime;

        scrollDeltaY_ = 0.0f;
        glfwPollEvents();

        if (updateCallback_) {
            updateCallback_(deltaTime);
        }

        renderFrame();

        if (config_.enableDoubleBuffer) {
            glfwSwapBuffers(window_);
        } else {
            glFlush();
        }

        if (shouldLimitFps) {
            const auto frameEndTime = clock::now();
            const auto elapsed = frameEndTime - frameStartTime;
            if (elapsed < targetFrameDuration) {
                std::this_thread::sleep_for(targetFrameDuration - elapsed);
            }
        }
    }

    shutdown();
}

void Engine::shutdown()
{
    if (window_ != nullptr) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }

    if (initialized_) {
        glfwTerminate();
        initialized_ = false;
    }
}

void Engine::requestClose()
{
    if (window_ != nullptr) {
        glfwSetWindowShouldClose(window_, GLFW_TRUE);
    }
}

void Engine::setUpdateCallback(UpdateCallback callback)
{
    updateCallback_ = std::move(callback);
}

void Engine::setRenderCallback(RenderCallback callback)
{
    renderCallback_ = std::move(callback);
}

void Engine::setClearColor(const glm::vec4& color)
{
    config_.clearColor = color;
}

const glm::vec4& Engine::clearColor() const
{
    return config_.clearColor;
}

void Engine::clear() const
{
    glClearColor(
        config_.clearColor.r,
        config_.clearColor.g,
        config_.clearColor.b,
        config_.clearColor.a
    );

    GLbitfield mask = GL_COLOR_BUFFER_BIT;
    if (config_.enableDepthBuffer) {
        mask |= GL_DEPTH_BUFFER_BIT;
    }

    glClear(mask);
}

void Engine::setProjectionType(ProjectionType projectionType)
{
    config_.projection = projectionType;
    updateProjectionMatrix();
}

void Engine::toggleProjectionType()
{
    if (config_.projection == ProjectionType::Perspective) {
        setProjectionType(ProjectionType::Orthographic);
    } else {
        setProjectionType(ProjectionType::Perspective);
    }
}

ProjectionType Engine::projectionType() const
{
    return config_.projection;
}

const glm::mat4& Engine::projectionMatrix() const
{
    return projection_;
}

void Engine::setViewMatrix(const glm::mat4& matrix)
{
    view_ = matrix;
}

void Engine::setModelMatrix(const glm::mat4& matrix)
{
    model_ = matrix;
}

const glm::mat4& Engine::viewMatrix() const
{
    return view_;
}

const glm::mat4& Engine::modelMatrix() const
{
    return model_;
}

void Engine::applyMatrices() const
{
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projection_));

    const glm::mat4 modelView = view_ * model_;
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(modelView));
}

bool Engine::isKeyDown(int key) const
{
    if (key < 0 || key >= static_cast<int>(keyStates_.size())) {
        return false;
    }

    return keyStates_[static_cast<std::size_t>(key)];
}

bool Engine::isMouseButtonDown(int button) const
{
    if (button < 0 || button >= static_cast<int>(mouseButtonStates_.size())) {
        return false;
    }

    return mouseButtonStates_[static_cast<std::size_t>(button)];
}

glm::vec2 Engine::mousePosition() const
{
    return mousePosition_;
}

float Engine::consumeScrollDeltaY()
{
    const float delta = scrollDeltaY_;
    scrollDeltaY_ = 0.0f;
    return delta;
}

int Engine::width() const
{
    return config_.width;
}

int Engine::height() const
{
    return config_.height;
}

float Engine::aspectRatio() const
{
    return config_.height > 0
        ? static_cast<float>(config_.width) / static_cast<float>(config_.height)
        : 1.0f;
}

GLFWwindow* Engine::window() const
{
    return window_;
}

void Engine::initializeOpenGLState() const
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

void Engine::updateProjectionMatrix()
{
    const float aspect = std::max(aspectRatio(), 0.001f);
    if (config_.projection == ProjectionType::Perspective) {
        projection_ = glm::perspective(
            glm::radians(config_.fovDegrees),
            aspect,
            config_.nearPlane,
            config_.farPlane
        );
    } else {
        const float orthoHalfHeight = config_.orthoScale;
        const float orthoHalfWidth = config_.orthoScale * aspect;
        projection_ = glm::ortho(
            -orthoHalfWidth,
            orthoHalfWidth,
            -orthoHalfHeight,
            orthoHalfHeight,
            config_.nearPlane,
            config_.farPlane
        );
    }
}

void Engine::setWindowCallbacks()
{
    glfwSetFramebufferSizeCallback(window_, &Engine::framebufferSizeCallback);
    glfwSetKeyCallback(window_, &Engine::keyCallback);
    glfwSetMouseButtonCallback(window_, &Engine::mouseButtonCallback);
    glfwSetCursorPosCallback(window_, &Engine::cursorPositionCallback);
    glfwSetScrollCallback(window_, &Engine::scrollCallback);
}

void Engine::renderFrame()
{
    if (!renderCallback_) {
        clear();
        return;
    }

    renderCallback_(*this);
}

void Engine::onResize(int width, int height)
{
    config_.width = std::max(width, 1);
    config_.height = std::max(height, 1);
    glViewport(0, 0, config_.width, config_.height);
    updateProjectionMatrix();
}

void Engine::onKeyEvent(int key, int action)
{
    if (key >= 0 && key < static_cast<int>(keyStates_.size())) {
        keyStates_[static_cast<std::size_t>(key)] = action != GLFW_RELEASE;
    }

    if (action == GLFW_PRESS) {
        if (key == kEscapeKey) {
            requestClose();
        } else if (key == kProjectionToggleKey) {
            toggleProjectionType();
        }
    }
}

void Engine::onMouseButtonEvent(int button, int action)
{
    if (button >= 0 && button < static_cast<int>(mouseButtonStates_.size())) {
        mouseButtonStates_[static_cast<std::size_t>(button)] = action != GLFW_RELEASE;
    }
}

void Engine::onCursorPositionEvent(double x, double y)
{
    mousePosition_ = glm::vec2(static_cast<float>(x), static_cast<float>(y));
}

void Engine::onScrollEvent(double, double yOffset)
{
    scrollDeltaY_ += static_cast<float>(yOffset);
}

void Engine::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    auto* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
    if (engine != nullptr) {
        engine->onResize(width, height);
    }
}

void Engine::keyCallback(GLFWwindow* window, int key, int, int action, int)
{
    auto* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
    if (engine != nullptr) {
        engine->onKeyEvent(key, action);
    }
}

void Engine::mouseButtonCallback(GLFWwindow* window, int button, int action, int)
{
    auto* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
    if (engine != nullptr) {
        engine->onMouseButtonEvent(button, action);
    }
}

void Engine::cursorPositionCallback(GLFWwindow* window, double x, double y)
{
    auto* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
    if (engine != nullptr) {
        engine->onCursorPositionEvent(x, y);
    }
}

void Engine::scrollCallback(GLFWwindow* window, double xOffset, double yOffset)
{
    auto* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
    if (engine != nullptr) {
        engine->onScrollEvent(xOffset, yOffset);
    }
}
