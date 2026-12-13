#include "music/errors.h"

namespace music {

// Creates the error with a message.
CatalogError::CatalogError(const std::string& message)
    : std::runtime_error(message)
{
}

// Creates a validation error.
ValidationError::ValidationError(const std::string& message)
    : CatalogError(message)
{
}

// Creates a not found error.
NotFoundError::NotFoundError(const std::string& message)
    : CatalogError(message)
{
}

} // namespace music
