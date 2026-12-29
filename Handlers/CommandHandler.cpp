#include "CommandHandler.hpp"

#include "../Utilities/Text.hpp"



CommandHandler::CommandHandler(const std::vector<std::string>& keywords, Command* prototype) {
    this->keywords  =   keywords    ;
    this->prototype =   prototype   ;
    this->next      =   nullptr     ;
}



CommandHandler::~CommandHandler() {

    CommandHandler* current = this->next;

    this->next = nullptr;

    while (current != nullptr) {
        CommandHandler* following = current->next;

        current->next = nullptr;

        delete current;

        current = following;
    }

    delete this->prototype;

    this->prototype = nullptr;
}



CommandHandler* CommandHandler::setNext(CommandHandler* next) {
    this->next = next;

    return next;
}



Command* CommandHandler::handle(const std::string& line) const {
    for (const CommandHandler* handler = this; handler != nullptr; handler = handler->next) {
        std::size_t position = 0;

        if (handler->matches(line, position) == false) {
            continue;
        }

        const std::vector<std::string> arguments = handler->parseArguments(CommandHandler::readRest(line, position));

        Command* command = handler->prototype->clone();

        try {
            command->setArguments(arguments);
        } catch (...) {
            delete command;

            throw;
        }

        return command;
    }

    throw std::invalid_argument("Invalid Command Occurred: " + Text::trim(line) + "! Available commands are SET, PRINT VAL, PRINT EXPR, SAVE, LOAD and EXIT.");
}



std::string CommandHandler::readToken(const std::string& line, std::size_t& position) {
    while (position < line.size() && std::isspace(static_cast<unsigned char>(line[position]))) {
        ++position;
    }

    const std::size_t begin = position;

    while (position < line.size() && std::isspace(static_cast<unsigned char>(line[position])) == false) {
        ++position;
    }

    return line.substr(begin, position - begin);
}

std::string CommandHandler::readRest(const std::string& line, std::size_t& position) {
    while (position < line.size() && std::isspace(static_cast<unsigned char>(line[position]))) {
        ++position;
    }

    std::string rest = line.substr(position);

    while (rest.empty() == false && std::isspace(static_cast<unsigned char>(rest.back()))) {
        rest.pop_back();
    }

    position = line.size();

    return rest;
}



bool CommandHandler::matches(const std::string& line, std::size_t& position) const {

    for (std::size_t i = 0; i < this->keywords.size(); ++i) {
        if (Text::toUpper(CommandHandler::readToken(line, position)) != this->keywords[i]) {
            return false;
        }
    }

    return true;
}
