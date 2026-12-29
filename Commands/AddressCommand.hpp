#ifndef _ADDRESS_COMMAND_HEADER_INCLUDED_
#define _ADDRESS_COMMAND_HEADER_INCLUDED_



#include "Command.hpp"

#include "../Expressions/Value.hpp"

#include <cctype>

#include <climits>

#include <cstddef>


#include <exception>
#include <stdexcept>


#include <algorithm>


#include <utility>


#include <string>



class Application;



class AddressCommand : public Command {
public:
    explicit AddressCommand(Application*);



public:
    virtual ~AddressCommand() = default;



public:
    static std::pair<std::size_t, std::size_t> parseAddress(const std::string&);
    static Area                                parseArea   (const std::string&);



private:
    static std::size_t parseNumber(const std::string&, std::size_t&, char);



protected:
    Application*    application;
    std::string     address;
};



#endif
