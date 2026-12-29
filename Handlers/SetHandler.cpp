#include "SetHandler.hpp"



std::vector<std::string> SetHandler::parseArguments(const std::string& rest) const {

    std::size_t position = 0;

    const std::string address       =   CommandHandler::readToken   (rest, position);
    const std::string expression    =   CommandHandler::readRest    (rest, position);

    if (address.empty()) {
        throw std::invalid_argument("Invalid Number of Arguments: Expected <ADDRESS> <EXPR> or <ADDRESS>!");
    }

    return std::vector<std::string>{ address, expression };
}
