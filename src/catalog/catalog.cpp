#include "music/catalog/catalog.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "music/errors.h"
#include "music/types.h"

namespace music {

// Creates an artist and stores it.
std::shared_ptr<Artist> Catalog::add_artist(const std::string& name,
                                           const std::string& country)
{
    std::shared_ptr<Artist> artist = std::make_shared<Artist>(name, country);
    artists_.add(artist);
    return artist;
}

// Creates a track after the artist check.
std::shared_ptr<Track> Catalog::add_track(const std::string& title, Id artist_id,
                                          Duration duration, unsigned year, Genre genre)
{
    if (!artists_.find(artist_id)) {
        throw NotFoundError("artist with id " + std::to_string(artist_id) + " was not found");
    }
    std::shared_ptr<Track> track =
        std::make_shared<Track>(title, artist_id, duration, year, genre);
    tracks_.add(track);
    return track;
}

// Creates an album after the artist check.
std::shared_ptr<Album> Catalog::add_album(const std::string& title, Id artist_id,
                                          unsigned year)
{
    if (!artists_.find(artist_id)) {
        throw NotFoundError("artist with id " + std::to_string(artist_id) + " was not found");
    }
    std::shared_ptr<Album> album = std::make_shared<Album>(title, artist_id, year);
    albums_.add(album);
    return album;
}

// Creates a playlist and stores it.
std::shared_ptr<Playlist> Catalog::add_playlist(const std::string& title, Id owner_id)
{
    std::shared_ptr<Playlist> playlist = std::make_shared<Playlist>(title, owner_id);
    playlists_.add(playlist);
    return playlist;
}

// Sends the object to the right store.
void Catalog::add_entity(std::shared_ptr<Entity> entity)
{
    if (std::shared_ptr<Track> track = std::dynamic_pointer_cast<Track>(entity)) {
        tracks_.add(track);
        return;
    }
    if (std::shared_ptr<Artist> artist = std::dynamic_pointer_cast<Artist>(entity)) {
        artists_.add(artist);
        return;
    }
    if (std::shared_ptr<Album> album = std::dynamic_pointer_cast<Album>(entity)) {
        albums_.add(album);
        return;
    }
    if (std::shared_ptr<Playlist> playlist = std::dynamic_pointer_cast<Playlist>(entity)) {
        playlists_.add(playlist);
        return;
    }
    throw CatalogError("unknown entity type");
}

// Finds the tracks of one artist.
std::vector<std::shared_ptr<Track>> Catalog::tracks_by_artist(Id artist_id) const
{
    return tracks_.find_all([artist_id](const std::shared_ptr<Track>& track) {
        return track->artist_id() == artist_id;
    });
}

// Finds the tracks longer than a limit.
std::vector<std::shared_ptr<Track>> Catalog::tracks_longer_than(Duration limit) const
{
    return tracks_.find_all([limit](const std::shared_ptr<Track>& track) {
        return track->duration() > limit;
    });
}

// Sorts the tracks by title.
std::vector<std::shared_ptr<Track>> Catalog::tracks_sorted_by_title() const
{
    return tracks_.sorted([](const std::shared_ptr<Track>& lhs,
                             const std::shared_ptr<Track>& rhs) {
        return lhs->title() < rhs->title();
    });
}

// Counts the tracks of one genre.
std::size_t Catalog::count_by_genre(Genre genre) const
{
    const std::vector<std::shared_ptr<Track>>& all = tracks_.all();
    const std::ptrdiff_t count = std::count_if(all.begin(), all.end(),
                                     [genre](const std::shared_ptr<Track>& track) {
                                         return track->genre() == genre;
                                     });
    return static_cast<std::size_t>(count);
}

// Builds the catalog report.
std::string Catalog::report() const
{
    const std::vector<std::shared_ptr<Track>>& all = tracks_.all();
    const Duration total = std::accumulate(
        all.begin(), all.end(), Duration{0},
        [](Duration sum, const std::shared_ptr<Track>& track) {
            return sum + track->duration();
        });

    std::ostringstream out;
    out << "Catalog report\n";
    out << "artists: " << artists_.size() << '\n';
    out << "tracks: " << tracks_.size() << '\n';
    out << "albums: " << albums_.size() << '\n';
    out << "playlists: " << playlists_.size() << '\n';
    out << "total duration: " << format_duration(total);
    return out.str();
}

} // namespace music
