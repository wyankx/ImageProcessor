#include <algorithm>
#include <cstdint>
#include <vector>
#include "crop_filter.h"
#include "c_exceptions.h"
#include "filters_registry.h"

inline const auto CROP_FILTER_REG = FilterRegistrator(
    "crop",
    [](std::vector<std::string> &args) {
        if (args.size() != 2) {
            throw EBadArgumentsCnt("Expected 2 arguments for crop filter");
        };

        int32_t width = 0;
        int32_t height = 0;
        try {
            width = std::stoi(args[0]);
            height = std::stoi(args[1]);
        } catch (const std::exception &e) {
            throw EBadArgumentType("Wrong type for arguments in crop filter");
        }

        if (width < 0 || height < 0) {
            throw EBadArgumentValue("Crop filter arguments should be positive");
        }

        return std::make_unique<CropFilter>(width, height);
    },
    CropFilter::DOC);

CropFilter::CropFilter(int32_t &width, int32_t &height) : width_(width), height_(height){};

void CropFilter::Apply(Image &image) {
    int32_t new_height = std::min(height_, image.GetHeight());
    int32_t new_width = std::min(width_, image.GetWidth());

    auto new_pixel_map = std::vector<PixelData>(new_height * new_width);
    for (int32_t i = 0; i < new_height; ++i) {
        for (int32_t j = 0; j < new_width; ++j) {
            new_pixel_map[i * new_width + j] = image.GetPixel(i, j);
        }
    }
    image.SetHeight(new_height);
    image.SetWidth(new_width);
    image.SetPixelMap(new_pixel_map);
}
