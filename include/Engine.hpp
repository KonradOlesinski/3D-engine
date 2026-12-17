#pragma once

#include <array>
#include <functional>
#include <string>

#include <glm/glm.hpp>

struct GLFWwindow;

enum class ProjectionType
{
    Perspective,
    Orthographic
};

struct EngineConfig
{
    std::string windowTitle = "Silnik 3D";
    int width = 1280;
    int height = 720;
    bool fullscreen = false;
    bool enableKeyboard = true;
    bool enableMouse = true;
    bool captureMouseCursor = false;
    bool enableDoubleBuffer = true;
    bool enableDepthBuffer = true;
    int targetFps = 60;
    ProjectionType projection = ProjectionType::Perspective;
    glm::vec4 clearColor {0.07f, 0.10f, 0.16f, 1.0f};
    float fovDegrees = 60.0f;
    float orthoScale = 6.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
};

class Engine
{
public:
    using UpdateCallback = std::function<void(float)>;
    using RenderCallback = std::function<void(Engine&)>;

    explicit Engine(EngineConfig config = {});
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    bool initialize();
    void run();
    void shutdown();
    void requestClose();

    void setUpdateCallback(UpdateCallback callback);
    void setRenderCallback(RenderCallback callback);

    void setClearColor(const glm::vec4& color);
    const glm::vec4& clearColor() const;
    void clear() const;

    void setProjectionType(ProjectionType projectionType);
    void toggleProjectionType();
    ProjectionType projectionType() const;
    const glm::mat4& projectionMatrix() const;

    void setViewMatrix(const glm::mat4& matrix);
    void setModelMatrix(const glm::mat4& matrix);
    const glm::mat4& viewMatrix() const;
    const glm::mat4& modelMatrix() const;
    void applyMatrices() const;

    bool isKeyDown(int key) const;
    bool isMouseButtonDown(int button) const;
    glm::vec2 mousePosition() const;
    float consumeScrollDeltaY();

    int width() const;
    int height() const;
    float aspectRatio() const;
    GLFWwindow* window() const;

private:
    void initializeOpenGLState() const;
    void updateProjectionMatrix();
    void setWindowCallbacks();
    void renderFrame();
    void onResize(int width, int height);
    void onKeyEvent(int key, int action);
    void onMouseButtonEvent(int button, int action);
    void onCursorPositionEvent(double x, double y);
    void onScrollEvent(double xOffset, double yOffset);

    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPositionCallback(GLFWwindow* window, double x, double y);
    static void scrollCallback(GLFWwindow* window, double xOffset, double yOffset);

    EngineConfig config_;
    GLFWwindow* window_ = nullptr;
    bool initialized_ = false;
    glm::mat4 projection_ {1.0f};
    glm::mat4 view_ {1.0f};
    glm::mat4 model_ {1.0f};
    glm::vec2 mousePosition_ {0.0f, 0.0f};
    float scrollDeltaY_ = 0.0f;
    std::array<bool, 512> keyStates_ {};
    std::array<bool, 16> mouseButtonStates_ {};
    UpdateCallback updateCallback_;
    RenderCallback renderCallback_;
};
