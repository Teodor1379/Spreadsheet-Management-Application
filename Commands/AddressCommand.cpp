#include "AddressCommand.hpp"



AddressCommand::AddressCommand(Application* application) {
    this->application   =   application ;
    this->address       =   ""          ;
}



std::pair<std::size_t, std::size_t> AddressCommand::parseAddress(const std::string& address) {

    if (address.empty()) {
        throw std::invalid_argument("Invalid Address Format: Missing Address! Use an address like R1C1.");
    }

    if (address.find('[') != std::string::npos || address.find(']') != std::string::npos) {
        throw std::invalid_argument("Invalid Relative Address in Command: " + address + "! Use an absolute address like R1C1.");
    }

    std::size_t index = 0;

    const std::size_t row = AddressCommand::parseNumber(address, index, 'R');
    const std::size_t col = AddressCommand::parseNumber(address, index, 'C');

    if (index != address.size()) {
        throw std::invalid_argument("Invalid Address Format: " + address + "! Use an address like R1C1.");
    }

    return std::make_pair(row, col);
}

Area AddressCommand::parseArea(const std::string& text) {
    const std::size_t separator = text.find(':');

    if (separator == std::string::npos) {
        const std::pair<std::size_t, std::size_t> cell = AddressCommand::parseAddress(text);

        return Area{ cell, cell };
    }

    if (text.find(':', separator + 1) != std::string::npos) {
        throw std::invalid_argument("Invalid Area Format: " + text + "! Use an area like R1C1:R3C4.");
    }

    const std::pair<std::size_t, std::size_t> first     =   AddressCommand::parseAddress(text.substr(0, separator) );
    const std::pair<std::size_t, std::size_t> second    =   AddressCommand::parseAddress(text.substr(separator + 1));


    return Area{
        std::make_pair(std::min(first.first, second.first), std::min(first.second, second.second)),
        std::make_pair(std::max(first.first, second.first), std::max(first.second, second.second)),
    };
}



std::size_t AddressCommand::parseNumber(const std::string& address, std::size_t& index, char prefix) {

    const std::size_t LIMIT = INT_MAX;

    if (index >= address.size() || std::toupper(static_cast<unsigned char>(address[index])) != prefix) {
        throw std::invalid_argument("Invalid Address Format: " + address + "! Use an address like R1C1.");
    }

    ++index;

    const std::size_t begin = index;

    std::size_t number = 0;

    while (index < address.size() && std::isdigit(static_cast<unsigned char>(address[index]))) {
        const std::size_t digit = address[index] - '0';

        if (number > (LIMIT - digit) / 10) {
            throw std::out_of_range("Invalid Address Overflow: " + address + "! Row and column numbers must not exceed " + std::to_string(LIMIT) + ".");
        }

        number = number * 10 + digit;

        ++index;
    }

    if (index == begin) {
        throw std::invalid_argument("Invalid Address Format: " + address + "! Use an address like R1C1.");
    }

    if (number == 0) {
        throw std::out_of_range("Invalid Address Zero Index: " + address + "! Rows and columns start from 1.");
    }

    return number;
}
