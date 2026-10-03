#include "Text.hpp"



std::string Text::toLower(const std::string& string) {
    std::string result = string;

    for (std::size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }

    return result;
}

std::string Text::toUpper(const std::string& string) {
    std::string result = string;

    for (std::size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
    }

    return result;
}



std::string Text::trim(const std::string& string) {
    std::size_t l   =   0               ;
    std::size_t r   =   string.size()   ;

    while (l < r && std::isspace(static_cast<unsigned char>(string[l - 0]))) { l += 1; }
    while (r > l && std::isspace(static_cast<unsigned char>(string[r - 1]))) { r -= 1; }

    return string.substr(l, r - l);
}
