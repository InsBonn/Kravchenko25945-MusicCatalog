#pragma once

#include <string>

#include "music/model/entity.h"
#include "music/types.h"

namespace music {

class CatalogLoader;

/// One music track of the catalog.
class Track final : public Entity {
public:
    Track(std::string title, Id artist_id, Duration duration, unsigned year,
          Genre genre = Genre::other);
    Track(Id id, std::string title, Id artist_id, Duration duration, unsigned year,
          Genre genre = Genre::other);

    Track(const Track& other);
    Track(Track&& other) noexcept;
    Track& operator=(const Track& other);
    Track& operator=(Track&& other) noexcept;

    Id artist_id() const noexcept;
    /// Returns the track length.
    Duration duration() const noexcept { return duration_; }
    unsigned year() const noexcept;
    Genre genre() const noexcept;

    /// Sets the track length after the range check.
    void set_duration(Duration duration);

    /// Sets the release year after the range check.
    void set_year(unsigned year);

    unsigned plays() const noexcept;

    std::string kind() const override;
    std::string describe() const override;

private:
    /// The loader reads tracks from a file and puts the play counter back.
    friend class CatalogLoader;

    /// Free function registered as a friend to increase the play counter.
    friend void mark_played(Track& track);

    Id artist_id_;
    Duration duration_;
    unsigned year_;
    Genre genre_;
    unsigned plays_{0};
};

/// Counts one playback of the track.
void mark_played(Track& track);

} // namespace music
