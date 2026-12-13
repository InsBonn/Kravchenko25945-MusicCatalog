#pragma once

#include <string>

#include "music/model/entity.h"

namespace music {

/// Base class for every person.
class Person : public virtual Entity {
public:
    explicit Person(std::string name);
    Person(Id id, std::string name);

    std::string kind() const override;
    std::string describe() const override;
};

/// Performer of the tracks.
class Artist : public virtual Person {
public:
    Artist(std::string name, std::string country);
    Artist(Id id, std::string name, std::string country);

    /// Returns the artist country.
    const std::string& country() const noexcept;

    std::string kind() const override;
    std::string describe() const override;

private:
    std::string country_;
};

/// Person who owns playlists.
class User : public virtual Person {
public:
    User(std::string name, std::string login);
    User(Id id, std::string name, std::string login);

    /// Returns the login in lower case.
    const std::string& login() const noexcept;

    std::string kind() const override;
    std::string describe() const override;

private:
    std::string login_;
};

/// Artist who also owns playlists.
class Curator final : public Artist, public User {
public:
    Curator(std::string name, std::string country, std::string login);
    std::string kind() const override;
    std::string describe() const override;
};

} // namespace music
