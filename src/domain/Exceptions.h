#pragma once
#include <string>
#include <stdexcept>

class ValidationException : public std::runtime_error {
public:
    explicit ValidationException(const std::string& message);
};

class RepositoryException : public std::runtime_error {
public:
    explicit RepositoryException(const std::string& message);
};
