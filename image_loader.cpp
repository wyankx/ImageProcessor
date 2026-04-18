#include <memory>
#include <string>
#include <string_view>
#include "bmp_image_loader.h"
#include "c_exceptions.h"
#include "image_loader.h"

std::unique_ptr<Image> GetImage(const std::string &filename) {
    size_t dot_pos = filename.rfind(".");
    if (dot_pos == std::string::npos) {
        throw EBadFile("Could not identify extension of " + filename);
    }
    auto extension = std::string_view(filename).substr(dot_pos + 1);

    if (extension == "bmp") {
        return std::make_unique<BMPImage>(filename);
    }

    throw EBadFile("File extension (" + std::string(extension) + ") not supported");
};
