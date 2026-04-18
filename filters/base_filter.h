#pragma once

#include "base_image_loader.h"
#include <string_view>

class Filter {
protected:
    Filter() = default;

public:
    static constexpr std::string_view DOC;

    virtual void Apply(Image &image) = 0;
    virtual ~Filter() = default;
};
