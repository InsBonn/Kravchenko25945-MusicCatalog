#pragma once

#include <memory>
#include <string>
#include <vector>

#include "music/model/entity.h"
#include "music/model/track.h"
#include "music/types.h"

namespace music {

/// Album groups its tracks.
class Album final : public Entity {
public:
    Album(std::string title, Id artist_id, unsigned year);
    Album(Id id, std::string title, Id artist_id, unsigned year);

    Id artist_id() const noexcept;
    unsigned year() const noexcept;

    /// Adds a track and rejects a null pointer.
    void add_track(std::shared_ptr<Track> track);

    const std::vector<std::shared_ptr<Track>>& tracks() const noexcept;
    /// Returns the number of tracks.
    std::size_t size() const noexcept { return tracks_.size(); }

    /// Returns the total length in seconds.
    Duration total_duration() const;

    std::string kind() const override;
    std::string describe() const override;

private:
    Id artist_id_;
    unsigned year_;
    std::vector<std::shared_ptr<Track>> tracks_;
};

} // namespace music
