#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <vector>

#include "music/errors.h"
#include "music/model/person.h"
#include "music/model/playlist.h"
#include "music/model/track.h"
#include "music/repo/repository.h"
#include "music/types.h"

namespace {

std::shared_ptr<music::Artist> make_artist(music::Id id, const std::string& name,
                                           const std::string& country)
{
    return std::make_shared<music::Artist>(id, name, country);
}

} // namespace

// add stores artists and find returns them by id
TEST(RepositoryTests, AddAndFind)
{
    music::Repository<music::Artist> repo;
    repo.add(make_artist(1, "Queen", "UK"));
    repo.add(make_artist(2, "ABBA", "Sweden"));

    const std::shared_ptr<music::Artist> found = repo.find(2);
    ASSERT_NE(nullptr, found);
    EXPECT_EQ("ABBA", found->title());
    EXPECT_EQ("Sweden", found->country());
    EXPECT_EQ(2u, repo.size());
}

// null pointers and a duplicated id 5 are rejected
TEST(RepositoryTests, AddRejectsNullAndDuplicates)
{
    music::Repository<music::Track> tracks;
    EXPECT_THROW(tracks.add(nullptr), music::ValidationError);
    EXPECT_TRUE(tracks.empty());

    music::Repository<music::Artist> repo;
    repo.add(make_artist(5, "First", "UK"));

    EXPECT_THROW(repo.add(make_artist(5, "Second", "UK")), music::CatalogError);
    EXPECT_EQ(1u, repo.size());
    EXPECT_EQ("First", repo.find(5)->title());
}

// find of 42 and 7 returns nothing, the size starts at zero
TEST(RepositoryTests, find_missing_and_size)
{
    music::Repository<music::Artist> repo;
    EXPECT_EQ(nullptr, repo.find(42));
    EXPECT_TRUE(repo.find(7) == nullptr);

    EXPECT_TRUE(repo.empty());
    EXPECT_EQ(0u, repo.size());

    repo.add(make_artist(1, "One", "UK"));
    EXPECT_FALSE(repo.empty());
    EXPECT_EQ(1u, repo.size());
}

// find_all keeps the UK artists and the playlists owned by 1
TEST(RepositoryTests, FindAllWithLambda)
{
    music::Repository<music::Artist> repo;
    repo.add(make_artist(1, "One", "UK"));
    repo.add(make_artist(2, "Two", "Sweden"));
    repo.add(make_artist(3, "Three", "UK"));

    const std::vector<std::shared_ptr<music::Artist>> uk = repo.find_all(
        [](const std::shared_ptr<music::Artist>& artist) {
            return artist->country() == "UK";
        });
    ASSERT_EQ(2u, uk.size());
    EXPECT_EQ(1u, uk[0]->id());
    EXPECT_EQ(3u, uk[1]->id());

    music::Repository<music::Playlist> playlists;
    playlists.add(std::make_shared<music::Playlist>("Mine", 1));
    playlists.add(std::make_shared<music::Playlist>("Other", 2));

    const std::vector<std::shared_ptr<music::Playlist>> found = playlists.find_all(
        [](const std::shared_ptr<music::Playlist>& item) {
            return item->owner_id() == 1;
        });
    EXPECT_EQ(1u, found.size());
}

// sorted orders Adams, Brown, Clark using the given lambda
TEST(RepositoryTests, SortedWithLambda)
{
    music::Repository<music::Artist> repo;
    repo.add(make_artist(1, "Clark", "UK"));
    repo.add(make_artist(2, "Adams", "UK"));
    repo.add(make_artist(3, "Brown", "UK"));

    const std::vector<std::shared_ptr<music::Artist>> ordered = repo.sorted(
        [](const std::shared_ptr<music::Artist>& lhs,
           const std::shared_ptr<music::Artist>& rhs) {
            return lhs->title() < rhs->title();
        });
    ASSERT_EQ(3u, ordered.size());
    EXPECT_EQ("Adams", ordered[0]->title());
    EXPECT_EQ("Brown", ordered[1]->title());
    EXPECT_EQ("Clark", ordered[2]->title());
}

// remove succeeds once and the second call reports false
TEST(RepositoryTests, Remove)
{
    music::Repository<music::Artist> single;
    single.add(make_artist(1, "One", "UK"));

    EXPECT_TRUE(single.remove(1));
    EXPECT_EQ(nullptr, single.find(1));
    EXPECT_TRUE(single.empty());

    // The second call finds nothing and reports it without throwing.
    EXPECT_FALSE(single.remove(1));

    music::Repository<music::Artist> repo;
    repo.add(make_artist(1, "One", "UK"));
    repo.add(make_artist(2, "Two", "UK"));
    repo.add(make_artist(3, "Three", "UK"));

    EXPECT_TRUE(repo.remove(2));
    ASSERT_NE(nullptr, repo.find(3));
    EXPECT_EQ("Three", repo.find(3)->title());
    EXPECT_EQ(2u, repo.size());
}
