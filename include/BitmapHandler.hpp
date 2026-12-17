#pragma once

#include <string>

class BitmapHandler
{
public:
    BitmapHandler() = default;
    ~BitmapHandler();

    BitmapHandler(BitmapHandler&& other) noexcept;
    BitmapHandler& operator=(BitmapHandler&& other) noexcept;

    BitmapHandler(const BitmapHandler&) = delete;
    BitmapHandler& operator=(const BitmapHandler&) = delete;

    bool loadFromFile(const std::string& filePath, bool flipVertically = true);
    void reset();

    bool isLoaded() const;
    const unsigned char* pixels() const;
    int width() const;
    int height() const;
    int channelCount() const;
    const std::string& sourcePath() const;

private:
    unsigned char* pixels_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    int channelCount_ = 0;
    std::string sourcePath_;
};
