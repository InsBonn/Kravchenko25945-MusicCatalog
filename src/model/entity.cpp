#include "music/model/entity.h"

#include <limits>
#include <ostream>
#include <utility>

#include "music/errors.h"

namespace music {

std::size_t Entity::created_ = 0;

// Creates an object with the next free id.
Entity::Entity(std::string title)
    : id_(invalid_id)
{
    // Checks the counter for overflow.
    if (created_ >= std::numeric_limits<Id>::max()) {
        throw CatalogError("no free ids left");
    }
    id_ = static_cast<Id>(++created_);
    set_title(std::move(title));
}

// Creates an object with a saved id.
Entity::Entity(Id id, std::string title)
    : id_(id)
{
    // Moves the counter up to the new id.
    if (static_cast<std::size_t>(id) > created_) {
        created_ = id;
    }
    set_title(std::move(title));
}

// Deletes the object.
Entity::~Entity() = default;

// Returns the object title.
const std::string& Entity::title() const noexcept
{
    return title_;
}

// Checks the title and stores it.
void Entity::set_title(std::string title)
{
    const std::string clean = trim(title);
    if (clean.empty()) {
        throw ValidationError("title cannot be empty");
    }
    title_ = clean;
}

// Counts the created objects.
std::size_t Entity::created()
{
    return created_;
}

// Writes the description into the stream.
std::ostream& operator<<(std::ostream& out, const Entity& entity)
{
    out << entity.describe();
    return out;
}

} // namespace music
