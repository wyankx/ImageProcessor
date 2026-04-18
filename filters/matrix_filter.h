#pragma once

#include <array>
#include <cstdint>
#include "base_filter.h"

class MatrixFilter : public Filter {
private:
    static const int MATRIX_SIZE = 3;
    std::array<std::array<int32_t, MATRIX_SIZE>, MATRIX_SIZE> matrix_;

public:
    explicit MatrixFilter(std::array<std::array<int32_t, 3>, 3> matrix);
    void Apply(Image& image) override;
};
