#pragma once

#include <string>

#include "music/catalog/catalog.h"

namespace music {

/// Loads the catalog from a text file.
class CatalogLoader {
public:
    explicit CatalogLoader(Catalog& catalog);

    /// Loads the objects from the file.
    void load(const std::string& path);

    /// Saves the objects into the file.
    void save(const std::string& path) const;

private:
    Catalog& catalog_;
};

} // namespace music
