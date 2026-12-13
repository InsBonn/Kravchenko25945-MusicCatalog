#include "music/types.h"

#include <cctype>

namespace music {
namespace {

// Makes the text lower case.
std::string lower(std::string text)
{
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

const char* const genre_names[] = {"pop",     "rock",       "jazz",
                                   "classical", "electronic", "other"};
const int genre_count = 6;

} // namespace

// Removes spaces at both ends of the text.
std::string trim(const std::string& text)
{
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin])) != 0) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(begin, end - begin);
}

// Writes seconds as minutes and seconds.
std::string format_duration(Duration seconds)
{
    const Duration minutes = seconds / 60;
    const Duration rest = seconds % 60;

    std::string result = std::to_string(minutes) + ":";
    if (rest < 10) {
        result += '0';
    }
    result += std::to_string(rest);
    return result;
}

// Returns the genre name.
std::string to_string(Genre genre)
{
    return genre_names[static_cast<int>(genre)];
}

// Reads the genre name.
Genre genre_from_string(const std::string& text)
{
    const std::string name = lower(text);
    for (int i = 0; i < genre_count; ++i) {
        if (name == genre_names[i]) {
            return static_cast<Genre>(i);
        }
    }
    return Genre::other;
}

} // namespace music
