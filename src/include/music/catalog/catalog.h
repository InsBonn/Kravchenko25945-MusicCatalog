#pragma once

#include <memory>
#include <string>
#include <vector>

#include "music/model/album.h"
#include "music/model/person.h"
#include "music/model/playlist.h"
#include "music/model/track.h"
#include "music/repo/repository.h"
#include "music/types.h"

namespace music {

/**
 * \brief Keeps all catalog data and answers the queries used by the program.
 *
 * The class holds four repositories. Copying is forbidden because the catalog
 * owns its data and must stay a single object.
 */
class Catalog {
public:
    Catalog() = default;

    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;

    Repository<Track>& tracks() { return tracks_; }
    Repository<Artist>& artists() { return artists_; }
    Repository<Album>& albums() { return albums_; }
    Repository<Playlist>& playlists() { return playlists_; }

    /// Creates an artist and stores it.
    std::shared_ptr<Artist> add_artist(const std::string& name, const std::string& country);

    /// Creates a track and stores it. The artist must already exist, otherwise NotFoundError.
    std::shared_ptr<Track> add_track(const std::string& title, Id artist_id, Duration duration,
                                     unsigned year, Genre genre = Genre::other);

    std::shared_ptr<Album> add_album(const std::string& title, Id artist_id, unsigned year);
    std::shared_ptr<Playlist> add_playlist(const std::string& title, Id owner_id);

    /// Adds a ready object, used by the loader.
    void add_entity(std::shared_ptr<Entity> entity);

    std::vector<std::shared_ptr<Track>> tracks_by_artist(Id artist_id) const;
    std::vector<std::shared_ptr<Track>> tracks_longer_than(Duration limit) const;
    std::vector<std::shared_ptr<Track>> tracks_sorted_by_title() const;
    std::size_t count_by_genre(Genre genre) const;
    std::string report() const;

private:
    Repository<Track> tracks_;
    Repository<Artist> artists_;
    Repository<Album> albums_;
    Repository<Playlist> playlists_;
};

} // namespace music
