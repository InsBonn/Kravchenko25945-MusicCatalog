#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

#include "music/catalog/catalog.h"
#include "music/errors.h"
#include "music/model/album.h"
#include "music/model/person.h"
#include "music/model/playlist.h"
#include "music/model/track.h"
#include "music/types.h"

namespace {

std::vector<std::string> track_titles(const std::vector<std::shared_ptr<music::Track>>& tracks)
{
    std::vector<std::string> titles;
    for (const std::shared_ptr<music::Track>& track : tracks) {
        titles.push_back(track->title());
    }
    return titles;
}

class FakeEntity : public music::Entity {
public:
    explicit FakeEntity(const std::string& name) : music::Entity(name) {}
    std::string kind() const override { return "fake"; }
    std::string describe() const override { return "fake " + title(); }
};

} // namespace

class CatalogTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        first_ = catalog_.add_artist("First", "UK");
        second_ = catalog_.add_artist("Second", "Sweden");
    }

    music::Catalog catalog_;
    std::shared_ptr<music::Artist> first_;
    std::shared_ptr<music::Artist> second_;
};

// add_track stores the track with artist, genre and a report
TEST_F(CatalogTest, AddTrackStoresObject)
{
    const std::shared_ptr<music::Track> track =
        catalog_.add_track("Song", first_->id(), 200, 2001, music::Genre::rock);
    ASSERT_NE(nullptr, track);
    EXPECT_EQ(1u, catalog_.tracks().size());
    ASSERT_NE(nullptr, catalog_.tracks().find(track->id()));
    EXPECT_EQ(first_->id(), track->artist_id());
    EXPECT_EQ(music::Genre::rock, track->genre());

    EXPECT_FALSE(catalog_.report().empty());
}

// unknown artist ids and a foreign entity are rejected
TEST_F(CatalogTest, AddRejectsUnknownThings)
{
    EXPECT_THROW(catalog_.add_track("Song", music::invalid_id, 200, 2001),
                 music::NotFoundError);
    EXPECT_THROW(catalog_.add_album("Album", music::invalid_id, 2001), music::NotFoundError);
    EXPECT_TRUE(catalog_.tracks().empty());
    EXPECT_TRUE(catalog_.albums().empty());

    EXPECT_THROW(catalog_.add_entity(std::make_shared<FakeEntity>("ghost")),
                 music::CatalogError);
}

// artist lookup keeps order, longer_than 150 returns two tracks
TEST_F(CatalogTest, tracks_by_artist_and_length)
{
    const std::shared_ptr<music::Track> one = catalog_.add_track("One", first_->id(), 100, 2000);
    const std::shared_ptr<music::Track> two = catalog_.add_track("Two", first_->id(), 110, 2001);
    catalog_.add_track("Three", second_->id(), 120, 2002);

    const std::vector<std::shared_ptr<music::Track>> found =
        catalog_.tracks_by_artist(first_->id());
    ASSERT_EQ(2u, found.size());
    EXPECT_EQ(one->id(), found[0]->id());
    EXPECT_EQ(two->id(), found[1]->id());

    EXPECT_EQ(1u, catalog_.tracks_by_artist(second_->id()).size());
    EXPECT_TRUE(catalog_.tracks_by_artist(999).empty());

    catalog_.add_track("Short", first_->id(), 90, 2000);
    const std::shared_ptr<music::Track> long_one =
        catalog_.add_track("Long", first_->id(), 300, 2000);
    const std::shared_ptr<music::Track> middle =
        catalog_.add_track("Middle", first_->id(), 200, 2000);

    const std::vector<std::shared_ptr<music::Track>> longer =
        catalog_.tracks_longer_than(150);
    ASSERT_EQ(2u, longer.size());
    EXPECT_EQ(long_one->id(), longer[0]->id());
    EXPECT_EQ(middle->id(), longer[1]->id());

    EXPECT_TRUE(catalog_.tracks_longer_than(1000).empty());
}

// titles sort Alpha, Mid, Zoo and genre counts are 2, 1, 0
TEST_F(CatalogTest, sorted_titles_and_genre_counts)
{
    catalog_.add_track("Zoo", first_->id(), 100, 2000);
    catalog_.add_track("Alpha", first_->id(), 100, 2000);
    catalog_.add_track("Mid", first_->id(), 100, 2000);

    const std::vector<std::string> titles = track_titles(catalog_.tracks_sorted_by_title());
    ASSERT_EQ(3u, titles.size());
    EXPECT_EQ("Alpha", titles[0]);
    EXPECT_EQ("Mid", titles[1]);
    EXPECT_EQ("Zoo", titles[2]);

    catalog_.add_track("A", first_->id(), 100, 2000, music::Genre::rock);
    catalog_.add_track("B", first_->id(), 100, 2000, music::Genre::rock);
    catalog_.add_track("C", second_->id(), 100, 2000, music::Genre::jazz);

    EXPECT_EQ(2u, catalog_.count_by_genre(music::Genre::rock));
    EXPECT_EQ(1u, catalog_.count_by_genre(music::Genre::jazz));
    EXPECT_EQ(0u, catalog_.count_by_genre(music::Genre::pop));
}

// playlist duration is the sum 120 + 80 = 200
TEST_F(CatalogTest, PlaylistDuration)
{
    const std::shared_ptr<music::Track> first_track =
        catalog_.add_track("One", first_->id(), 120, 2000);
    const std::shared_ptr<music::Track> second_track =
        catalog_.add_track("Two", first_->id(), 80, 2000);
    const std::shared_ptr<music::Playlist> playlist =
        catalog_.add_playlist("Mix", first_->id());
    playlist->add_item(*first_track);
    playlist->add_item(*second_track);

    EXPECT_EQ(200u, playlist->total_duration());
}

// add_entity routes ids 900001..900004 to the four stores
TEST_F(CatalogTest, AddEntityDispatchesByType)
{
    catalog_.add_entity(std::make_shared<music::Artist>(900001, "Loaded artist", "Poland"));
    catalog_.add_entity(
        std::make_shared<music::Track>(900002, "Loaded track", first_->id(), 150, 2000));
    catalog_.add_entity(
        std::make_shared<music::Album>(900003, "Loaded album", first_->id(), 2000));
    catalog_.add_entity(std::make_shared<music::Playlist>(900004, "Loaded playlist", first_->id()));

    EXPECT_EQ(3u, catalog_.artists().size());
    EXPECT_EQ(1u, catalog_.tracks().size());
    EXPECT_EQ(1u, catalog_.albums().size());
    EXPECT_EQ(1u, catalog_.playlists().size());
    EXPECT_NE(nullptr, catalog_.artists().find(900001));
    EXPECT_NE(nullptr, catalog_.tracks().find(900002));
    EXPECT_NE(nullptr, catalog_.albums().find(900003));
    EXPECT_NE(nullptr, catalog_.playlists().find(900004));
}
