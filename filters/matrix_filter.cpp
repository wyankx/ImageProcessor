#include <algorithm>
#include <array>
#include <cstdint>
#include <vector>
#include "matrix_filter.h"

MatrixFilter::MatrixFilter(std::array<std::array<int32_t, 3>, 3> matrix) : matrix_(matrix){};

void MatrixFilter::Apply(Image &image) {
    auto old_pixel_map = std::vector<PixelData>(image.GetHeight() * image.GetWidth());
    for (int32_t i = 0; i < image.GetHeight(); ++i) {
        for (int32_t j = 0; j < image.GetWidth(); ++j) {
            old_pixel_map[i * image.GetWidth() + j] = image.GetPixel(i, j);
        }
    }

    for (int32_t i = 0; i < image.GetHeight(); ++i) {
        for (int32_t j = 0; j < image.GetWidth(); ++j) {
            int32_t result_red = 0;
            int32_t result_green = 0;
            int32_t result_blue = 0;
            for (int8_t y_off = -1; y_off <= 1; ++y_off) {
                for (int8_t x_off = -1; x_off <= 1; ++x_off) {
                    int32_t row = i + y_off;
                    int32_t col = j + x_off;
                    int32_t mul = matrix_[y_off + 1][x_off + 1];
                    if (mul == 0) {
                        continue;
                    }
                    auto &pixel_data =
                        old_pixel_map[std::min(image.GetHeight() - 1, std::max(0, row)) * image.GetWidth() +
                                      std::min(image.GetWidth() - 1, std::max(0, col))];
                    result_red += mul * pixel_data.red;
                    result_green += mul * pixel_data.green;
                    result_blue += mul * pixel_data.blue;
                }
            }
            auto &pixel_data = image.GetPixel(i, j);
            pixel_data.red = std::min<int32_t>(MaxColorValue, std::max(0, result_red));
            pixel_data.green = std::min<int32_t>(MaxColorValue, std::max(0, result_green));
            pixel_data.blue = std::min<int32_t>(MaxColorValue, std::max(0, result_blue));
        }
    }
}
