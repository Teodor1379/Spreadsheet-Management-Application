#ifndef _SET_HANDLER_HEADER_INCLUDED_
#define _SET_HANDLER_HEADER_INCLUDED_



#include "CommandHandler.hpp"



class SetHandler : public CommandHandler {
public:
    SetHandler(const std::vector<std::string>& keywords, Command* prototype) : CommandHandler(keywords, prototype) {}



protected:
    virtual std::vector<std::string> parseArguments(const std::string&) const override;
};



#endif
