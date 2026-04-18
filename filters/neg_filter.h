#pragma once

#include "base_filter.h"

class NegFilter final : public Filter {
public:
    static constexpr std::string_view DOC = "-neg: negative filter\n";

    explicit NegFilter() = default;
    void Apply(Image& image) override;
};
