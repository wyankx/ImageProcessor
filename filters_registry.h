#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include "filters/base_filter.h"

using FilterConverter = std::function<std::unique_ptr<Filter>(std::vector<std::string>&)>;

class FilterRegistry {
public:
    static FilterRegistry& Instance();
    void RegisterFilter(std::string& name, FilterConverter& conv_func, std::string_view& doc);
    std::unique_ptr<Filter> GetFilter(std::string& name, std::vector<std::string>& args);
    const std::vector<std::string_view>& GetDocs() const;

    FilterRegistry(const FilterRegistry&) = delete;
    FilterRegistry& operator=(const FilterRegistry&) = delete;

private:
    std::unordered_map<std::string, FilterConverter> filter_name_to_generator_;
    std::vector<std::string_view> filter_docs_;

    FilterRegistry() = default;
    ~FilterRegistry() = default;
};

struct FilterRegistrator {
    FilterRegistrator(std::string name, FilterConverter conv_func, std::string_view doc);
};
