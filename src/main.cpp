#include <iostream>
#include <string>

#include "music/catalog/catalog.h"
#include "music/errors.h"
#include "music/factory/catalog_loader.h"
#include "music/model/album.h"
#include "music/model/playlist.h"
#include "music/model/track.h"
#include "music/types.h"

namespace {

void fill_demo(music::Catalog& catalog)
{
    std::shared_ptr<music::Artist> floyd = catalog.add_artist("Pink Floyd", "UK");
    std::shared_ptr<music::Artist> davis = catalog.add_artist("Miles Davis", "USA");

    std::shared_ptr<music::Track> time =
        catalog.add_track("Time", floyd->id(), 413, 1973, music::Genre::rock);
    std::shared_ptr<music::Track> money =
        catalog.add_track("Money", floyd->id(), 382, 1973, music::Genre::rock);
    catalog.add_track("So What", davis->id(), 545, 1959, music::Genre::jazz);

    std::shared_ptr<music::Album> album =
        catalog.add_album("The Dark Side of the Moon", floyd->id(), 1973);
    album->add_track(time);

    std::shared_ptr<music::Playlist> evening =
        catalog.add_playlist("Evening mix", floyd->id());
    evening->add_item(*time);
    evening->add_item(*money);
}

void print_playlist(music::Catalog& catalog)
{
    if (catalog.playlists().empty()) {
        return;
    }
    const std::shared_ptr<music::Playlist>& playlist = catalog.playlists().all().front();
    std::cout << "\nPlaylist: " << playlist->title() << '\n';
    std::cout << "  duration: " << music::format_duration(playlist->total_duration()) << '\n';
    for (const music::PlaylistItem& item : playlist->items()) {
        std::cout << "  - " << item.title << " (" << music::format_duration(item.duration)
                  << ")\n";
    }
}

} // namespace

int main(int argc, char* argv[])
{
    music::Catalog catalog;
    music::CatalogLoader loader(catalog);

    // A path argument loads a saved file, otherwise the program fills a small demo catalog.
    if (argc > 1) {
        try {
            loader.load(argv[1]);
        } catch (const music::CatalogError& error) {
            // A broken file ends the run, a half loaded catalog is not printed.
            std::cerr << "cannot load catalog: " << error.what() << '\n';
            return 1;
        }
    } else {
        fill_demo(catalog);
    }

    std::cout << catalog.report() << '\n';
    std::cout << "\nTracks sorted by title:\n";
    for (const std::shared_ptr<music::Track>& track : catalog.tracks_sorted_by_title()) {
        std::cout << "  " << *track << '\n';
    }

    std::cout << "\nrock tracks: " << catalog.count_by_genre(music::Genre::rock) << '\n';
    std::cout << "longer than five minutes: " << catalog.tracks_longer_than(300).size() << '\n';

    if (!catalog.artists().empty()) {
        const music::Id first = catalog.artists().all().front()->id();
        std::cout << "tracks of the first artist: " << catalog.tracks_by_artist(first).size()
                  << '\n';
    }

    std::cout << "objects created: " << music::Entity::created() << '\n';

    print_playlist(catalog);

    // A second path writes the catalog back, the input file stays untouched.
    if (argc > 2) {
        try {
            loader.save(argv[2]);
            std::cout << "\nsaved to " << argv[2] << '\n';
        } catch (const music::CatalogError& error) {
            std::cerr << "cannot save catalog: " << error.what() << '\n';
            return 1;
        }
    }

    return 0;
}
