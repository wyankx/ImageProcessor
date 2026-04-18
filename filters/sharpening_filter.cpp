#include "c_exceptions.h"
#include "sharpening_filter.h"
#include "filters_registry.h"

inline const auto SHARP_FILTER_REG = FilterRegistrator(
    "sharp",
    [](std::vector<std::string> &args) {
        if (args.empty() == false) {
            throw EBadArgumentsCnt("Unexpected argument for sharp filter");
        };
        return std::make_unique<SharpeningFilter>();
    },
    SharpeningFilter::DOC);

SharpeningFilter::SharpeningFilter() : MatrixFilter({{{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}}}){};  // NOLINT
