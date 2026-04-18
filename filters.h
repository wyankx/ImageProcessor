#pragma once

#include <string_view>
#include <vector>
#include <memory>
#include "base_image_loader.h"
#include "filters/base_filter.h"
#include "filters/crop_filter.h"
#include "filters/gs_filter.h"
#include "filters/neg_filter.h"
#include "filters/matrix_filter.h"
#include "filters/sharpening_filter.h"
#include "filters/edge_detection_filter.h"
#include "filters/gauss_blur_filter.h"
#include "filters/glass_lozenge_filter.h"

// Help function
using FiltersCollection = std::vector<std::unique_ptr<Filter>>;

void ApplyFilters(FiltersCollection& filters, Image& image);
