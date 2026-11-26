#pragma once

#include <string>

#include "music/catalog/catalog.h"

namespace music {

/**
 * \brief Loads the catalog from a text file.
 *
 * One line holds one object, fields are separated by ';'. The first field is
 * the type name, the second one is the saved identifier. Empty lines and lines
 * that start with '#' are skipped.
 */
class CatalogLoader {
public:
    explicit CatalogLoader(Catalog& catalog);

    /// Reads the file and adds every object. Throws CatalogError on bad input.
    void load(const std::string& path);

    /// Writes the current catalog into the file.
    void save(const std::string& path) const;

private:
    Catalog& catalog_;
};

} // namespace music
