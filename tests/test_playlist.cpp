#include <gtest/gtest.h>

#include <string>

#include "music/model/playlist.h"
#include "music/model/track.h"

class PlaylistItemsTest : public ::testing::Test {
protected:
    void add_both()
    {
        playlist.add_item(first);
        playlist.add_item(second);
    }

    music::Playlist playlist{"Morning", 7};
    music::Track first{"First", 1, 120, 2001};
    music::Track second{"Second", 1, 45, 2002};
};

// Checks the length sum of tracks and items.
TEST_F(PlaylistItemsTest, total_duration_is_sum_of_items)
{
    EXPECT_EQ(playlist.total_duration(), 0u);
    add_both();
    EXPECT_EQ(playlist.total_duration(), 165u);

    music::Playlist manual{"Manual", 8};
    manual.add_item(50, "Manual", 30);

    ASSERT_EQ(manual.size(), 1u);
    EXPECT_EQ(manual.items().front().track_id, 50u);
    EXPECT_EQ(manual.items().front().title, "Manual");
    EXPECT_EQ(manual.total_duration(), 30u);
}

// Skips a second track and item with the same id.
TEST_F(PlaylistItemsTest, DuplicateTrackIdIsIgnored)
{
    playlist.add_item(first);
    playlist.add_item(first);

    EXPECT_EQ(playlist.size(), 1u);
    EXPECT_EQ(playlist.total_duration(), 120u);

    playlist.add_item(first.id(), "Copy", 999);
    ASSERT_EQ(playlist.size(), 1u);
    EXPECT_EQ(playlist.items().front().title, "First");

    first.set_title("Renamed");
    ASSERT_EQ(playlist.size(), 1u);
    EXPECT_EQ(playlist.items().front().title, "First");
    EXPECT_EQ(playlist.items().front().duration, 120u);
}

// Checks remove and the second call.
TEST_F(PlaylistItemsTest, RemoveItem)
{
    add_both();

    EXPECT_TRUE(playlist.remove_item(first.id()));
    EXPECT_FALSE(playlist.remove_item(first.id()));
    ASSERT_EQ(playlist.size(), 1u);
    EXPECT_EQ(playlist.items().front().title, "Second");
    EXPECT_EQ(playlist.total_duration(), 45u);
}

// Checks the title and the time 2:45.
TEST_F(PlaylistItemsTest, DescribeShowsSummary)
{
    add_both();
    const std::string text = playlist.describe();

    EXPECT_NE(text.find("Morning"), std::string::npos);
    EXPECT_NE(text.find("2:45"), std::string::npos);
}

// Checks kind for a playlist.
TEST_F(PlaylistItemsTest, KindIsPlaylist) { EXPECT_EQ("playlist", playlist.kind()); }
