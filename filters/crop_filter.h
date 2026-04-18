#pragma once

#include <cstdint>
#include "base_filter.h"

class CropFilter final : public Filter {
private:
    int32_t width_ = 0;
    int32_t height_ = 0;

public:
    static constexpr std::string_view DOC =
        "-crop: crop filter. arguments:\n"
        "\twidth: new width in pixels\n"
        "\theight: new height in pixels\n";

    explicit CropFilter(int32_t& width, int32_t& height);
    void Apply(Image& image) override;
};
