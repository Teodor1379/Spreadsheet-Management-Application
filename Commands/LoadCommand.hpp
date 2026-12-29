#ifndef _LOAD_COMMAND_HEADER_INCLUDED_
#define _LOAD_COMMAND_HEADER_INCLUDED_



#include "Command.hpp"

#include <fstream>

#include <iostream>


#include <exception>
#include <stdexcept>


#include <utility>


#include <string>



class Application;



class LoadCommand : public Command {
public:
    explicit LoadCommand(Application*);



public:
    virtual Command* clone() const override { return new LoadCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>& arguments) override { this->path = arguments[0]; }



protected:
    virtual void execut() override;



private:
    Application*    application;
    std::string     path;
};



#endif
