#include "music/model/album.h"

#include <algorithm>
#include <numeric>
#include <utility>

#include "music/errors.h"

namespace music {

namespace {

// Checks the album year.
void check_year(unsigned year)
{
    if (year < 1900 || year > 2100) {
        throw ValidationError("year must be between 1900 and 2100");
    }
}

} // namespace

// Creates an album with a new id.
Album::Album(std::string title, Id artist_id, unsigned year)
    : Entity(std::move(title))
    , artist_id_(artist_id)
    , year_(year)
{
    if (artist_id_ == invalid_id) {
        throw ValidationError("album must have an artist");
    }
    check_year(year_);
}

// Creates an album with a saved id.
Album::Album(Id id, std::string title, Id artist_id, unsigned year)
    : Entity(id, std::move(title))
    , artist_id_(artist_id)
    , year_(year)
{
    if (artist_id_ == invalid_id) {
        throw ValidationError("album must have an artist");
    }
    check_year(year_);
}

// Returns the artist id.
Id Album::artist_id() const noexcept
{
    return artist_id_;
}

// Returns the album year.
unsigned Album::year() const noexcept
{
    return year_;
}

// Adds a track when it is new.
void Album::add_track(std::shared_ptr<Track> track)
{
    if (!track) {
        throw ValidationError("cannot add a null track");
    }

    const Id id = track->id();
    const bool known = std::any_of(tracks_.begin(), tracks_.end(),
                                   [id](const std::shared_ptr<Track>& item) {
                                       return item->id() == id;
                                   });
    if (known) {
        return;
    }

    tracks_.push_back(std::move(track));
}

// Returns all album tracks.
const std::vector<std::shared_ptr<Track>>& Album::tracks() const noexcept
{
    return tracks_;
}

// Sums the track lengths.
Duration Album::total_duration() const
{
    return std::accumulate(tracks_.begin(), tracks_.end(), Duration{0},
                           [](Duration sum, const std::shared_ptr<Track>& track) {
                               return sum + track->duration();
                           });
}

// Returns the album type name.
std::string Album::kind() const
{
    return "album";
}

// Builds the album description.
std::string Album::describe() const
{
    const std::string label = tracks_.size() == 1 ? " track, " : " tracks, ";
    return "album " + std::to_string(id()) + " \"" + title() + "\", " + std::to_string(year_)
           + ", " + std::to_string(tracks_.size()) + label + format_duration(total_duration());
}

} // namespace music
