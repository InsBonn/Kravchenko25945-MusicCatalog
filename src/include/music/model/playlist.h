#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "music/model/entity.h"
#include "music/model/track.h"
#include "music/types.h"

namespace music {

/// One item of the playlist.
struct PlaylistItem {
    Id track_id{invalid_id};
    std::string title;
    Duration duration{0};
};

/// Playlist made of its items.
class Playlist final : public Entity {
public:
    Playlist(std::string title, Id owner_id);
    Playlist(Id id, std::string title, Id owner_id);

    /// Returns the owner id.
    Id owner_id() const noexcept { return owner_id_; }

    /// Copies the track data into a new item.
    void add_item(const Track& track);

    /// Adds an item from the given data.
    void add_item(Id track_id, const std::string& title, Duration duration);

    bool remove_item(Id track_id);

    const std::vector<PlaylistItem>& items() const noexcept;
    std::size_t size() const noexcept;

    Duration total_duration() const;

    std::string kind() const override;
    std::string describe() const override;

private:
    Id owner_id_;
    std::vector<PlaylistItem> items_;
};

} // namespace music
