#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "music/errors.h"
#include "music/model/album.h"
#include "music/model/track.h"

// Checks the total length and the duplicate skip.
TEST(AlbumTests, total_duration_is_sum_of_tracks)
{
    music::Album album("Collection", 1, 2005);
    EXPECT_EQ(album.total_duration(), 0u);

    album.add_track(std::make_shared<music::Track>("One", 1, 245, 2001));
    album.add_track(std::make_shared<music::Track>("Two", 1, 100, 2002));

    EXPECT_EQ(album.size(), 2u);
    EXPECT_EQ(album.total_duration(), 345u);

    music::Album dup("Collection", 1, 2005);
    std::shared_ptr<music::Track> one =
        std::make_shared<music::Track>("One", 1, 100, 2001);
    std::shared_ptr<music::Track> two =
        std::make_shared<music::Track>("Two", 1, 50, 2002);
    dup.add_track(one);
    dup.add_track(two);
    dup.add_track(one);

    ASSERT_EQ(dup.size(), 2u);
    EXPECT_EQ(dup.total_duration(), 150u);
}

// Skips the second track with the same id.
TEST(AlbumTests, DuplicateTrackIdIsIgnored)
{
    music::Album album("Collection", 1, 2005);
    std::shared_ptr<music::Track> first =
        std::make_shared<music::Track>(10, "First", 1, 200, 2001);
    std::shared_ptr<music::Track> second =
        std::make_shared<music::Track>(10, "Second", 1, 300, 2002);

    album.add_track(first);
    album.add_track(second);

    EXPECT_EQ(album.size(), 1u);
    EXPECT_EQ(album.tracks().front()->title(), "First");
    EXPECT_EQ(album.total_duration(), 200u);
}

// Rejects the null pointer.
TEST(AlbumTests, null_track_is_rejected)
{
    music::Album album("Collection", 1, 2005);
    EXPECT_THROW(album.add_track(nullptr), music::ValidationError);
    EXPECT_EQ(album.size(), 0u);
}

// Checks bad years and a bad artist.
TEST(AlbumTests, ConstructionChecks)
{
    EXPECT_THROW(music::Album("Bad year", 1, 1899), music::ValidationError);
    EXPECT_THROW(music::Album("Bad year", 1, 2101), music::ValidationError);
    EXPECT_THROW(music::Album("No artist", music::invalid_id, 2000), music::ValidationError);

    // Checks the same rules for the loader.
    EXPECT_THROW(music::Album(9, "No artist", music::invalid_id, 2000), music::ValidationError);
}

// Checks describe and the track count.
TEST(AlbumTests, KindAndDescribe)
{
    music::Album album("Collection", 1, 2005);
    EXPECT_EQ("album", album.kind());

    const std::string empty_text = album.describe();
    EXPECT_NE(std::string::npos, empty_text.find("Collection"));

    album.add_track(std::make_shared<music::Track>("One", 1, 100, 2001));
    const std::string one_text = album.describe();
    EXPECT_NE(std::string::npos, one_text.find("1:40"));
    EXPECT_EQ(one_text.find(" tracks,"), std::string::npos);

    album.add_track(std::make_shared<music::Track>("Two", 1, 60, 2002));
    EXPECT_NE(std::string::npos, album.describe().find(" tracks,"));
}
