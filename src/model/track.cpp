#include "music/model/track.h"

#include <string>
#include <utility>

#include "music/errors.h"

namespace music {
namespace {

void check_duration(Duration duration)
{
    if (duration == 0 || duration > 86400) {
        throw ValidationError("duration must be between 1 and 86400 seconds");
    }
}

void check_year(unsigned year)
{
    if (year < 1900 || year > 2100) {
        throw ValidationError("year must be between 1900 and 2100");
    }
}

} // namespace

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

Track::Track(Track&& other) noexcept
    : Entity(std::move(other))
    , artist_id_(other.artist_id_)
    , duration_(other.duration_)
    , year_(other.year_)
    , genre_(other.genre_)
    , plays_(other.plays_)
{
}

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

Id Track::artist_id() const noexcept
{
    return artist_id_;
}

unsigned Track::year() const noexcept
{
    return year_;
}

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

std::string Track::kind() const
{
    return "track";
}

std::string Track::describe() const
{
    return "track " + std::to_string(id()) + " \"" + title() + "\", " + format_duration(duration_)
           + ", " + std::to_string(year_) + ", " + to_string(genre_);
}

void mark_played(Track& track)
{
    ++track.plays_;
}

} // namespace music
