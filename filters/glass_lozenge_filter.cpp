#include <cstdint>
#include <cmath>
#include "base_image_loader.h"
#include "c_exceptions.h"
#include "glass_lozenge_filter.h"
#include "filters_registry.h"

inline const auto GLASS_LOZENGE_FILTER_REG = FilterRegistrator(
    "glass-lozenge",
    [](std::vector<std::string> &args) {
        if (args.size() != 6 && args.size() != 7) {  // NOLINT
            throw EBadArgumentsCnt("Expected 6 or 7 arguments for glass lozenge filter");
        };

        int32_t p1x = 0;
        int32_t p1y = 0;
        int32_t p2x = 0;
        int32_t p2y = 0;
        float radius = 0;
        float refraction = 0;
        try {
            p1x = std::stoi(args[0]);
            p1y = std::stoi(args[1]);
            p2x = std::stoi(args[2]);
            p2y = std::stoi(args[3]);
            radius = std::stof(args[4]);
            refraction = std::stof(args[5]);  // NOLINT
        } catch (const std::exception &e) {
            throw EBadArgumentType("Wrong type for arguments in glass lozenge filter");
        }
        bool neg = false;
        if (args.size() == 7 && args[6] == "1") {  // NOLINT
            neg = true;
        }

        constexpr const float MinRefraction = 0;
        constexpr const float MaxRefraction = 10;
        if (refraction < MinRefraction) {
            throw EBadArgumentValue("Refraction for glass lozenge filter should be positive");
        }
        if (refraction > MaxRefraction) {
            throw EBadArgumentValue("Refraction for glass lozenge filter should be less than 10");
        }
        if (radius <= 0) {
            throw EBadArgumentValue("Radius for glass lozenge filter should be positive");
        }

        return std::make_unique<GlassLozengeFilter>(p1x, p1y, p2x, p2y, radius, refraction, neg);
    },
    GlassLozengeFilter::DOC);

GlassLozengeFilter::GlassLozengeFilter(int32_t p1x, int32_t p1y, int32_t p2x, int32_t p2y, float radius,
                                       float refraction, bool neg)
    : p1x_(p1x), p1y_(p1y), p2x_(p2x), p2y_(p2y), radius_(radius), refraction_(refraction * (neg ? -1.f : 1.f)) {
    radius_sq_ = radius_ * radius_;
}

namespace {
float ScalarMult(int32_t p1x, int32_t p1y, int32_t p2x, int32_t p2y) {
    return static_cast<float>(p1x * p2x + p1y * p2y);
}
}  // namespace

PointPosition GlassLozengeFilter::GetPointPosition(int32_t x, int32_t y) const {
    float t = 0;
    float d = 0;

    if (p1x_ == p2x_ && p1y_ == p2y_) {
        t = -1;
        d = std::sqrt(ScalarMult(x - p1x_, y - p1y_, x - p1x_, y - p1y_));
    } else {
        t = ScalarMult(x - p1x_, y - p1y_, p2x_ - p1x_, p2y_ - p1y_) /
            ScalarMult(p2x_ - p1x_, p2y_ - p1y_, p2x_ - p1x_, p2y_ - p1y_);

        if (t < 0) {
            d = std::sqrt(ScalarMult(x - p1x_, y - p1y_, x - p1x_, y - p1y_));
        } else if (t > 1) {
            d = std::sqrt(ScalarMult(x - p2x_, y - p2y_, x - p2x_, y - p2y_));
        } else {
            d = std::sqrt(std::max(0.f, ScalarMult(x - p1x_, y - p1y_, x - p1x_, y - p1y_) -
                                            t * t * ScalarMult(p2x_ - p1x_, p2y_ - p1y_, p2x_ - p1x_, p2y_ - p1y_)));
        }
    }

    return PointPosition{.d = d, .t = t};
}

PointCoords GlassLozengeFilter::GetNewPointCoords(int32_t x, int32_t y, PointPosition point_pos) const {
    float &d = point_pos.d;
    float &t = point_pos.t;
    float new_d_mul = 1 + refraction_ * std::sqrt(radius_sq_ - d * d) / radius_;
    int32_t new_x = 0;
    int32_t new_y = 0;

    if (t < 0) {
        new_x = p1x_ + static_cast<int32_t>(new_d_mul * static_cast<float>(x - p1x_));
        new_y = p1y_ + static_cast<int32_t>(new_d_mul * static_cast<float>(y - p1y_));
    } else if (t > 1) {
        new_x = p2x_ + static_cast<int32_t>(new_d_mul * static_cast<float>(x - p2x_));
        new_y = p2y_ + static_cast<int32_t>(new_d_mul * static_cast<float>(y - p2y_));
    } else {
        new_x = p1x_ +
                static_cast<int32_t>(new_d_mul * (static_cast<float>(x - p1x_) - t * static_cast<float>(p2x_ - p1x_)) +
                                     t * static_cast<float>(p2x_ - p1x_));
        new_y = p1y_ +
                static_cast<int32_t>(new_d_mul * (static_cast<float>(y - p1y_) - t * static_cast<float>(p2y_ - p1y_)) +
                                     t * static_cast<float>(p2y_ - p1y_));
    }

    return PointCoords{.x = new_x, .y = new_y};
}

void GlassLozengeFilter::Apply(Image &image) {
    auto temp_pixel_map = std::vector<PixelData>(image.GetHeight() * image.GetWidth());
    for (int32_t i = 0; i < image.GetHeight(); ++i) {
        for (int32_t j = 0; j < image.GetWidth(); ++j) {
            auto &pixel = image.GetPixel(i, j);
            temp_pixel_map[i * image.GetHeight() + j].red = pixel.red;
            temp_pixel_map[i * image.GetHeight() + j].green = pixel.green;
            temp_pixel_map[i * image.GetHeight() + j].blue = pixel.blue;
        }
    }

    for (int32_t y = 0; y < image.GetHeight(); ++y) {
        for (int32_t x = 0; x < image.GetWidth(); ++x) {
            if (x == p1x_ && y == p1y_) {
                continue;
            }

            if (x == p2x_ && y == p2y_) {
                continue;
            }

            auto point_pos = GetPointPosition(x, y);

            if (point_pos.d > radius_) {
                continue;
            }

            auto new_point_coords = GetNewPointCoords(x, y, point_pos);
            int32_t &new_x = new_point_coords.x;
            int32_t &new_y = new_point_coords.y;

            auto &pixel_data = temp_pixel_map[std::min(image.GetHeight() - 1, std::max(0, new_y)) * image.GetWidth() +
                                              std::min(image.GetWidth() - 1, std::max(0, new_x))];
            auto &target_pixel = image.GetPixel(y, x);
            target_pixel = pixel_data;
        }
    }
}
