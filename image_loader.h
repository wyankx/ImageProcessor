#pragma once

#include <memory>
#include <string>
#include "base_image_loader.h"

std::unique_ptr<Image> GetImage(const std::string &filename);
