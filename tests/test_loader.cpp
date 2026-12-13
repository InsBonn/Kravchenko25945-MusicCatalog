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

// Checks save and load of all fields.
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

// Checks the error for a bad path.
TEST_F(LoaderTest, MissingFileThrows)
{
    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    EXPECT_THROW(loader.load(path_ + ".absent"), music::CatalogError);
}

// Rejects a bad track id on load.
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

// Rejects the unknown type 'gadget'.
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

// Skips comments and empty lines.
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

// Deletes '\r' from Windows lines.
TEST_F(LoaderTest, CrLfEndingsAreAccepted)
{
    {
        std::ofstream output(path_);
        // Keeps '\r' out of fields.
        output << "artist;7;Queen;UK\r\n";
    }

    music::Catalog catalog;
    music::CatalogLoader loader(catalog);
    loader.load(path_);

    ASSERT_EQ(1u, catalog.artists().size());
    EXPECT_EQ("Queen", catalog.artists().find(7)->title());
}

// Checks the links after save.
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

// Rejects the item line with two fields.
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

// Rejects a bad play counter.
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

// Checks the error for a bad folder.
TEST_F(LoaderTest, SaveToBadPathIsRejected)
{
    music::Catalog catalog;
    catalog.add_artist("Queen", "UK");
    music::CatalogLoader loader(catalog);

    const std::string bad_path =
        (std::filesystem::path(path_).parent_path() / "no_such_dir" / "saved.txt").string();
    EXPECT_THROW(loader.save(bad_path), music::CatalogError);
}

// Checks the 32-bit Id overflow.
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

// Rejects the zero artist id.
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

// Rejects the item line with an extra field.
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

// Rejects a track or album with a bad artist.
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

// Rejects a playlist item with no playlist.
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

// Rejects an albumtrack line with no album.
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

// Rejects an albumtrack line with no track.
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

// Checks the field count in each factory.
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

// Rejects bad values abc and 1x.
TEST(FactoryTest, BadNumberIsRejected)
{
    music::TrackFactory track_factory;
    EXPECT_THROW(track_factory.make({"track", "1", "Song", "1", "abc", "2000", "rock", "0"}),
                 music::ValidationError);

    music::ArtistFactory artist_factory;
    EXPECT_THROW(artist_factory.make({"artist", "1x", "Name", "UK"}), music::ValidationError);
}

// Rejects bad number text.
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
