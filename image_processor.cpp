#include <iostream>
#include <memory>
#include "argparser.h"
#include "filters.h"
#include "filters_factory.h"
#include "filters_registry.h"
#include "image_loader.h"

namespace {
void ShowInfo() {
    std::cout << "Image proccessor\n";
    std::cout << "Usage: image_processor [filename target_filename [filter_flag filter_arguments ...] ...]\n\n";

    std::cout << "Call without arguments shows this help page\n";
    std::cout << "filename: filename of the input file\n";
    std::cout << "target_filename: filename of the output file\n\n";

    std::cout << "Supported filters:\n";

    for (auto& docs : FilterRegistry::Instance().GetDocs()) {
        std::cout << docs;
    }
}
}  // namespace

int main(int argc, char** argv) {
    // Argument parsing
    std::unique_ptr<ArgParser> argparser;
    try {
        argparser = std::make_unique<ArgParser>(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Wrong arguments: " << e.what() << std::endl;
        return -1;
    }

    // Show helper if requested
    if (argparser->IsInfoCall()) {
        ShowInfo();

        return 0;
    }

    // Load image
    std::unique_ptr<Image> image;
    try {
        image = GetImage(argparser->GetFilename());
    } catch (const std::exception& e) {
        std::cerr << "Error while loading the image: " << e.what() << std::endl;
        return -1;
    }

    // Get filters
    FiltersCollection filters;
    try {
        filters = GetFilters(argparser->GetFiltersArguments());
    } catch (const std::exception& e) {
        std::cerr << "Error while creating filters: " << e.what() << std::endl;
        return -1;
    }

    // Apply filters
    ApplyFilters(filters, *image);

    // Save image
    try {
        image->SaveImage(argparser->GetTargetFilename());
    } catch (const std::exception& e) {
        std::cerr << "Error while saving the file: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}
