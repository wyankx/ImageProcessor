#pragma once

#include "base_filter.h"

class GaussBlurFilter final : public Filter {
private:
    double sigma_;

public:
    static constexpr std::string_view DOC =
        "-blur: gaussian blur. arguments:\n"
        "\tsigma: float from 0 to 1024 describing the power of blur\n";

    explicit GaussBlurFilter(double sigma);
    void Apply(Image& image) override;
};
