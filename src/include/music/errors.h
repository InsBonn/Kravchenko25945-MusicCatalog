#pragma once

#include <stdexcept>
#include <string>

namespace music {

/// Base exception. Every error raised by the catalog library is a child of it.
class CatalogError : public std::runtime_error {
public:
    explicit CatalogError(const std::string& message);
};

/// Input data does not pass the class invariant, for example an empty title.
class ValidationError : public CatalogError {
public:
    explicit ValidationError(const std::string& message);
};

/// Object with the requested id is absent in the repository.
class NotFoundError : public CatalogError {
public:
    explicit NotFoundError(const std::string& message);
};

} // namespace music
