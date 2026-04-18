#pragma once

#include "base_filter.h"

class GsFilter final : public Filter {
public:
    static constexpr std::string_view DOC = "-gs: grayscale filter\n";

    explicit GsFilter() = default;
    void Apply(Image& image) override;
};
