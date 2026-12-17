#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Lighting.hpp"
#include "Texture2D.hpp"
#include "Transform.hpp"

class Engine;

class GameObject
{
public:
    explicit GameObject(std::string name = "");
    virtual ~GameObject() = default;

    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;

    template <typename T, typename... Args>
    T& emplaceChild(Args&&... args)
    {
        auto child = std::make_unique<T>(std::forward<Args>(args)...);
        T& reference = *child;
        addChild(std::move(child));
        return reference;
    }

    GameObject& addChild(std::unique_ptr<GameObject> child);

    void update(float deltaTime);
    void render(Engine& engine, const glm::mat4& parentMatrix = glm::mat4(1.0f)) const;

    Transform& transform();
    const Transform& transform() const;

    Material& material();
    const Material& material() const;

    void setVisible(bool visible);
    bool isVisible() const;

    void setLit(bool lit);
    bool isLit() const;

    const std::string& name() const;

protected:
    virtual void onUpdate(float deltaTime);
    virtual void drawSelf() const;

private:
    std::string name_;
    Transform transform_;
    Material material_;
    std::vector<std::unique_ptr<GameObject>> children_;
    bool visible_ = true;
    bool lit_ = true;
};

class CubeObject : public GameObject
{
public:
    explicit CubeObject(std::string name = "Cube", float size = 1.0f);

    void setSize(float size);
    float size() const;

    void setDrawOutline(bool drawOutline);
    bool drawOutline() const;

protected:
    void drawSelf() const override;

private:
    float size_ = 1.0f;
    bool drawOutline_ = false;
};

class TexturedCubeObject : public CubeObject
{
public:
    explicit TexturedCubeObject(
        std::string name = "TexturedCube",
        float size = 1.0f,
        std::string texturePath = ""
    );
    ~TexturedCubeObject() override;

    bool loadTextureFromFile(const std::string& texturePath, bool flipVertically = true);
    const std::string& texturePath() const;

    void setTextureScale(float textureScale);
    float textureScale() const;
    bool hasTexture() const;

protected:
    void drawSelf() const override;

private:
    Texture2D texture_;
    float textureScale_ = 1.0f;
};

class PyramidObject : public GameObject
{
public:
    explicit PyramidObject(std::string name = "Pyramid", float baseSize = 1.0f, float height = 1.0f);

    float baseSize() const;
    float height() const;

protected:
    void drawSelf() const override;

private:
    float baseSize_ = 1.0f;
    float height_ = 1.0f;
};

class SphereObject : public GameObject
{
public:
    explicit SphereObject(
        std::string name = "Sphere",
        float radius = 1.0f,
        int sectors = 24,
        int stacks = 16
    );

    float radius() const;
    int sectors() const;
    int stacks() const;

protected:
    void drawSelf() const override;

private:
    float radius_ = 1.0f;
    int sectors_ = 24;
    int stacks_ = 16;
};

class TexturedPyramidObject : public PyramidObject
{
public:
    explicit TexturedPyramidObject(
        std::string name = "TexturedPyramid",
        float baseSize = 1.0f,
        float height = 1.0f,
        std::string texturePath = ""
    );

    bool loadTextureFromFile(const std::string& texturePath, bool flipVertically = true);
    const std::string& texturePath() const;

    void setTextureScale(float textureScale);
    float textureScale() const;
    bool hasTexture() const;

protected:
    void drawSelf() const override;

private:
    Texture2D texture_;
    float textureScale_ = 1.0f;
};

class TexturedSphereObject : public SphereObject
{
public:
    explicit TexturedSphereObject(
        std::string name = "TexturedSphere",
        float radius = 1.0f,
        int sectors = 24,
        int stacks = 16,
        std::string texturePath = ""
    );

    bool loadTextureFromFile(const std::string& texturePath, bool flipVertically = true);
    const std::string& texturePath() const;

    void setTextureScale(float textureScale);
    float textureScale() const;
    bool hasTexture() const;

protected:
    void drawSelf() const override;

private:
    Texture2D texture_;
    float textureScale_ = 1.0f;
};

class TexturedPlaneObject : public GameObject
{
public:
    explicit TexturedPlaneObject(
        std::string name = "TexturedPlane",
        float width = 1.0f,
        float depth = 1.0f,
        std::string texturePath = ""
    );

    bool loadTextureFromFile(const std::string& texturePath, bool flipVertically = true);
    const std::string& texturePath() const;

    void setTextureScale(float textureScale);
    float textureScale() const;

protected:
    void drawSelf() const override;

private:
    float width_ = 1.0f;
    float depth_ = 1.0f;
    Texture2D texture_;
    float textureScale_ = 1.0f;
};

class Player : public TexturedCubeObject
{
public:
    explicit Player(std::string name = "Player", float size = 1.0f);

    void handleInput(const Engine& engine, float deltaTime);

    void setMoveSpeed(float moveSpeed);
    float moveSpeed() const;

private:
    float moveSpeed_ = 4.5f;
};
