#include "music/errors.h"

namespace music {

CatalogError::CatalogError(const std::string& message)
    : std::runtime_error(message)
{
}

ValidationError::ValidationError(const std::string& message)
    : CatalogError(message)
{
}

NotFoundError::NotFoundError(const std::string& message)
    : CatalogError(message)
{
}

} // namespace music
