#ifndef _SAVE_COMMAND_HEADER_INCLUDED_
#define _SAVE_COMMAND_HEADER_INCLUDED_



#include "Command.hpp"

#include <fstream>

#include <iostream>


#include <exception>
#include <stdexcept>



class Application;



class SaveCommand : public Command {
public:
    explicit SaveCommand(Application*);



public:
    virtual Command* clone() const override { return new SaveCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>& arguments) override { this->path = arguments[0]; }



protected:
    virtual void execut() override;



private:
    Application*    application;
    std::string     path;
};



#endif
