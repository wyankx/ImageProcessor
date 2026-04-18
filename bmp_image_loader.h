#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include "base_image_loader.h"

#pragma pack(1)
struct BitmapFileHeader {
    char header_field[2];
    char size[4];
    char reserved1[2];
    char reserved2[2];
    uint32_t offset;
};

struct BitmapInfoHeader {
    uint32_t size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bits_per_pixel;
    uint32_t compression_method;
    uint32_t image_size;
    int32_t horizontal_res;
    int32_t vertical_res;
    uint32_t color_used;
    uint32_t color_important;
};
#pragma pack()

class BMPImage final : public Image {
private:
    BitmapFileHeader file_header_;
    BitmapInfoHeader info_header_;

public:
    explicit BMPImage(const std::string& filename);
    void SaveImage(const std::string& target_filename) const override;

    PixelData& GetPixel(uint32_t y, uint32_t x);

    void SetWidth(int32_t width) override;
    void SetHeight(int32_t height) override;
};
