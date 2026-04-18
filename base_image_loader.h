#pragma once

#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

#pragma pack(1)
struct PixelData {
    uint8_t blue;
    uint8_t green;
    uint8_t red;
};
#pragma pack()

using PixelMap = std::vector<PixelData>;
constexpr const uint8_t MaxColorValue = std::numeric_limits<uint8_t>::max();

class Image {
protected:
    PixelMap pixel_map_;
    int32_t width_;
    int32_t height_;

public:
    virtual void SaveImage(const std::string& target_filename) const = 0;
    PixelMap& GetPixelMap() {
        return pixel_map_;
    }
    void SetPixelMap(PixelMap& pixel_map) {
        pixel_map_ = pixel_map;
    }
    PixelData& GetPixel(uint32_t y, uint32_t x) {
        return pixel_map_[y * GetWidth() + x];
    }
    int32_t GetWidth() const {
        return width_;
    }
    int32_t GetHeight() const {
        return height_;
    }
    virtual void SetWidth(int32_t width) = 0;
    virtual void SetHeight(int32_t height) = 0;
    virtual ~Image() = default;
};
