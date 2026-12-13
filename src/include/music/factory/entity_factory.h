#pragma once

#include <memory>
#include <string>
#include <vector>

#include "music/model/entity.h"

namespace music {

/// Abstract creator of catalog objects.
class EntityFactory {
public:
    virtual ~EntityFactory();

    /// Returns the type name for the file line.
    virtual std::string kind() const = 0;

    /// Builds one object from the file fields.
    virtual std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const = 0;
};

/// Creates tracks from file fields.
class TrackFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

/// Creates artists from file fields.
class ArtistFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

/// Creates albums from file fields.
class AlbumFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

/// Creates playlists from file fields.
class PlaylistFactory final : public EntityFactory {
public:
    std::string kind() const override;
    std::shared_ptr<Entity> make(const std::vector<std::string>& fields) const override;
};

} // namespace music
