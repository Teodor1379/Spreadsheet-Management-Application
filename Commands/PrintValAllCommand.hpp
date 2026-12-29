#ifndef _PRINT_VAL_ALL_COMMAND_HEADER_INCLUDED_
#define _PRINT_VAL_ALL_COMMAND_HEADER_INCLUDED_



#include "Command.hpp"

#include <iostream>



class Application;



class PrintValAllCommand : public Command {
public:
    explicit PrintValAllCommand(Application* application) { this->application = application; }



public:
    virtual Command* clone() const override { return new PrintValAllCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>&) override {}



protected:
    virtual void execut() override;



private:
    Application* application;
};



#endif
