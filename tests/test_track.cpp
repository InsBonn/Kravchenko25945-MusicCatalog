#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "music/errors.h"
#include "music/model/track.h"

// kind is track and invalid ids fail in both constructors
TEST(TrackTests, Basics)
{
    music::Track track("Song", 1, 100, 2000);
    EXPECT_EQ("track", track.kind());

    EXPECT_THROW(music::Track("Song", music::invalid_id, 100, 2000), music::ValidationError);
    EXPECT_THROW(music::Track(77, "Loaded song", music::invalid_id, 100, 2000),
                 music::ValidationError);
}

// 0 and 86401 lie outside 1..86400, so both throw
TEST(TrackTests, BadDuration)
{
    EXPECT_THROW(music::Track("Zero", 1, 0, 2000), music::ValidationError);
    EXPECT_THROW(music::Track("Too long", 1, 86401, 2000), music::ValidationError);
}

// 1899 and 2101 are one step outside 1900..2100
TEST(TrackTests, BadYear)
{
    EXPECT_THROW(music::Track("Old", 1, 100, 1899), music::ValidationError);
    EXPECT_THROW(music::Track("Future", 1, 100, 2101), music::ValidationError);
}

// a failed setter keeps the old value, a valid call replaces it
TEST(TrackTests, SettersValidateAndKeepOldValues)
{
    music::Track track("Song", 1, 100, 2000);

    EXPECT_THROW(track.set_duration(0), music::ValidationError);
    EXPECT_EQ(track.duration(), 100u);

    EXPECT_THROW(track.set_year(2101), music::ValidationError);
    EXPECT_EQ(track.year(), 2000u);

    track.set_duration(200);
    track.set_year(1995);
    EXPECT_EQ(track.duration(), 200u);
    EXPECT_EQ(track.year(), 1995u);
}

// Copies all fields, including the play counter.
TEST(TrackTests, CopyKeepsFields)
{
    music::Track original("Song", 1, 245, 1999, music::Genre::jazz);
    music::mark_played(original);

    music::Track copy(original);
    EXPECT_EQ(copy.title(), "Song");
    EXPECT_EQ(copy.duration(), 245u);
    EXPECT_EQ(copy.year(), 1999u);
    EXPECT_EQ(copy.genre(), music::Genre::jazz);
    EXPECT_EQ(copy.plays(), 1u);

    music::Track assigned("Other", 2, 100, 2001);
    assigned = original;
    EXPECT_EQ(assigned.title(), "Song");
    EXPECT_EQ(assigned.duration(), 245u);
    EXPECT_EQ(assigned.year(), 1999u);
    EXPECT_EQ(assigned.genre(), music::Genre::jazz);
    EXPECT_EQ(assigned.plays(), 1u);

    original = original;
    EXPECT_EQ(original.title(), "Song");
    EXPECT_EQ(original.duration(), 245u);
    EXPECT_EQ(original.year(), 1999u);
    EXPECT_EQ(original.genre(), music::Genre::jazz);
    EXPECT_EQ(original.plays(), 1u);
}

// Moves all fields and keeps the source play counter.
TEST(TrackTests, MoveKeepsFields)
{
    music::Track original("Song", 1, 245, 1999);
    music::mark_played(original);

    music::Track moved(std::move(original));
    EXPECT_EQ(moved.title(), "Song");
    EXPECT_EQ(moved.duration(), 245u);
    EXPECT_EQ(moved.year(), 1999u);
    EXPECT_EQ(moved.plays(), 1u);
    EXPECT_EQ(original.plays(), 1u);

    music::Track target("Target", 2, 100, 2000);
    target = std::move(moved);
    EXPECT_EQ(target.title(), "Song");
    EXPECT_EQ(target.duration(), 245u);
    EXPECT_EQ(target.year(), 1999u);
    EXPECT_EQ(target.plays(), 1u);
}

// Moves all fields into another track.
TEST(TrackTests, MoveAssignKeepsFields)
{
    music::Track source("Song", 1, 245, 1999, music::Genre::jazz);
    music::mark_played(source);
    music::Track target("Target", 2, 100, 2000);

    target = std::move(source);
    EXPECT_EQ(target.title(), "Song");
    EXPECT_EQ(target.duration(), 245u);
    EXPECT_EQ(target.year(), 1999u);
    EXPECT_EQ(target.genre(), music::Genre::jazz);
    EXPECT_EQ(target.plays(), 1u);
}

// two mark_played calls give 2 plays and a copy keeps them
TEST(TrackTests, MarkPlayedIncrementsCounter)
{
    music::Track track("Song", 1, 100, 2000);
    EXPECT_EQ(track.plays(), 0u);

    music::mark_played(track);
    music::mark_played(track);
    EXPECT_EQ(track.plays(), 2u);

    music::Track copy(track);
    EXPECT_EQ(copy.plays(), 2u);
}

// describe holds title, 245 s as 4:05, year 1999 and jazz
TEST(TrackTests, DescribeShowsMainFields)
{
    music::Track track("Long song", 1, 245, 1999, music::Genre::jazz);
    const std::string text = track.describe();

    EXPECT_NE(text.find("Long song"), std::string::npos);
    EXPECT_NE(text.find("4:05"), std::string::npos);
    EXPECT_NE(text.find("1999"), std::string::npos);
    EXPECT_NE(text.find("jazz"), std::string::npos);
}

// an unknown genre name falls back to other, case does not matter
TEST(TrackTests, genre_names_fall_back)
{
    EXPECT_EQ(music::Genre::other, music::genre_from_string("polka"));
    EXPECT_TRUE(music::genre_from_string("JAZZ") == music::Genre::jazz);
}
