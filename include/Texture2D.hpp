#pragma once

#include <string>

#include "BitmapHandler.hpp"

class Texture2D
{
public:
    Texture2D() = default;
    ~Texture2D();

    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    bool loadFromFile(const std::string& texturePath, bool flipVertically = true);
    bool bind() const;
    static void unbind();

    bool hasTexture() const;
    const std::string& sourcePath() const;

private:
    bool ensureTextureUploaded() const;
    void release() noexcept;

    mutable BitmapHandler bitmap_;
    std::string sourcePath_;
    mutable unsigned int textureId_ = 0;
    mutable bool textureUploadAttempted_ = false;
};
