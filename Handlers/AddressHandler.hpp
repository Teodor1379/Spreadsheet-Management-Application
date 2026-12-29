#ifndef _ADDRESS_HANDLER_HEADER_INCLUDED_
#define _ADDRESS_HANDLER_HEADER_INCLUDED_



#include "CommandHandler.hpp"

#include <cctype>


#include <algorithm>



class AddressHandler : public CommandHandler {
public:
    AddressHandler(const std::vector<std::string>& keywords, Command* prototype) : CommandHandler(keywords, prototype) {}



protected:
    virtual std::vector<std::string> parseArguments(const std::string&) const override;
};



#endif
