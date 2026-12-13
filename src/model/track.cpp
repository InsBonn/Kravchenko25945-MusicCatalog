#include "music/model/track.h"

#include <string>
#include <utility>

#include "music/errors.h"

namespace music {
namespace {

// Checks the track length.
void check_duration(Duration duration)
{
    if (duration == 0 || duration > 86400) {
        throw ValidationError("duration must be between 1 and 86400 seconds");
    }
}

// Checks the release year.
void check_year(unsigned year)
{
    if (year < 1900 || year > 2100) {
        throw ValidationError("year must be between 1900 and 2100");
    }
}

} // namespace

// Creates a track with a new id.
Track::Track(std::string title, Id artist_id, Duration duration, unsigned year, Genre genre)
    : Entity(std::move(title))
    , artist_id_(artist_id)
    , duration_(duration)
    , year_(year)
    , genre_(genre)
{
    if (artist_id_ == invalid_id) {
        throw ValidationError("track must have an artist");
    }
    check_duration(duration_);
    check_year(year_);
}

// Creates a track with a saved id.
Track::Track(Id id, std::string title, Id artist_id, Duration duration, unsigned year, Genre genre)
    : Entity(id, std::move(title))
    , artist_id_(artist_id)
    , duration_(duration)
    , year_(year)
    , genre_(genre)
{
    if (artist_id_ == invalid_id) {
        throw ValidationError("track must have an artist");
    }
    check_duration(duration_);
    check_year(year_);
}

// Creates a copy of the track.
Track::Track(const Track& other)
    : Entity(other)
    , artist_id_(other.artist_id_)
    , duration_(other.duration_)
    , year_(other.year_)
    , genre_(other.genre_)
    , plays_(other.plays_)
{
}

// Moves the track data.
Track::Track(Track&& other) noexcept
    : Entity(std::move(other))
    , artist_id_(other.artist_id_)
    , duration_(other.duration_)
    , year_(other.year_)
    , genre_(other.genre_)
    , plays_(other.plays_)
{
}

// Copies the track data.
Track& Track::operator=(const Track& other)
{
    if (this != &other) {
        Entity::operator=(other);
        artist_id_ = other.artist_id_;
        duration_ = other.duration_;
        year_ = other.year_;
        genre_ = other.genre_;
        plays_ = other.plays_;
    }
    return *this;
}

// Moves the track data.
Track& Track::operator=(Track&& other) noexcept
{
    if (this != &other) {
        Entity::operator=(std::move(other));
        artist_id_ = other.artist_id_;
        duration_ = other.duration_;
        year_ = other.year_;
        genre_ = other.genre_;
        plays_ = other.plays_;
    }
    return *this;
}

// Returns the artist id.
Id Track::artist_id() const noexcept
{
    return artist_id_;
}

// Returns the release year.
unsigned Track::year() const noexcept
{
    return year_;
}

// Returns the track genre.
Genre Track::genre() const noexcept
{
    return genre_;
}

// Checks and stores the track length.
void Track::set_duration(Duration duration)
{
    check_duration(duration);
    duration_ = duration;
}

// Checks and stores the release year.
void Track::set_year(unsigned year)
{
    check_year(year);
    year_ = year;
}

// Returns the play count.
unsigned Track::plays() const noexcept
{
    return plays_;
}

// Returns the track type name.
std::string Track::kind() const
{
    return "track";
}

// Builds the track description.
std::string Track::describe() const
{
    return "track " + std::to_string(id()) + " \"" + title() + "\", " + format_duration(duration_)
           + ", " + std::to_string(year_) + ", " + to_string(genre_);
}

// Counts one playback.
void mark_played(Track& track)
{
    ++track.plays_;
}

} // namespace music
