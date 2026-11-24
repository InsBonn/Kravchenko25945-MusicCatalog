#pragma once

#include <memory>
#include <string>
#include <vector>

#include "music/model/entity.h"

namespace music {

/**
 * \brief Abstract creator.
 *
 * The base class knows only how to ask a child class for an object. The child
 * class decides which entity is built from one line of the data file.
 */
class EntityFactory {
public:
    virtual ~EntityFactory();

    /// Name of the produced type, it is the first field of the line.
    virtual std::string kind() const = 0;

    /// Builds one entity from the fields of a data line.
    virtual std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const = 0;
};

class TrackFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

class ArtistFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

class AlbumFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

class PlaylistFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

} // namespace music
