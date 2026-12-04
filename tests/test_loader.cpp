#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

#include "music/catalog/catalog.h"
#include "music/errors.h"
#include "music/factory/catalog_loader.h"
#include "music/factory/entity_factory.h"
#include "music/model/track.h"
#include "music/types.h"

class LoaderTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        const std::chrono::steady_clock::rep stamp =
            std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = (std::filesystem::temp_directory_path()
                 / ("music_catalog_" + std::to_string(stamp) + ".txt"))
                    .string();
    }

    void TearDown() override
    {
        std::error_code error;
        std::filesystem::remove(path_, error);
    }

    std::string path_;
};

// save and load keep sizes, fields, genre and 3 plays
TEST_F(LoaderTest, SaveAndLoadRoundTrip)
{
    music::Catalog source;
    const std::shared_ptr<music::Artist> beatles =
        source.add_artist("The Beatles", "UK");
    const std::shared_ptr<music::Artist> abba = source.add_artist("ABBA", "Sweden");
    source.add_track("Help", beatles->id(), 140, 1965, music::Genre::rock);
    const std::shared_ptr<music::Track> money =
        source.add_track("Money", abba->id(), 200, 1976, music::Genre::pop);
    const std::shared_ptr<music::Track> song =
        source.add_track("Song", beatles->id(), 180, 1999, music::Genre::jazz);
    source.add_album("Help", beatles->id(), 1965);
    source.add_album("Record", beatles->id(), 1999);
    source.add_playlist("Mix", beatles->id());
    music::mark_played(*money);
    music::mark_played(*money);
    music::mark_played(*money);

    music::CatalogLoader writer(source);
    writer.save(path_);

    music::Catalog loaded;
    music::CatalogLoader reader(loaded);
    reader.load(path_);

    EXPECT_EQ(source.artists().size(), loaded.artists().size());
    EXPECT_EQ(source.tracks().size(), loaded.tracks().size());
    EXPECT_EQ(source.albums().size(), loaded.albums().size());
    EXPECT_EQ(source.playlists().size(), loaded.playlists().size());

    ASSERT_NE(nullptr, loaded.artists().find(beatles->id()));
    const std::shared_ptr<music::Track> copy = loaded.tracks().find(song->id());
    ASSERT_NE(nullptr, copy);
    EXPECT_EQ("Song", copy->title());
    EXPECT_EQ(beatles->id(), copy->artist_id());
    EXPECT_EQ(180u, copy->duration());
    EXPECT_EQ(1999u, copy->year());
    EXPECT_EQ(music::Genre::jazz, copy->genre());

    const std::shared_ptr<music::Track> loaded_money =
        loaded.tracks().find(money->id());
    ASSERT_NE(nullptr, loaded_money);
    EXPECT_EQ(3u, loaded_money->plays());
}

// loading a path that does not exist throws CatalogError
TEST_F(LoaderTest, MissingFileThrows)
{
    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_ + ".absent"), music::CatalogError);
}

