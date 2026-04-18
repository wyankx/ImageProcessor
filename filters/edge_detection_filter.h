#pragma once

#include <cstdint>
#include "base_filter.h"

class EdgeDetectionFilter final : public Filter {
private:
    uint8_t threshold_;

public:
    static constexpr std::string_view DOC =
        "-edge: edge detection. arguments:\n"
        "\tthreshold: float from 0 to 1, relative value of pixel to be detected as edge\n";

    explicit EdgeDetectionFilter(float threshold);
    void Apply(Image& image) override;
};
