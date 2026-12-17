#include "Texture2D.hpp"

#include <iostream>
#include <utility>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <GL/gl.h>

Texture2D::~Texture2D()
{
    release();
}

Texture2D::Texture2D(Texture2D&& other) noexcept
{
    *this = std::move(other);
}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept
{
    if (this == &other) {
        return *this;
    }

    release();
    bitmap_ = std::move(other.bitmap_);
    sourcePath_ = std::move(other.sourcePath_);
    textureId_ = std::exchange(other.textureId_, 0);
    textureUploadAttempted_ = std::exchange(other.textureUploadAttempted_, false);
    return *this;
}

bool Texture2D::loadFromFile(const std::string& texturePath, bool flipVertically)
{
    release();
    textureUploadAttempted_ = false;
    sourcePath_ = texturePath;

    if (sourcePath_.empty()) {
        bitmap_.reset();
        return false;
    }

    return bitmap_.loadFromFile(sourcePath_, flipVertically);
}

bool Texture2D::bind() const
{
    if (!ensureTextureUploaded()) {
        return false;
    }

    glBindTexture(GL_TEXTURE_2D, textureId_);
    return true;
}

void Texture2D::unbind()
{
    glBindTexture(GL_TEXTURE_2D, 0);
}

bool Texture2D::hasTexture() const
{
    return textureId_ != 0 || bitmap_.isLoaded();
}

const std::string& Texture2D::sourcePath() const
{
    return sourcePath_;
}

bool Texture2D::ensureTextureUploaded() const
{
    if (textureId_ != 0) {
        return true;
    }

    if (textureUploadAttempted_ || !bitmap_.isLoaded()) {
        return false;
    }

    textureUploadAttempted_ = true;

    glGenTextures(1, &textureId_);
    if (textureId_ == 0) {
        std::cerr << "Nie udalo sie utworzyc identyfikatora tekstury dla: " << sourcePath_ << '\n';
        return false;
    }

    glBindTexture(GL_TEXTURE_2D, textureId_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        bitmap_.width(),
        bitmap_.height(),
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        bitmap_.pixels()
    );
    glBindTexture(GL_TEXTURE_2D, 0);

    bitmap_.reset();
    return true;
}

void Texture2D::release() noexcept
{
    if (textureId_ != 0 && glfwGetCurrentContext() != nullptr) {
        glDeleteTextures(1, &textureId_);
    }

    textureId_ = 0;
    textureUploadAttempted_ = false;
}
