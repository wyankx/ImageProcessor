#include "argparser.h"
#include "c_exceptions.h"

ArgParser::ArgParser(int& argc, char**& argv) {
    // Handle helper call
    if (argc == 1) {
        show_info_ = true;
        return;
    }
    show_info_ = false;

    // Get filenames
    if (argc < 3) {
        throw EBadArgumentsCnt("Too few arguments, need at least filename and target_filename");
    }

    filename_ = argv[1];
    target_filename_ = argv[2];

    // Gather filter arguments
    for (size_t i = 3; i < static_cast<size_t>(argc); ++i) {
        std::string filter_name = argv[i];
        if (filter_name.empty() || filter_name[0] != '-') {
            throw EBadArgumentsCnt("Expected filter name as " + std::to_string(i) + " argument");
        }
        filter_name.erase(0, 1);
        std::vector<std::string> filter_args;
        while (i + 1 < static_cast<size_t>(argc)) {
            ++i;
            std::string filter_arg = argv[i];
            if (filter_arg.empty() == false && filter_arg[0] == '-') {
                --i;
                break;
            }
            filter_args.push_back(filter_arg);
        }
        filters_arguments_.push_back(FilterArguments{.filter_name = filter_name, .args = filter_args});
    }
}
