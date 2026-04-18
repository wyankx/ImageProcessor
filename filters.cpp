#include "filters.h"

void ApplyFilters(FiltersCollection &filters, Image &image) {
    for (auto &filter : filters) {
        filter->Apply(image);
    }
}
