#include "BitmapHandler.hpp"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace
{
bool readNextToken(std::istream& input, std::string& token)
{
    while (input >> token) {
        if (!token.empty() && token[0] == '#') {
            std::string ignoredLine;
            std::getline(input, ignoredLine);
            continue;
        }

        return true;
    }

    return false;
}

bool readNextInt(std::istream& input, int& value)
{
    std::string token;
    if (!readNextToken(input, token)) {
        return false;
    }

    try {
        value = std::stoi(token);
        return true;
    } catch (...) {
        return false;
    }
}

bool loadAsciiPpm(
    const std::string& filePath,
    bool flipVertically,
    unsigned char*& pixels,
    int& width,
    int& height,
    int& channelCount
)
{
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::string magic;
    if (!readNextToken(file, magic) || magic != "P3") {
        return false;
    }

    int maxValue = 0;
    if (!readNextInt(file, width) || !readNextInt(file, height) || !readNextInt(file, maxValue)) {
        return false;
    }

    if (width <= 0 || height <= 0 || maxValue <= 0) {
        return false;
    }

    const std::size_t pixelCount = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    unsigned char* loadedPixels = static_cast<unsigned char*>(std::malloc(pixelCount * 4));
    if (loadedPixels == nullptr) {
        return false;
    }

    for (int y = 0; y < height; ++y) {
        const int destinationY = flipVertically ? (height - 1 - y) : y;
        for (int x = 0; x < width; ++x) {
            int red = 0;
            int green = 0;
            int blue = 0;
            if (!readNextInt(file, red) || !readNextInt(file, green) || !readNextInt(file, blue)) {
                std::free(loadedPixels);
                return false;
            }

            const std::size_t index =
                (static_cast<std::size_t>(destinationY) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)) * 4;
            loadedPixels[index + 0] = static_cast<unsigned char>(std::clamp(red * 255 / maxValue, 0, 255));
            loadedPixels[index + 1] = static_cast<unsigned char>(std::clamp(green * 255 / maxValue, 0, 255));
            loadedPixels[index + 2] = static_cast<unsigned char>(std::clamp(blue * 255 / maxValue, 0, 255));
            loadedPixels[index + 3] = 255;
        }
    }

    pixels = loadedPixels;
    channelCount = 4;
    return true;
}
}

BitmapHandler::~BitmapHandler()
{
    reset();
}

BitmapHandler::BitmapHandler(BitmapHandler&& other) noexcept
{
    *this = std::move(other);
}

BitmapHandler& BitmapHandler::operator=(BitmapHandler&& other) noexcept
{
    if (this == &other) {
        return *this;
    }

    reset();
    pixels_ = std::exchange(other.pixels_, nullptr);
    width_ = std::exchange(other.width_, 0);
    height_ = std::exchange(other.height_, 0);
    channelCount_ = std::exchange(other.channelCount_, 0);
    sourcePath_ = std::move(other.sourcePath_);
    return *this;
}

bool BitmapHandler::loadFromFile(const std::string& filePath, bool flipVertically)
{
    reset();

    stbi_set_flip_vertically_on_load(flipVertically ? 1 : 0);
    pixels_ = stbi_load(filePath.c_str(), &width_, &height_, &channelCount_, STBI_rgb_alpha);
    if (pixels_ != nullptr) {
        channelCount_ = 4;
        sourcePath_ = filePath;
        return true;
    }

    const char* stbFailureReason = stbi_failure_reason();
    if (loadAsciiPpm(filePath, flipVertically, pixels_, width_, height_, channelCount_)) {
        sourcePath_ = filePath;
        return true;
    }

    if (pixels_ == nullptr) {
        width_ = 0;
        height_ = 0;
        channelCount_ = 0;

        std::cerr
            << "Nie udalo sie wczytac tekstury: " << filePath
            << " (" << (stbFailureReason != nullptr ? stbFailureReason : "nieznany blad") << ")\n";
        return false;
    }

    return false;
}

void BitmapHandler::reset()
{
    if (pixels_ != nullptr) {
        stbi_image_free(pixels_);
        pixels_ = nullptr;
    }

    width_ = 0;
    height_ = 0;
    channelCount_ = 0;
    sourcePath_.clear();
}

bool BitmapHandler::isLoaded() const
{
    return pixels_ != nullptr;
}

const unsigned char* BitmapHandler::pixels() const
{
    return pixels_;
}

int BitmapHandler::width() const
{
    return width_;
}

int BitmapHandler::height() const
{
    return height_;
}

int BitmapHandler::channelCount() const
{
    return channelCount_;
}

const std::string& BitmapHandler::sourcePath() const
{
    return sourcePath_;
}
