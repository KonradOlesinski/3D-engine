#include "GameObject.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <GL/gl.h>

#include "Engine.hpp"
#include "PrimitiveRenderer.hpp"

namespace
{
void drawCubeOutline(float size)
{
    const bool lightingWasEnabled = glIsEnabled(GL_LIGHTING) == GL_TRUE;
    const bool texturingWasEnabled = glIsEnabled(GL_TEXTURE_2D) == GL_TRUE;

    if (lightingWasEnabled) {
        glDisable(GL_LIGHTING);
    }
    if (texturingWasEnabled) {
        glDisable(GL_TEXTURE_2D);
    }

    glColor3f(0.08f, 0.10f, 0.14f);
    PrimitiveRenderer::drawWireCube(size * 1.025f);

    if (texturingWasEnabled) {
        glEnable(GL_TEXTURE_2D);
    }
    if (lightingWasEnabled) {
        glEnable(GL_LIGHTING);
    }
}

template <typename FallbackDraw, typename TexturedDraw>
void drawWithTexture(const Texture2D& texture, const FallbackDraw& fallbackDraw, const TexturedDraw& texturedDraw)
{
    if (!texture.bind()) {
        const bool texturingWasEnabled = glIsEnabled(GL_TEXTURE_2D) == GL_TRUE;
        if (texturingWasEnabled) {
            glDisable(GL_TEXTURE_2D);
        }

        fallbackDraw();

        if (texturingWasEnabled) {
            glEnable(GL_TEXTURE_2D);
        }

        return;
    }

    const bool texturingWasEnabled = glIsEnabled(GL_TEXTURE_2D) == GL_TRUE;
    if (!texturingWasEnabled) {
        glEnable(GL_TEXTURE_2D);
    }

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    texturedDraw();
    Texture2D::unbind();

    if (!texturingWasEnabled) {
        glDisable(GL_TEXTURE_2D);
    }
}
}

GameObject::GameObject(std::string name)
    : name_(std::move(name))
{
}

GameObject& GameObject::addChild(std::unique_ptr<GameObject> child)
{
    children_.push_back(std::move(child));
    return *children_.back();
}

void GameObject::update(float deltaTime)
{
    onUpdate(deltaTime);
    for (auto& child : children_) {
        child->update(deltaTime);
    }
}

void GameObject::render(Engine& engine, const glm::mat4& parentMatrix) const
{
    if (!visible_) {
        return;
    }

    const glm::mat4 modelMatrix = parentMatrix * transform_.matrix();
    engine.setModelMatrix(modelMatrix);
    engine.applyMatrices();

    const bool lightingWasEnabled = glIsEnabled(GL_LIGHTING) == GL_TRUE;
    if (lit_) {
        LightingSystem::applyMaterial(material_);
        drawSelf();
    } else {
        if (lightingWasEnabled) {
            glDisable(GL_LIGHTING);
        }

        drawSelf();

        if (lightingWasEnabled) {
            glEnable(GL_LIGHTING);
        }
    }

    for (const auto& child : children_) {
        child->render(engine, modelMatrix);
    }
}

Transform& GameObject::transform()
{
    return transform_;
}

const Transform& GameObject::transform() const
{
    return transform_;
}

Material& GameObject::material()
{
    return material_;
}

const Material& GameObject::material() const
{
    return material_;
}

void GameObject::setVisible(bool visible)
{
    visible_ = visible;
}

bool GameObject::isVisible() const
{
    return visible_;
}

void GameObject::setLit(bool lit)
{
    lit_ = lit;
}

bool GameObject::isLit() const
{
    return lit_;
}

const std::string& GameObject::name() const
{
    return name_;
}

void GameObject::onUpdate(float)
{
}

void GameObject::drawSelf() const
{
}

CubeObject::CubeObject(std::string name, float size)
    : GameObject(std::move(name))
    , size_(std::max(0.05f, size))
{
}

void CubeObject::setSize(float size)
{
    size_ = std::max(0.05f, size);
}

float CubeObject::size() const
{
    return size_;
}

void CubeObject::setDrawOutline(bool drawOutline)
{
    drawOutline_ = drawOutline;
}

bool CubeObject::drawOutline() const
{
    return drawOutline_;
}

void CubeObject::drawSelf() const
{
    PrimitiveRenderer::drawSolidCube(size_);

    if (!drawOutline_) {
        return;
    }

    drawCubeOutline(size_);
}

TexturedCubeObject::TexturedCubeObject(std::string name, float size, std::string texturePath)
    : CubeObject(std::move(name), size)
{
    if (!texturePath.empty()) {
        loadTextureFromFile(texturePath);
    }
}

TexturedCubeObject::~TexturedCubeObject()
{
}

bool TexturedCubeObject::loadTextureFromFile(const std::string& texturePath, bool flipVertically)
{
    return texture_.loadFromFile(texturePath, flipVertically);
}

const std::string& TexturedCubeObject::texturePath() const
{
    return texture_.sourcePath();
}

void TexturedCubeObject::setTextureScale(float textureScale)
{
    textureScale_ = std::max(0.05f, textureScale);
}

float TexturedCubeObject::textureScale() const
{
    return textureScale_;
}

bool TexturedCubeObject::hasTexture() const
{
    return texture_.hasTexture();
}

void TexturedCubeObject::drawSelf() const
{
    drawWithTexture(
        texture_,
        [this]() { CubeObject::drawSelf(); },
        [this]() { PrimitiveRenderer::drawTexturedCube(size(), textureScale_); }
    );

    if (drawOutline()) {
        drawCubeOutline(size());
    }
}

PyramidObject::PyramidObject(std::string name, float baseSize, float height)
    : GameObject(std::move(name))
    , baseSize_(std::max(0.05f, baseSize))
    , height_(std::max(0.05f, height))
{
}

