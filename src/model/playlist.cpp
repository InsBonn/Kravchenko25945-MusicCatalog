#include "music/model/playlist.h"

#include <algorithm>
#include <numeric>
#include <utility>

namespace music {

Playlist::Playlist(std::string title, Id owner_id)
    : Entity(std::move(title))
    , owner_id_(owner_id)
{
}

Playlist::Playlist(Id id, std::string title, Id owner_id)
    : Entity(id, std::move(title))
    , owner_id_(owner_id)
{
}

// Only the id, the title and the length are taken, the item is a frozen copy of the track.
void Playlist::add_item(const Track& track)
{
    add_item(track.id(), track.title(), track.duration());
}

void Playlist::add_item(Id track_id, const std::string& title, Duration duration)
{
    const bool known = std::any_of(items_.begin(), items_.end(),
                                   [track_id](const PlaylistItem& item) {
                                       return item.track_id == track_id;
                                   });
    if (known) {
        return;
    }

    items_.push_back(PlaylistItem{track_id, title, duration});
}

bool Playlist::remove_item(Id track_id)
{
    std::vector<PlaylistItem>::iterator found = std::find_if(items_.begin(), items_.end(),
                                    [track_id](const PlaylistItem& item) {
                                        return item.track_id == track_id;
                                    });
    if (found == items_.end()) {
        return false;
    }

    items_.erase(found);
    return true;
}

const std::vector<PlaylistItem>& Playlist::items() const noexcept
{
    return items_;
}

std::size_t Playlist::size() const noexcept
{
    return items_.size();
}

Duration Playlist::total_duration() const
{
    return std::accumulate(items_.begin(), items_.end(), Duration{0},
                           [](Duration sum, const PlaylistItem& item) {
                               return sum + item.duration;
                           });
}

std::string Playlist::kind() const
{
    return "playlist";
}

std::string Playlist::describe() const
{
    const std::string label = items_.size() == 1 ? " item, " : " items, ";
    return "playlist " + std::to_string(id()) + " \"" + title() + "\", "
           + std::to_string(items_.size()) + label + format_duration(total_duration());
}

} // namespace music
