#include "NoArgumentsHandler.hpp"



std::vector<std::string> NoArgumentsHandler::parseArguments(const std::string& rest) const {
    if (rest.empty() == false) {
        throw std::invalid_argument("Invalid Number of Arguments: Unexpected \"" + rest + "\"!");
    }

    return std::vector<std::string>();
}
