#include "music/factory/catalog_loader.h"

#include <cstddef>
#include <exception>
#include <fstream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "music/errors.h"
#include "music/factory/entity_factory.h"
#include "music/model/playlist.h"
#include "music/model/track.h"

namespace music {

namespace {

std::vector<std::string> split_fields(const std::string& line)
{
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
        const std::size_t pos = line.find(';', start);
        if (pos == std::string::npos) {
            fields.push_back(line.substr(start));
            return fields;
        }
        fields.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
}

/// One saved playlist line: the playlist and the item copied into it.
struct PlaylistLink {
    Id playlist;
    PlaylistItem item;
};

/// Reads a non-negative number that fits the target type, bad text becomes a validation error.
template <typename T>
T read_number(const std::string& text, const std::string& what)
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
        throw ValidationError("bad number in " + what + " line: '" + text + "'");
    }
}

} // namespace

CatalogLoader::CatalogLoader(Catalog& catalog) : catalog_(catalog)
{
}

void CatalogLoader::load(const std::string& path)
{
    std::ifstream input(path);
    if (!input.is_open()) {
        throw CatalogError("cannot open file: " + path);
    }

    TrackFactory track_factory;
    ArtistFactory artist_factory;
    AlbumFactory album_factory;
    PlaylistFactory playlist_factory;

    std::string line;
    std::size_t number = 0;
    std::vector<std::pair<Id, Id>> album_links;
    std::vector<PlaylistLink> playlist_links;
    while (std::getline(input, line)) {
        ++number;
        // Windows files end lines with '\r\n', the extra byte would break the last field.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty() || line[0] == '#') {
            continue;
        }

        const std::vector<std::string> fields = split_fields(line);
        const std::string& type = fields[0];

        if (type == "albumtrack" || type == "item") {
            const std::size_t expected = type == "item" ? 5u : 3u;
            if (fields.size() != expected) {
                throw ValidationError("line " + std::to_string(number) + " has wrong field count");
            }
            const Id owner = read_number<Id>(fields[1], type);
            const Id track_id = read_number<Id>(fields[2], type);
            if (type == "albumtrack") {
                album_links.push_back({owner, track_id});
            } else {
                playlist_links.push_back(
                    {owner,
                     {track_id, fields[3], read_number<Duration>(fields[4], type)}});
            }
            continue;
        }

        std::shared_ptr<Entity> entity;
        if (type == track_factory.kind()) {
            entity = track_factory.make(fields);
        } else if (type == artist_factory.kind()) {
            entity = artist_factory.make(fields);
        } else if (type == album_factory.kind()) {
            entity = album_factory.make(fields);
        } else if (type == playlist_factory.kind()) {
            entity = playlist_factory.make(fields);
        } else {
            throw ValidationError("line " + std::to_string(number) + " has unknown type '" +
                                  type + "'");
        }

        // The factory does not see the play counter, so it is restored here.
        if (Track* track = dynamic_cast<Track*>(entity.get())) {
            track->plays_ = read_number<unsigned>(fields[7], "track");
        }

        if (entity->id() == invalid_id) {
            throw ValidationError("line " + std::to_string(number) + " has id 0");
        }

        catalog_.add_entity(entity);
    }

    for (const std::shared_ptr<Track>& track : catalog_.tracks().all()) {
        if (!catalog_.artists().find(track->artist_id())) {
            throw CatalogError("track " + std::to_string(track->id()) +
                               " points to a missing artist");
        }
    }
    for (const std::shared_ptr<Album>& album : catalog_.albums().all()) {
        if (!catalog_.artists().find(album->artist_id())) {
            throw CatalogError("album " + std::to_string(album->id()) +
                               " points to a missing artist");
        }
    }

    // Links are applied after the whole file is read, the owner may come later.
    for (const std::pair<Id, Id>& link : album_links) {
        const std::shared_ptr<Album> album = catalog_.albums().find(link.first);
        if (!album) {
            throw CatalogError("albumtrack points to a missing album " +
                               std::to_string(link.first));
        }
        const std::shared_ptr<Track> track = catalog_.tracks().find(link.second);
        if (!track) {
            throw CatalogError("albumtrack points to a missing track " +
                               std::to_string(link.second));
        }
        album->add_track(track);
    }
    for (const PlaylistLink& link : playlist_links) {
        const std::shared_ptr<Playlist> playlist = catalog_.playlists().find(link.playlist);
        if (!playlist) {
            throw CatalogError("item points to a missing playlist " +
                               std::to_string(link.playlist));
        }
        playlist->add_item(link.item.track_id, link.item.title, link.item.duration);
    }
}

void CatalogLoader::save(const std::string& path) const
{
    std::ofstream output(path);
    if (!output.is_open()) {
        throw CatalogError("cannot open file for writing: " + path);
    }

    for (const std::shared_ptr<Artist>& artist : catalog_.artists().all()) {
        output << "artist;" << artist->id() << ';' << artist->title() << ';'
               << artist->country() << '\n';
    }
    for (const std::shared_ptr<Track>& track : catalog_.tracks().all()) {
        output << "track;" << track->id() << ';' << track->title() << ';'
               << track->artist_id() << ';' << track->duration() << ';'
               << track->year() << ';' << to_string(track->genre()) << ';'
               << track->plays() << '\n';
    }
    for (const std::shared_ptr<Album>& album : catalog_.albums().all()) {
        output << "album;" << album->id() << ';' << album->title() << ';'
               << album->artist_id() << ';' << album->year() << '\n';
    }
    for (const std::shared_ptr<Playlist>& playlist : catalog_.playlists().all()) {
        output << "playlist;" << playlist->id() << ';' << playlist->title() << ';'
               << playlist->owner_id() << '\n';
    }

    for (const std::shared_ptr<Album>& album : catalog_.albums().all()) {
        for (const std::shared_ptr<Track>& track : album->tracks()) {
            output << "albumtrack;" << album->id() << ';' << track->id() << '\n';
        }
    }
    for (const std::shared_ptr<Playlist>& playlist : catalog_.playlists().all()) {
        for (const PlaylistItem& item : playlist->items()) {
            output << "item;" << playlist->id() << ';' << item.track_id << ';' << item.title
                   << ';' << item.duration << '\n';
        }
    }
}

} // namespace music
