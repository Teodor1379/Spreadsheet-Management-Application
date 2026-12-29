#ifndef _PATH_HANDLER_HEADER_INCLUDED_
#define _PATH_HANDLER_HEADER_INCLUDED_



#include "CommandHandler.hpp"



class PathHandler : public CommandHandler {
public:
    PathHandler(const std::vector<std::string>& keywords, Command* prototype) : CommandHandler(keywords, prototype) {}



protected:
    virtual std::vector<std::string> parseArguments(const std::string&) const override;
};



#endif
