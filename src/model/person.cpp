#include "music/model/person.h"

#include <cctype>
#include <utility>

#include "music/errors.h"

namespace music {
namespace {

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

Person::Person(std::string name)
    : Entity(std::move(name))
{
}

Person::Person(Id id, std::string name)
    : Entity(id, std::move(name))
{
}

std::string Person::kind() const
{
    return "person";
}

std::string Person::describe() const
{
    return "person " + std::to_string(id()) + " \"" + title() + "\"";
}

Artist::Artist(std::string name, std::string country)
    : Entity(name)
    , Person(name)
    , country_(trim(country))
{
}

Artist::Artist(Id id, std::string name, std::string country)
    : Entity(id, name)
    , Person(id, name)
    , country_(trim(country))
{
}

const std::string& Artist::country() const noexcept
{
    return country_;
}

std::string Artist::kind() const
{
    return "artist";
}

std::string Artist::describe() const
{
    return "artist " + std::to_string(id()) + " \"" + title() + "\", country: " + country_;
}

User::User(std::string name, std::string login)
    : Entity(name)
    , Person(name)
    , login_(normalise_login(login))
{
}

User::User(Id id, std::string name, std::string login)
    : Entity(id, name)
    , Person(id, name)
    , login_(normalise_login(login))
{
}

const std::string& User::login() const noexcept
{
    return login_;
}

std::string User::kind() const
{
    return "user";
}

std::string User::describe() const
{
    return "user " + std::to_string(id()) + " \"" + title() + "\", login: " + login_;
}

// Entity is the virtual base, so it is built only once and keeps the single id.
Curator::Curator(std::string name, std::string country, std::string login)
    : Entity(name)
    , Person(name)
    , Artist(name, country)
    , User(name, login)
{
}

std::string Curator::kind() const
{
    return "curator";
}

std::string Curator::describe() const
{
    return "curator " + std::to_string(id()) + " \"" + title() + "\", country: " + country()
           + ", login: " + login();
}

} // namespace music
