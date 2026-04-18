#include "c_exceptions.h"
#include "filters_registry.h"

FilterRegistry& FilterRegistry::Instance() {
    static FilterRegistry instance;
    return instance;
}

void FilterRegistry::RegisterFilter(std::string& name, FilterConverter& conv_func, std::string_view& doc) {
    filter_name_to_generator_[name] = conv_func;
    filter_docs_.push_back(doc);
}

std::unique_ptr<Filter> FilterRegistry::GetFilter(std::string& name, std::vector<std::string>& args) {
    auto filter_generator = filter_name_to_generator_.find(name);
    if (filter_generator == filter_name_to_generator_.end()) {
        throw EBadArgumentValue("Filter named " + name + " not found");
    }
    return filter_generator->second(args);
}

const std::vector<std::string_view>& FilterRegistry::GetDocs() const {
    return filter_docs_;
}

FilterRegistrator::FilterRegistrator(std::string name, FilterConverter conv_func, std::string_view doc) {
    FilterRegistry::Instance().RegisterFilter(name, conv_func, doc);
}
