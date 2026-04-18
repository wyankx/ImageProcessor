#include "c_exceptions.h"
#include "neg_filter.h"
#include "filters_registry.h"

inline const auto NEG_FILTER_REG = FilterRegistrator(
    "neg",
    [](std::vector<std::string> &args) {
        if (args.empty() == false) {
            throw EBadArgumentsCnt("Unexpected argument for neg filter");
        };
        return std::make_unique<NegFilter>();
    },
    NegFilter::DOC);

void NegFilter::Apply(Image &image) {
    auto &pixel_map = image.GetPixelMap();
    for (auto &pixel : pixel_map) {
        pixel.red = MaxColorValue - pixel.red;
        pixel.green = MaxColorValue - pixel.green;
        pixel.blue = MaxColorValue - pixel.blue;
    }
}
