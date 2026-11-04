#include "music/model/entity.h"

#include <limits>
#include <ostream>
#include <utility>

#include "music/errors.h"

namespace music {

std::size_t Entity::created_ = 0;

Entity::Entity(std::string title)
    : id_(invalid_id)
{
    // The counter must not wrap around, zero is already the "no object" value.
    if (created_ >= std::numeric_limits<Id>::max()) {
        throw CatalogError("no free ids left");
    }
    id_ = static_cast<Id>(++created_);
    set_title(std::move(title));
}

Entity::Entity(Id id, std::string title)
    : id_(id)
{
    // The id comes from the file, so the counter must not fall behind it.
    if (static_cast<std::size_t>(id) > created_) {
        created_ = id;
    }
    set_title(std::move(title));
}

Entity::~Entity() = default;

const std::string& Entity::title() const noexcept
{
    return title_;
}

void Entity::set_title(std::string title)
{
    const std::string clean = trim(title);
    if (clean.empty()) {
        throw ValidationError("title cannot be empty");
    }
    title_ = clean;
}

std::size_t Entity::created()
{
    return created_;
}

std::ostream& operator<<(std::ostream& out, const Entity& entity)
{
    out << entity.describe();
    return out;
}

} // namespace music
