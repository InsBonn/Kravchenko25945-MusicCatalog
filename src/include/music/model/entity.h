#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>

#include "music/types.h"

namespace music {

/**
 * \brief Common part of every object kept in the catalog.
 *
 * The class stores the identifier and the title and keeps the title in a
 * normalised form: leading and trailing spaces are removed, an empty title is
 * rejected. Objects of this class are not created directly, the class has
 * pure virtual functions.
 */
class Entity {
public:
    /// Creates an object with a new identifier.
    explicit Entity(std::string title);

    /// Creates an object with the given identifier, used while loading a file.
    Entity(Id id, std::string title);

    Entity(const Entity& other) = default;
    Entity(Entity&& other) noexcept = default;
    Entity& operator=(const Entity& other) = default;
    Entity& operator=(Entity&& other) noexcept = default;

    virtual ~Entity();

    Id id() const noexcept { return id_; }
    const std::string& title() const noexcept;

    /// Sets the title after normalisation. Throws ValidationError on empty text.
    void set_title(std::string title);

    /// Human readable description, implemented by every child class.
    virtual std::string describe() const = 0;

    /// Short name of the stored type: "track", "album", "artist", "playlist".
    virtual std::string kind() const = 0;

    /// Number of objects created by the constructor with automatic id.
    static std::size_t created();

private:
    Id id_;
    std::string title_;
    static std::size_t created_;
};

/// Writes the result of describe() into the stream.
std::ostream& operator<<(std::ostream& out, const Entity& entity);

} // namespace music
