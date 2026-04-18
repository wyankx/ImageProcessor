#include <cstdint>
#include <cmath>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
#include "bmp_image_loader.h"
#include "c_exceptions.h"

PixelData& BMPImage::GetPixel(uint32_t y, uint32_t x) {
    return pixel_map_[y * GetWidth() + x];
}

void BMPImage::SetWidth(int32_t width) {
    info_header_.width = width;
    width_ = width;
}

void BMPImage::SetHeight(int32_t height) {
    info_header_.height = (info_header_.height > 0 ? 1 : -1) * height;
    height_ = height;
}

BMPImage::BMPImage(const std::string& filename) {
    constexpr const int InfoHeaderSize = 40;
    constexpr const int BitsPerPixel = 24;
    constexpr const int RowAlignment = 4;
    constexpr const int ByteSize = 8;

    std::ifstream fs(filename, std::ifstream::binary);
    if (!fs) {
        throw EBadFile("Unable to open file " + filename);
    }

    // Reading headers
    fs.read(reinterpret_cast<char*>(&file_header_), sizeof(file_header_));

    if (fs.good() == false) {
        throw EBadFile("Error while reading file " + filename);
    }
    if (std::strncmp(file_header_.header_field, "BM", sizeof(file_header_.header_field)) != 0) {
        throw EBadFile("File " + filename + " is not bmp file");
    }

    fs.read(reinterpret_cast<char*>(&info_header_), sizeof(info_header_));

    if (fs.good() == false) {
        throw EBadFile("Error while reading file " + filename);
    }
    if (info_header_.size != InfoHeaderSize) {
        throw EBadFile("Unsupported BMP format. The only supported header is BITMAPINFOHEADER");
    }
    if (info_header_.compression_method != 0) {
        throw EBadFile("Unsupported BMP format. Images with compression unsupported");
    }
    if (info_header_.bits_per_pixel != BitsPerPixel) {
        throw EBadFile("Unsupported BMP format. The only supported bits per pixel value is 24");
    }
    if (info_header_.width < 0) {
        throw EBadFile("Unsupported BMP format. Negative width values not supported");
    }

    // Reading pixels
    pixel_map_ = std::vector<PixelData>(std::abs(info_header_.height) * info_header_.width);
    int32_t line_padding =
        (RowAlignment - (info_header_.width * (info_header_.bits_per_pixel / ByteSize)) % RowAlignment) % RowAlignment;
    bool top_to_bottom = info_header_.height < 0;

    fs.seekg(file_header_.offset, std::ios::beg);
    for (size_t i = 0; i < std::abs(info_header_.height); ++i) {
        for (size_t j = 0; j < static_cast<size_t>(info_header_.width); ++j) {
            fs.read(reinterpret_cast<char*>(
                        &pixel_map_[(top_to_bottom ? i : info_header_.height - i - 1) * info_header_.width + j]),
                    sizeof(PixelData));
        }

        fs.seekg(line_padding, std::ios::cur);
    }

    if (fs.good() == false) {
        throw std::runtime_error("Invalid BMP file");
    }

    width_ = info_header_.width;
    height_ = std::abs(info_header_.height);
}

void BMPImage::SaveImage(const std::string& target_filename) const {
    constexpr const int RowAlignment = 4;
    constexpr const int ByteSize = 8;

    std::ofstream ofs(target_filename, std::ios::binary);
    if (!ofs) {
        throw EBadFile("Unable to open file " + target_filename);
    }

    // Writing headers
    ofs.write(reinterpret_cast<const char*>(&file_header_), sizeof(file_header_));
    ofs.write(reinterpret_cast<const char*>(&info_header_), sizeof(info_header_));

    // Writing pixels
    int32_t line_padding =
        (RowAlignment - (info_header_.width * (info_header_.bits_per_pixel / ByteSize)) % RowAlignment) % RowAlignment;
    bool top_to_bottom = info_header_.height < 0;

    ofs.seekp(file_header_.offset, std::ios::beg);
    for (size_t i = 0; i < std::abs(info_header_.height); ++i) {
        for (size_t j = 0; j < static_cast<size_t>(info_header_.width); ++j) {
            ofs.write(reinterpret_cast<const char*>(
                          &pixel_map_[(top_to_bottom ? i : info_header_.height - i - 1) * info_header_.width + j]),
                      sizeof(PixelData));
        }

        ofs.seekp(line_padding, std::ios::cur);
    }
    if (line_padding > 0 && std::abs(info_header_.height) > 0) {
        ofs.seekp(-1, std::ios::cur);
        ofs.put('\0');
    }

    ofs.close();
}
