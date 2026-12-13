#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

#include "music/types.h"

namespace music {

/// Common base for every catalog object.
class Entity {
public:
    /// Creates an object with a new id.
    explicit Entity(std::string title);

    /// Creates an object with a saved id.
    Entity(Id id, std::string title);

    /// Copies the object.
    Entity(const Entity& other) = default;
    /// Moves the object.
    Entity(Entity&& other) noexcept = default;
    /// Copies the object data.
    Entity& operator=(const Entity& other) = default;
    /// Moves the object data.
    Entity& operator=(Entity&& other) noexcept = default;

    /// Deletes the object.
    virtual ~Entity();

    /// Returns the object id.
    Id id() const noexcept { return id_; }
    const std::string& title() const noexcept;

    /// Stores a new title after the space check.
    void set_title(std::string title);

    /// Returns a short text about the object.
    virtual std::string describe() const = 0;

    /// Returns the type name, for example "track".
    virtual std::string kind() const = 0;

    /// Counts the objects made with a new id.
    static std::size_t created();

private:
    Id id_;
    std::string title_;
    static std::size_t created_;
};

/// Writes the object text into the stream.
std::ostream& operator<<(std::ostream& out, const Entity& entity);

} // namespace music
