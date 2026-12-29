#ifndef _COMMAND_HANDLER_HEADER_INCLUDED_
#define _COMMAND_HANDLER_HEADER_INCLUDED_



#include "../Commands/Command.hpp"

#include <cctype>

#include <cstddef>


#include <exception>
#include <stdexcept>


#include <string>
#include <vector>



class CommandHandler {
public:
    CommandHandler(const std::vector<std::string>&, Command*);

    CommandHandler(const CommandHandler&) = delete;



public:
    virtual ~CommandHandler();



public:
    CommandHandler& operator=(const CommandHandler&) = delete;



public:
    CommandHandler* setNext(CommandHandler*);



public:
    Command* handle(const std::string&) const;



protected:
    virtual std::vector<std::string> parseArguments(const std::string&) const = 0;



protected:
    static std::string readToken(const std::string&, std::size_t&);
    static std::string readRest (const std::string&, std::size_t&);



private:
    bool matches(const std::string&, std::size_t&) const;



private:
    std::vector<std::string>    keywords;
    Command*                    prototype;
    CommandHandler*             next;
};



#endif
