#include "edge_detection_filter.h"
#include "c_exceptions.h"
#include "gs_filter.h"
#include "matrix_filter.h"
#include "filters_registry.h"

inline const auto EDGE_FILTER_REG = FilterRegistrator(
    "edge",
    [](std::vector<std::string> &args) {
        if (args.size() != 1) {
            throw EBadArgumentsCnt("Expected 1 argument for edge filter");
        };

        float threshold = 0;
        try {
            threshold = std::stof(args[0]);
        } catch (const std::exception &e) {
            throw EBadArgumentType("Wrong type for arguments in edge detection filter");
        }

        if (threshold < 0 || threshold > 1) {
            throw EBadArgumentValue("Threshold for edge detection filter must be in range from 0 to 1");
        }

        return std::make_unique<EdgeDetectionFilter>(threshold);
    },
    EdgeDetectionFilter::DOC);

EdgeDetectionFilter::EdgeDetectionFilter(float threshold) {
    threshold_ = static_cast<uint8_t>(MaxColorValue * threshold);
}

void EdgeDetectionFilter::Apply(Image &image) {
    GsFilter().Apply(image);
    MatrixFilter({{
                     {0, -1, 0},
                     {-1, 4, -1},
                     {0, -1, 0},
                 }})
        .Apply(image);

    auto &pixel_map = image.GetPixelMap();
    for (auto &pixel : pixel_map) {
        uint8_t new_value = 0;
        if (pixel.red > threshold_) {
            new_value = MaxColorValue;
        }
        pixel.red = new_value;
        pixel.green = new_value;
        pixel.blue = new_value;
    }
}
