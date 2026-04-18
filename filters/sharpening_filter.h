#pragma once

#include "matrix_filter.h"

class SharpeningFilter final : public MatrixFilter {
public:
    static constexpr std::string_view DOC = "-sharp: sharpening filter\n";

    explicit SharpeningFilter();
};
