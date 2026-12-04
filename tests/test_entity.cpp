#include <gtest/gtest.h>

#include <cstddef>
#include <sstream>
#include <string>
#include <utility>

#include "music/errors.h"
#include "music/model/entity.h"

namespace {

// Small concrete class, Entity itself cannot be created.
class TestEntity : public music::Entity {
public:
    explicit TestEntity(std::string title)
        : Entity(std::move(title))
    {
    }

    TestEntity(music::Id id, std::string title)
        : Entity(id, std::move(title))
    {
    }

    std::string kind() const override
    {
        return "test";
    }

    std::string describe() const override
    {
        return "test " + std::to_string(id()) + " " + title();
    }
};

} // namespace

// titles are trimmed on build and set, blank titles are rejected
TEST(EntityTest, TitleRules)
{
    TestEntity trimmed("  Morning light \t");
    EXPECT_EQ(trimmed.title(), "Morning light");

    EXPECT_THROW(TestEntity("   "), music::ValidationError);
    EXPECT_THROW(TestEntity("\t\n"), music::ValidationError);

    TestEntity entity("First");
    entity.set_title("  Second  ");
    EXPECT_EQ(entity.title(), "Second");

    EXPECT_THROW(entity.set_title(" \t "), music::ValidationError);
    EXPECT_EQ(entity.title(), "Second");
}

// the created counter grows and loaded id 5000 stays fixed
TEST(EntityTest, id_counter)
{
    const std::size_t before = music::Entity::created();
    TestEntity first("One");
    TestEntity second("Two");
    EXPECT_EQ(music::Entity::created(), before + 2);

    TestEntity loaded(5000, "Loaded");
    EXPECT_EQ(loaded.id(), 5000u);
    EXPECT_GE(music::Entity::created(), static_cast<std::size_t>(5000));

    TestEntity fresh("Fresh");
    EXPECT_GT(fresh.id(), loaded.id());
}

// copy and move keep the id, neither counts as a new object
TEST(EntityTest, CopyMoveKeepId)
{
    TestEntity original("Song");
    const std::size_t before = music::Entity::created();

    TestEntity copy(original);
    EXPECT_TRUE(copy.id() == original.id());
    EXPECT_EQ(copy.title(), original.title());
    EXPECT_EQ(music::Entity::created(), before);

    const music::Id id = original.id();
    TestEntity moved(std::move(original));
    EXPECT_EQ(moved.id(), id);
    EXPECT_EQ(moved.title(), "Song");
}

// operator<< writes exactly the text of describe()
TEST(EntityTest, StreamWritesDescription)
{
    TestEntity entity("Song");

    std::ostringstream out;
    out << entity;
    EXPECT_EQ(out.str(), entity.describe());
}
