#pragma once

#include <cstdint>
#include "base_filter.h"

namespace {
struct PointPosition {
    float d = 0;
    float t = 0;
};
struct PointCoords {
    int32_t x = 0;
    int32_t y = 0;
};
};  // namespace

class GlassLozengeFilter final : public Filter {
private:
    int32_t p1x_, p1y_, p2x_, p2y_;
    float radius_, radius_sq_, refraction_;
    PointPosition GetPointPosition(int32_t x, int32_t y) const;
    PointCoords GetNewPointCoords(int32_t x, int32_t y, PointPosition point_pos) const;

public:
    static constexpr std::string_view DOC =
        "-glass-lozenge: Creates a lozenge-shaped lens and distorts the portion of the image over which the lens is "
        "placed. arguments:\n"
        "\tp1x, p1y, p2x, p2y: coordinates of points, where lens is located (in pixels).\n"
        "\tradius: raduis of lens (in pixels).\n"
        "\trefraction: float from 0 to 10. refraction of light.\n"
        "\tneg: 0 or 1 meaning direction of lens.\n";

    explicit GlassLozengeFilter(int32_t p1x, int32_t p1y, int32_t p2x, int32_t p2y, float radius, float refraction,
                                bool neg);
    void Apply(Image& image) override;
};
