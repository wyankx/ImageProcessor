#include <algorithm>
#include <cstdint>
#include <cmath>
#include <vector>
#include "c_exceptions.h"
#include "gauss_blur_filter.h"
#include "filters_registry.h"

inline const auto BLUR_FILTER_REG = FilterRegistrator(
    "blur",
    [](std::vector<std::string> &args) {
        if (args.size() != 1) {
            throw EBadArgumentsCnt("Expected 1 argument for blur filter");
        };

        double sigma = 0;
        try {
            sigma = std::stod(args[0]);
        } catch (const std::exception &e) {
            throw EBadArgumentType("Wrong type for arguments in blur filter");
        }

        constexpr const double MaxSigma = 1024;
        if (sigma <= 0) {
            throw EBadArgumentValue("Sigma for gauss blur should be positive");
        }
        if (sigma > MaxSigma) {
            throw EBadArgumentValue("Sigma is too large, maximum value is 1024");
        }

        return std::make_unique<GaussBlurFilter>(sigma);
    },
    GaussBlurFilter::DOC);

GaussBlurFilter::GaussBlurFilter(double sigma) : sigma_(sigma){};

namespace {
void RunKernel(Image &image, PixelMap &source_map, PixelMap &target_map, std::vector<double> kernel, uint32_t middle_i,
               bool horizontal) {
    for (int32_t i = 0; i < image.GetHeight(); ++i) {
        for (int32_t j = 0; j < image.GetWidth(); ++j) {
            double result_red = 0;
            double result_green = 0;
            double result_blue = 0;
            for (int32_t off = -static_cast<int32_t>(middle_i); off <= static_cast<int32_t>(middle_i); ++off) {
                double mul = kernel[off + middle_i];
                int32_t row = 0;
                int32_t col = 0;
                if (horizontal) {
                    row = i;
                    col = j + off;
                } else {
                    row = i + off;
                    col = j;
                }
                auto &pixel_data = source_map[std::min(image.GetHeight() - 1, std::max(0, row)) * image.GetWidth() +
                                              std::min(image.GetWidth() - 1, std::max(0, col))];
                result_red += mul * static_cast<double>(pixel_data.red);
                result_green += mul * static_cast<double>(pixel_data.green);
                result_blue += mul * static_cast<double>(pixel_data.blue);
            }
            auto &pixel_data = target_map[i * image.GetWidth() + j];
            pixel_data.red = static_cast<uint8_t>(result_red);
            pixel_data.green = static_cast<uint8_t>(result_green);
            pixel_data.blue = static_cast<uint8_t>(result_blue);
        }
    }
}
}  // namespace

void GaussBlurFilter::Apply(Image &image) {
    uint32_t kernel_size = static_cast<uint32_t>(3 * sigma_ + 1) * 2 + 1;
    uint32_t middle_i = kernel_size / 2;
    auto kernel = std::vector<double>(kernel_size);
    double div = 2 * sigma_ * sigma_;

    double kernel_sum = 0;
    for (uint32_t i = 0; i < kernel_size / 2 + 1; ++i) {
        double value = exp(-static_cast<double>(i * i) / div);
        kernel[middle_i + i] = value;
        kernel[middle_i - i] = value;
        kernel_sum += (i == 0 ? 1 : 2) * value;
    }
    for (double &val : kernel) {
        val /= kernel_sum;
    }

    auto temp_pixel_map = std::vector<PixelData>(image.GetHeight() * image.GetWidth());
    for (int32_t i = 0; i < image.GetHeight(); ++i) {
        for (int32_t j = 0; j < image.GetWidth(); ++j) {
            auto &pixel = image.GetPixel(i, j);
            temp_pixel_map[i * image.GetHeight() + j].red = pixel.red;
            temp_pixel_map[i * image.GetHeight() + j].green = pixel.green;
            temp_pixel_map[i * image.GetHeight() + j].blue = pixel.blue;
        }
    }

    RunKernel(image, image.GetPixelMap(), temp_pixel_map, kernel, middle_i, true);
    RunKernel(image, temp_pixel_map, image.GetPixelMap(), kernel, middle_i, false);
}
