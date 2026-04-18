#pragma once

#include <string>
#include <vector>
#include "filters.h"

struct FilterArguments {
    std::string filter_name;
    std::vector<std::string> args;
};

using FilterArgumentsCollection = std::vector<FilterArguments>;

FiltersCollection GetFilters(FilterArgumentsCollection& filter_arguments);
