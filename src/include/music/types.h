#pragma once

#include <cstdint>
#include <string>

namespace music {

/// Identifier of every object stored in the catalog.
using Id = std::uint32_t;

/// Length of a track or a playlist in seconds.
using Duration = std::uint32_t;

/// Identifier that does not belong to any object.
inline constexpr Id invalid_id = 0;

/// Music genres supported by the catalog.
enum class Genre { pop, rock, jazz, classical, electronic, other };

/// Removes spaces at both ends of the text.
std::string trim(const std::string& text);

/// Writes seconds as "minutes:seconds", for example 245 -> "4:05".
std::string format_duration(Duration seconds);

/// Returns the genre name, for example "rock".
std::string to_string(Genre genre);

/// Reads a genre name. Unknown text gives Genre::other.
Genre genre_from_string(const std::string& text);

} // namespace music
