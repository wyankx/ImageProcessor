#include "filters.h"
#include "filters_factory.h"
#include "filters_registry.h"

FiltersCollection GetFilters(FilterArgumentsCollection& filters_arguments) {
    FiltersCollection filters;
    for (auto& filter_args : filters_arguments) {
        filters.push_back(FilterRegistry::Instance().GetFilter(filter_args.filter_name, filter_args.args));
    }
    return filters;
};
