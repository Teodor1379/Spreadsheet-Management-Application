#include "PathHandler.hpp"



std::vector<std::string> PathHandler::parseArguments(const std::string& rest) const {

    std::string path = rest;

    if (path.size() >= 2 && path.front() == '\"' && path.back() == '\"') {
        path = path.substr(1, path.size() - 2);
    }

    if (path.empty()) {
        throw std::invalid_argument("Invalid Number of Arguments: Missing File Path!");
    }

    return std::vector<std::string>{ path };
}
