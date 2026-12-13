#pragma once

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <type_traits>
#include <vector>

#include "music/errors.h"
#include "music/model/entity.h"
#include "music/types.h"

namespace music {

template <typename T>
/// Template storage for catalog objects.
class Repository {
    static_assert(std::is_base_of<Entity, T>::value,
                  "Repository can store only classes derived from Entity");

public:
    using Ptr = std::shared_ptr<T>;

    /// Adds an object and rejects a null or duplicate.
    void add(Ptr item)
    {
        if (!item) {
            throw ValidationError("cannot store a null object");
        }
        if (index_.count(item->id()) != 0) {
            throw CatalogError("object with this id is already stored");
        }
        const Id id = item->id();
        items_.push_back(std::move(item));
        try {
            index_[id] = items_.size() - 1;
        } catch (...) {
            // Removes the object if the map fails.
            items_.pop_back();
            throw;
        }
    }

    /// Returns the object or nullptr when the id is unknown.
    Ptr find(Id id) const
    {
        const typename std::map<Id, std::size_t>::const_iterator position = index_.find(id);
        if (position == index_.end()) {
            return nullptr;
        }
        return items_[position->second];
    }

    /// Removes the object by id.
    bool remove(Id id)
    {
        const typename std::map<Id, std::size_t>::const_iterator position = index_.find(id);
        if (position == index_.end()) {
            return false;
        }
        items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(position->second));
        index_.clear();
        for (std::size_t i = 0; i < items_.size(); ++i) {
            index_[items_[i]->id()] = i;
        }
        return true;
    }

    template <typename Predicate>
    /// Returns every object that passes the predicate.
    std::vector<Ptr> find_all(Predicate predicate) const
    {
        std::vector<Ptr> result;
        std::copy_if(items_.begin(), items_.end(), std::back_inserter(result), predicate);
        return result;
    }

    template <typename Compare>
    /// Returns the objects in sorted order.
    std::vector<Ptr> sorted(Compare compare) const
    {
        std::vector<Ptr> result = items_;
        std::sort(result.begin(), result.end(), compare);
        return result;
    }

    /// Returns every stored object.
    const std::vector<Ptr>& all() const noexcept { return items_; }
    /// Returns the number of stored objects.
    std::size_t size() const noexcept { return items_.size(); }
    /// Checks if the storage is empty.
    bool empty() const noexcept { return items_.empty(); }

private:
    std::vector<Ptr> items_;
    std::map<Id, std::size_t> index_;
};

} // namespace music