float PyramidObject::baseSize() const
{
    return baseSize_;
}

float PyramidObject::height() const
{
    return height_;
}

void PyramidObject::drawSelf() const
{
    PrimitiveRenderer::drawPyramid(baseSize_, height_);
}

SphereObject::SphereObject(std::string name, float radius, int sectors, int stacks)
    : GameObject(std::move(name))
    , radius_(std::max(0.05f, radius))
    , sectors_(std::max(3, sectors))
    , stacks_(std::max(2, stacks))
{
}

float SphereObject::radius() const
{
    return radius_;
}

int SphereObject::sectors() const
{
    return sectors_;
}

int SphereObject::stacks() const
{
    return stacks_;
}

void SphereObject::drawSelf() const
{
    PrimitiveRenderer::drawSphere(radius_, sectors_, stacks_);
}

TexturedPyramidObject::TexturedPyramidObject(std::string name, float baseSize, float height, std::string texturePath)
    : PyramidObject(std::move(name), baseSize, height)
{
    if (!texturePath.empty()) {
        loadTextureFromFile(texturePath);
    }
}

bool TexturedPyramidObject::loadTextureFromFile(const std::string& texturePath, bool flipVertically)
{
    return texture_.loadFromFile(texturePath, flipVertically);
}

const std::string& TexturedPyramidObject::texturePath() const
{
    return texture_.sourcePath();
}

void TexturedPyramidObject::setTextureScale(float textureScale)
{
    textureScale_ = std::max(0.05f, textureScale);
}

float TexturedPyramidObject::textureScale() const
{
    return textureScale_;
}

bool TexturedPyramidObject::hasTexture() const
{
    return texture_.hasTexture();
}

void TexturedPyramidObject::drawSelf() const
{
    drawWithTexture(
        texture_,
        [this]() { PyramidObject::drawSelf(); },
        [this]() { PrimitiveRenderer::drawTexturedPyramid(baseSize(), height(), textureScale_); }
    );
}

TexturedSphereObject::TexturedSphereObject(
    std::string name,
    float radiusValue,
    int sectorCount,
    int stackCount,
    std::string texturePath
)
    : SphereObject(std::move(name), radiusValue, sectorCount, stackCount)
{
    if (!texturePath.empty()) {
        loadTextureFromFile(texturePath);
    }
}

bool TexturedSphereObject::loadTextureFromFile(const std::string& texturePath, bool flipVertically)
{
    return texture_.loadFromFile(texturePath, flipVertically);
}

const std::string& TexturedSphereObject::texturePath() const
{
    return texture_.sourcePath();
}

void TexturedSphereObject::setTextureScale(float textureScale)
{
    textureScale_ = std::max(0.05f, textureScale);
}

float TexturedSphereObject::textureScale() const
{
    return textureScale_;
}

bool TexturedSphereObject::hasTexture() const
{
    return texture_.hasTexture();
}

void TexturedSphereObject::drawSelf() const
{
    drawWithTexture(
        texture_,
        [this]() { SphereObject::drawSelf(); },
        [this]() { PrimitiveRenderer::drawTexturedSphere(radius(), sectors(), stacks(), textureScale_); }
    );
}

TexturedPlaneObject::TexturedPlaneObject(std::string name, float width, float depth, std::string texturePath)
    : GameObject(std::move(name))
    , width_(std::max(0.05f, width))
    , depth_(std::max(0.05f, depth))
{
    if (!texturePath.empty()) {
        loadTextureFromFile(texturePath);
    }
}

bool TexturedPlaneObject::loadTextureFromFile(const std::string& texturePath, bool flipVertically)
{
    return texture_.loadFromFile(texturePath, flipVertically);
}

const std::string& TexturedPlaneObject::texturePath() const
{
    return texture_.sourcePath();
}

void TexturedPlaneObject::setTextureScale(float textureScale)
{
    textureScale_ = std::max(0.05f, textureScale);
}

float TexturedPlaneObject::textureScale() const
{
    return textureScale_;
}

void TexturedPlaneObject::drawSelf() const
{
    drawWithTexture(
        texture_,
        [this]() {
            glColor3f(0.24f, 0.47f, 0.19f);
            PrimitiveRenderer::drawTexturedPlane(width_, depth_, textureScale_);
        },
        [this]() { PrimitiveRenderer::drawTexturedPlane(width_, depth_, textureScale_); }
    );
}

Player::Player(std::string name, float size)
    : TexturedCubeObject(std::move(name), size)
{
    setDrawOutline(true);
}

void Player::handleInput(const Engine& engine, float deltaTime)
{
    glm::vec3 movement(0.0f, 0.0f, 0.0f);

    if (engine.isKeyDown(GLFW_KEY_W)) {
        movement.z -= 1.0f;
    }
    if (engine.isKeyDown(GLFW_KEY_S)) {
        movement.z += 1.0f;
    }
    if (engine.isKeyDown(GLFW_KEY_A)) {
        movement.x -= 1.0f;
    }
    if (engine.isKeyDown(GLFW_KEY_D)) {
        movement.x += 1.0f;
    }

    if (glm::length(movement) > 0.0001f) {
        movement = glm::normalize(movement);
        transform().position += movement * moveSpeed_ * deltaTime;
        transform().position.x = std::clamp(transform().position.x, -10.0f, 10.0f);
        transform().position.z = std::clamp(transform().position.z, -10.0f, 10.0f);
        transform().rotationDegrees.y = glm::degrees(std::atan2(movement.x, -movement.z));
    }
}

void Player::setMoveSpeed(float moveSpeed)
{
    moveSpeed_ = std::max(0.1f, moveSpeed);
}

float Player::moveSpeed() const
{
    return moveSpeed_;
}
