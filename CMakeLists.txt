add_executable(
    image_processor
    image_processor.cpp
    image_loader.cpp
    bmp_image_loader.cpp
    filters.cpp
    filters_factory.cpp
    filters_registry.cpp
    argparser.cpp
    filters/crop_filter.cpp
    filters/gs_filter.cpp
    filters/neg_filter.cpp
    filters/matrix_filter.cpp
    filters/sharpening_filter.cpp
    filters/edge_detection_filter.cpp
    filters/gauss_blur_filter.cpp
    filters/glass_lozenge_filter.cpp
)

target_include_directories(
  image_processor PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}"
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
