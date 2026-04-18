#pragma once

#include <stdexcept>
#include <string>

class EBadArgumentType : public std::runtime_error {
public:
    explicit EBadArgumentType(const std::string& message) : std::runtime_error(message) {
    }
};

class EBadArgumentValue : public std::runtime_error {
public:
    explicit EBadArgumentValue(const std::string& message) : std::runtime_error(message) {
    }
};

class EBadArgumentsCnt : public std::runtime_error {
public:
    explicit EBadArgumentsCnt(const std::string& message) : std::runtime_error(message) {
    }
};

class EBadFile : public std::runtime_error {
public:
    explicit EBadFile(const std::string& message) : std::runtime_error(message) {
    }
};
