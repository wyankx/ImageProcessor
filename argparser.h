#pragma once

#include <string>
#include "filters_factory.h"

class ArgParser {
private:
    bool show_info_ = false;
    std::string filename_;
    std::string target_filename_;
    FilterArgumentsCollection filters_arguments_;

public:
    ArgParser(int& argc, char**& argv);
    bool IsInfoCall() const {
        return show_info_;
    }
    const std::string& GetFilename() const {
        return filename_;
    }
    const std::string& GetTargetFilename() const {
        return target_filename_;
    }
    FilterArgumentsCollection& GetFiltersArguments() {
        return filters_arguments_;
    }
};
