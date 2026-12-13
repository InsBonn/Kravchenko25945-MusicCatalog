#include "music/model/person.h"

#include <cctype>
#include <utility>

#include "music/errors.h"

namespace music {
namespace {

// Checks the login and makes it lower case.
std::string normalise_login(const std::string& login)
{
    std::string result = trim(login);
    if (result.empty()) {
        throw ValidationError("login cannot be empty");
    }

    for (char& c : result) {
        if (std::isspace(static_cast<unsigned char>(c)) != 0) {
            throw ValidationError("login cannot contain spaces");
        }
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

} // namespace

// Creates a person with a new id.
Person::Person(std::string name)
    : Entity(std::move(name))
{
}

// Creates a person with a saved id.
Person::Person(Id id, std::string name)
    : Entity(id, std::move(name))
{
}

// Returns the person type name.
std::string Person::kind() const
{
    return "person";
}

// Builds the person description.
std::string Person::describe() const
{
    return "person " + std::to_string(id()) + " \"" + title() + "\"";
}

// Creates an artist with a new id.
Artist::Artist(std::string name, std::string country)
    : Entity(name)
    , Person(name)
    , country_(trim(country))
{
}

// Creates an artist with a saved id.
Artist::Artist(Id id, std::string name, std::string country)
    : Entity(id, name)
    , Person(id, name)
    , country_(trim(country))
{
}

// Returns the artist country.
const std::string& Artist::country() const noexcept
{
    return country_;
}

// Returns the artist type name.
std::string Artist::kind() const
{
    return "artist";
}

// Builds the artist description.
std::string Artist::describe() const
{
    return "artist " + std::to_string(id()) + " \"" + title() + "\", country: " + country_;
}

// Creates a user with a new id.
User::User(std::string name, std::string login)
    : Entity(name)
    , Person(name)
    , login_(normalise_login(login))
{
}

// Creates a user with a saved id.
User::User(Id id, std::string name, std::string login)
    : Entity(id, name)
    , Person(id, name)
    , login_(normalise_login(login))
{
}

// Returns the user login.
const std::string& User::login() const noexcept
{
    return login_;
}

// Returns the user type name.
std::string User::kind() const
{
    return "user";
}

// Builds the user description.
std::string User::describe() const
{
    return "user " + std::to_string(id()) + " \"" + title() + "\", login: " + login_;
}

// Builds the shared base class once.
Curator::Curator(std::string name, std::string country, std::string login)
    : Entity(name)
    , Person(name)
    , Artist(name, country)
    , User(name, login)
{
}

// Returns the curator type name.
std::string Curator::kind() const
{
    return "curator";
}

// Builds the curator description.
std::string Curator::describe() const
{
    return "curator " + std::to_string(id()) + " \"" + title() + "\", country: " + country()
           + ", login: " + login();
}

} // namespace music