// a track id that is not a number is rejected while loading
TEST_F(LoaderTest, BadLineThrows)
{
    {
        std::ofstream output(path_);
        output << "artist;1;Someone;Nowhere\n";
        output << "track;not-a-number;Title;1;100;2000;rock;0\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// the unknown record type gadget is rejected
TEST_F(LoaderTest, UnknownTypeThrows)
{
    {
        std::ofstream output(path_);
        output << "gadget;1;Thing\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// # comments and blank lines are skipped, artist 7 is kept
TEST_F(LoaderTest, CommentsAndEmptyLinesAreSkipped)
{
    {
        std::ofstream output(path_);
        output << "# catalog saved by hand\n";
        output << "\n";
        output << "artist;7;Queen;UK\n";
        output << "# the end\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    loader.load(path_);

    ASSERT_EQ(1u, catalog.artists().size());
    const std::shared_ptr<music::Artist> artist = catalog.artists().find(7);
    ASSERT_NE(nullptr, artist);
    EXPECT_EQ("Queen", artist->title());
}

// the \r of a Windows line ending never enters a field
TEST_F(LoaderTest, CrLfEndingsAreAccepted)
{
    {
        std::ofstream output(path_);
        // Windows editors leave \r behind, it must not end up in a field.
        output << "artist;7;Queen;UK\r\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    loader.load(path_);

    ASSERT_EQ(1u, catalog.artists().size());
    EXPECT_EQ("Queen", catalog.artists().find(7)->title());
}

// album tracks and playlist items keep their links after save
TEST_F(LoaderTest, PlaylistItemsAndAlbumTracksSurviveSave)
{
    music::Catalog source;
    const std::shared_ptr<music::Artist> artist = source.add_artist("Artist", "Russia");
    const std::shared_ptr<music::Track> first =
        source.add_track("First", artist->id(), 200, 2001, music::Genre::pop);
    const std::shared_ptr<music::Track> second =
        source.add_track("Second", artist->id(), 100, 2002, music::Genre::rock);

    const std::shared_ptr<music::Album> album = source.add_album("Record", artist->id(), 2002);
    album->add_track(first);
    album->add_track(second);

    const std::shared_ptr<music::Playlist> playlist = source.add_playlist("Mine", artist->id());
    playlist->add_item(*first);

    music::CatalogLoader writer(source);
    writer.save(path_);

    music::Catalog loaded;
    music::CatalogLoader reader(loaded);
    reader.load(path_);

    ASSERT_EQ(1u, loaded.albums().size());
    EXPECT_EQ(2u, loaded.albums().all().front()->size());

    ASSERT_EQ(1u, loaded.playlists().size());
    const std::shared_ptr<music::Playlist> loaded_playlist =
        loaded.playlists().all().front();
    ASSERT_EQ(1u, loaded_playlist->size());
    EXPECT_EQ(first->id(), loaded_playlist->items().front().track_id);
    EXPECT_EQ(200u, loaded_playlist->total_duration());
}

// an item line with only the fields 9, 3 is rejected
TEST_F(LoaderTest, ShortLinkLineIsRejected)
{
    {
        std::ofstream output(path_);
        output << "playlist;9;Mine;1\n";
        output << "item;9;3\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// "many" and "12x" both fail the play counter parse
TEST_F(LoaderTest, play_counter_must_be_a_number)
{
    {
        std::ofstream output(path_);
        output << "artist;1;Queen;UK\n";
        output << "track;2;Song;1;100;2000;rock;many\n";
    }
    {
        music::Catalog catalog;
        music::CatalogLoader loader(catalog);
        EXPECT_THROW(loader.load(path_), music::CatalogError);
    }

    {
        std::ofstream output(path_);
        output << "artist;1;Queen;UK\n";
        output << "track;2;Song;1;100;2000;rock;12x\n";
    }
    {
        music::Catalog catalog;
        music::CatalogLoader loader(catalog);
        EXPECT_THROW(loader.load(path_), music::CatalogError);
    }
}

// saving into a directory that does not exist throws
TEST_F(LoaderTest, SaveToBadPathIsRejected)
{
    music::Catalog catalog;
    catalog.add_artist("Queen", "UK");
    music::CatalogLoader loader(catalog);

    const std::string bad_path =
        (std::filesystem::path(path_).parent_path() / "no_such_dir" / "saved.txt").string();
    EXPECT_THROW(loader.save(bad_path), music::CatalogError);
}

// 4294967296 is 2^32 and overflows a 32 bit Id
TEST_F(LoaderTest, OverflowingIdIsRejected)
{
    {
        std::ofstream output(path_);
        output << "artist;1;Queen;UK\n";
        output << "track;4294967296;Zero;1;100;2000;rock;0\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// id 0 is invalid_id, so the artist line is refused
TEST_F(LoaderTest, ZeroIdIsRejected)
{
    {
        std::ofstream output(path_);
        output << "artist;0;Queen;UK\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// an item line with one field too many is rejected
TEST_F(LoaderTest, ExtraFieldInItemIsRejected)
{
    {
        std::ofstream output(path_);
        output << "playlist;1;Mine;1\n";
        output << "item;1;2;Part;2;100\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// a track or album pointing at artist 999 is rejected
TEST_F(LoaderTest, dangling_artist_references)
{
    {
        std::ofstream output(path_);
        output << "track;2;Song;999;100;2000;rock;0\n";
    }
    {
        music::Catalog catalog;
        music::CatalogLoader loader(catalog);
        EXPECT_THROW(loader.load(path_), music::CatalogError);
    }

    {
        std::ofstream output(path_);
        output << "album;1;Bad;999;2000\n";
    }
    {
        music::Catalog catalog;
        music::CatalogLoader loader(catalog);
        EXPECT_THROW(loader.load(path_), music::CatalogError);
    }
}

// a playlist item whose playlist 99 is missing is rejected
TEST_F(LoaderTest, DanglingPlaylistLinkIsRejected)
{
    {
        std::ofstream output(path_);
        output << "item;99;2;Ghost;100\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// an albumtrack line for album 99 with no album is rejected
TEST_F(LoaderTest, MissingAlbumInLinkIsRejected)
{
    {
        std::ofstream output(path_);
        output << "playlist;1;Mine;1\n";
        output << "albumtrack;99;2\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// an albumtrack line pointing at missing track 77 is rejected
TEST_F(LoaderTest, MissingTrackInLinkIsRejected)
{
    {
        std::ofstream output(path_);
        output << "artist;1;Queen;UK\n";
        output << "album;2;Record;1;2000\n";
        output << "albumtrack;2;77\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_), music::CatalogError);
}

// every factory checks the field count of its own record
TEST(FactoryTest, FieldCountIsChecked)
{
    music::TrackFactory track_factory;
    EXPECT_EQ("track", track_factory.kind());
    EXPECT_THROW(track_factory.make({"track", "1", "Song"}), music::ValidationError);

    music::ArtistFactory artist_factory;
    EXPECT_EQ("artist", artist_factory.kind());
    EXPECT_THROW(artist_factory.make({"artist", "1", "Name"}), music::ValidationError);

    music::AlbumFactory album_factory;
    EXPECT_EQ("album", album_factory.kind());
    EXPECT_THROW(album_factory.make({"album", "1", "Name", "2"}), music::ValidationError);

    music::PlaylistFactory playlist_factory;
    EXPECT_EQ("playlist", playlist_factory.kind());
    EXPECT_THROW(playlist_factory.make({"playlist", "1", "Name"}), music::ValidationError);
}

// abc and 1x are not numbers, so both are rejected
TEST(FactoryTest, BadNumberIsRejected)
{
    music::TrackFactory track_factory;
    EXPECT_THROW(track_factory.make({"track", "1", "Song", "1", "abc", "2000", "rock", "0"}),
                 music::ValidationError);

    music::ArtistFactory artist_factory;
    EXPECT_THROW(artist_factory.make({"artist", "1x", "Name", "UK"}), music::ValidationError);
}

// 12x, 19x5 and -5 are only partly numeric and fail
TEST(FactoryTest, PartialNumberIsRejected)
{
    music::TrackFactory track_factory;
    EXPECT_THROW(track_factory.make({"track", "1", "Song", "1", "12x", "2000", "rock", "0"}),
                 music::ValidationError);
    EXPECT_THROW(track_factory.make({"track", "1", "Song", "1", "100", "19x5", "rock", "0"}),
                 music::ValidationError);
    EXPECT_THROW(track_factory.make({"track", "1", "Song", "1", "100", "-5", "rock", "0"}),
                 music::ValidationError);
}
