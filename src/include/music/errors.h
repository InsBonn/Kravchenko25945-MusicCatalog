#pragma once

#include <stdexcept>
#include <string>

namespace music {

/// Base error of the catalog library.
class CatalogError : public std::runtime_error {
public:
    explicit CatalogError(const std::string& message);
};

/// Bad input data, for example an empty title.
class ValidationError : public CatalogError {
public:
    explicit ValidationError(const std::string& message);
};

/// The object with this id is not found.
class NotFoundError : public CatalogError {
public:
    explicit NotFoundError(const std::string& message);
};

} // namespace music
