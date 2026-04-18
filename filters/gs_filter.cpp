#include "c_exceptions.h"
#include "gs_filter.h"
#include "filters_registry.h"

inline const auto GS_FILTER_REG = FilterRegistrator(
    "gs",
    [](std::vector<std::string> &args) {
        if (args.empty() == false) {
            throw EBadArgumentsCnt("Unexpected argument for gs filter");
        };
        return std::make_unique<GsFilter>();
    },
    GsFilter::DOC);

void GsFilter::Apply(Image &image) {
    constexpr const float RedPart = 0.299;
    constexpr const float GreenPart = 0.587;
    constexpr const float BluePart = 0.114;

    auto &pixel_map = image.GetPixelMap();
    for (auto &pixel : pixel_map) {
        uint8_t gs_value =
            static_cast<uint8_t>(RedPart * static_cast<float>(pixel.red) + GreenPart * static_cast<float>(pixel.green) +
                                 BluePart * static_cast<float>(pixel.blue));
        pixel.red = gs_value;
        pixel.green = gs_value;
        pixel.blue = gs_value;
    }
}
