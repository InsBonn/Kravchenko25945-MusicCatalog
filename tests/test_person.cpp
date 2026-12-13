#include <gtest/gtest.h>

#include <cstddef>
#include <string>

#include "music/errors.h"
#include "music/model/entity.h"
#include "music/model/person.h"

// Trims the country and clears a blank one.
TEST(PersonCase, ArtistCountryIsTrimmed)
{
    music::Artist artist("Jean", "  France  ");
    EXPECT_EQ(artist.country(), "France");
    EXPECT_EQ(artist.title(), "Jean");

    music::Artist unknown("Nobody", "   ");
    EXPECT_TRUE(unknown.country().empty());
}

// Trims the login and makes it lowercase.
TEST(PersonCase, login_is_normalised)
{
    music::User user("Alice", "  AliceSmith ");
    EXPECT_EQ(user.login(), "alicesmith");
    EXPECT_EQ(user.title(), "Alice");

    EXPECT_THROW(music::User("Bob", "bob smith"), music::ValidationError);
    EXPECT_THROW(music::User("Bob", "bob\tsmith"), music::ValidationError);
    EXPECT_THROW(music::User("Bob", "   "), music::ValidationError);
    EXPECT_THROW(music::User("Bob", ""), music::ValidationError);
}

// Checks the curator id.
TEST(PersonCase, CuratorHasOneIdentity)
{
    const std::size_t before = music::Entity::created();
    music::Curator curator("Maria", "Spain", " MSmith ");
    EXPECT_EQ(music::Entity::created(), before + 1);

    music::Person& person = curator;
    music::Artist& artist = curator;
    music::User& user = curator;

    EXPECT_EQ(person.id(), curator.id());
    EXPECT_EQ(artist.id(), curator.id());
    EXPECT_EQ(user.id(), curator.id());

    EXPECT_EQ(person.title(), "Maria");
    EXPECT_EQ(artist.title(), "Maria");
    EXPECT_EQ(user.title(), "Maria");
    EXPECT_EQ(artist.country(), "Spain");
    EXPECT_EQ(user.login(), "msmith");
}

// Checks ids and fields.
TEST(PersonCase, IdConstructorKeepsFields)
{
    music::Person person(41, "Just a person");
    EXPECT_EQ(41u, person.id());
    EXPECT_EQ("Just a person", person.title());

    music::Artist artist(42, "Freddie", "UK");
    EXPECT_EQ(42u, artist.id());
    EXPECT_EQ("UK", artist.country());

    music::User user(43, "Alice", "asmith");
    EXPECT_EQ(43u, user.id());
    EXPECT_EQ("asmith", user.login());
}

// Checks describe and kind for all roles.
TEST(PersonCase, describe_shows_fields)
{
    music::Artist artist(50, "Freddie", "UK");
    EXPECT_NE(std::string::npos, artist.describe().find("Freddie"));
    EXPECT_NE(std::string::npos, artist.describe().find("UK"));
    EXPECT_EQ("artist", artist.kind());

    music::User user(51, "Alice", "asmith");
    EXPECT_NE(std::string::npos, user.describe().find("asmith"));
    EXPECT_EQ("user", user.kind());

    music::Curator curator("Maria", "Spain", "msmith");
    EXPECT_NE(std::string::npos, curator.describe().find("Spain"));
    EXPECT_NE(std::string::npos, curator.describe().find("msmith"));
    EXPECT_EQ("curator", curator.kind());

    music::Person person("Only name");
    EXPECT_EQ("person", person.kind());
    EXPECT_NE(std::string::npos, person.describe().find("Only name"));
}
