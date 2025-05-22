#include "Exceptions.h"

ValidationException::ValidationException(const std::string& message)
        : std::runtime_error("Validation error: " + message) {}

RepositoryException::RepositoryException(const std::string& message)
        : std::runtime_error("Repository error: " + message) {}
