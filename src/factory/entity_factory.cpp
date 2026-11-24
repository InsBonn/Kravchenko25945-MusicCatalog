#include "music/factory/entity_factory.h"

#include <exception>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "music/errors.h"
#include "music/model/album.h"
#include "music/model/person.h"
#include "music/model/playlist.h"
#include "music/model/track.h"
#include "music/types.h"

namespace music {

namespace {

// Reads a number that has to fit the target type, bad or too large text is rejected.
template <typename T>
T read_number(const std::string& text, const std::string& kind)
{
    try {
        std::size_t used = 0;
        const unsigned long value = std::stoul(text, &used);
        if (used != text.size() || text.find('-') != std::string::npos ||
            value > std::numeric_limits<T>::max()) {
            throw std::invalid_argument(text);
        }
        return static_cast<T>(value);
    } catch (const std::exception&) {
        throw ValidationError(kind + " line has a bad number: '" + text + "'");
    }
}

// Years use stoi, ids use stoul, so a large id is not cut to the size of int.
int read_int(const std::string& text, const std::string& kind)
{
    try {
        std::size_t used = 0;
        const int value = std::stoi(text, &used);
        if (used != text.size() || value < 0) {
            throw std::invalid_argument(text);
        }
        return value;
    } catch (const std::exception&) {
        throw ValidationError(kind + " line has a bad number: '" + text + "'");
    }
}

} // namespace

EntityFactory::~EntityFactory() = default;

std::string TrackFactory::kind() const
{
    return "track";
}

std::shared_ptr<Entity> TrackFactory::make(const std::vector<std::string>& fields) const
{
    if (fields.size() != 8) {
        throw ValidationError("track line needs 8 fields");
    }

    const Id id = read_number<Id>(fields[1], "track");
    const Id artist_id = read_number<Id>(fields[3], "track");
    const Duration duration = read_number<Duration>(fields[4], "track");
    const unsigned year = static_cast<unsigned>(read_int(fields[5], "track"));
    const Genre genre = genre_from_string(fields[6]);

    return std::make_shared<Track>(id, fields[2], artist_id, duration, year, genre);
}

std::string ArtistFactory::kind() const
{
    return "artist";
}

std::shared_ptr<Entity> ArtistFactory::make(const std::vector<std::string>& fields) const
{
    if (fields.size() != 4) {
        throw ValidationError("artist line needs 4 fields");
    }

    const Id id = read_number<Id>(fields[1], "artist");
    return std::make_shared<Artist>(id, fields[2], fields[3]);
}

std::string AlbumFactory::kind() const
{
    return "album";
}

std::shared_ptr<Entity> AlbumFactory::make(const std::vector<std::string>& fields) const
{
    if (fields.size() != 5) {
        throw ValidationError("album line needs 5 fields");
    }

    const Id id = read_number<Id>(fields[1], "album");
    const Id artist_id = read_number<Id>(fields[3], "album");
    const unsigned year = static_cast<unsigned>(read_int(fields[4], "album"));
    return std::make_shared<Album>(id, fields[2], artist_id, year);
}

std::string PlaylistFactory::kind() const
{
    return "playlist";
}

std::shared_ptr<Entity> PlaylistFactory::make(const std::vector<std::string>& fields) const
{
    if (fields.size() != 4) {
        throw ValidationError("playlist line needs 4 fields");
    }

    const Id id = read_number<Id>(fields[1], "playlist");
    const Id owner_id = read_number<Id>(fields[3], "playlist");
    return std::make_shared<Playlist>(id, fields[2], owner_id);
}

} // namespace music
