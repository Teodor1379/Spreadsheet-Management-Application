#include "AddressHandler.hpp"



std::vector<std::string> AddressHandler::parseArguments(const std::string& rest) const {

    std::string address = rest;

    address.erase(std::remove_if(address.begin(), address.end(), [](unsigned char c) { return std::isspace(c); }), address.end());

    if (address.empty()) {
        throw std::invalid_argument("Invalid Number of Arguments: Missing Address!");
    }

    return std::vector<std::string>{ address };
}
