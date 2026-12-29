#ifndef _NO_ARGUMENTS_HANDLER_HEADER_INCLUDED_
#define _NO_ARGUMENTS_HANDLER_HEADER_INCLUDED_



#include "CommandHandler.hpp"



class NoArgumentsHandler : public CommandHandler {
public:
    NoArgumentsHandler(const std::vector<std::string>& keywords, Command* prototype) : CommandHandler(keywords, prototype) {}



protected:
    virtual std::vector<std::string> parseArguments(const std::string&) const override;
};



#endif
