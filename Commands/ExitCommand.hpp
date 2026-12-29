#ifndef _EXIT_COMMAND_HEADER_INCLUDED_
#define _EXIT_COMMAND_HEADER_INCLUDED_



#include "Command.hpp"

#include <iostream>



class Application;



class ExitCommand : public Command {
public:
    explicit ExitCommand(Application* application) { this->application = application; }



public:
    virtual Command* clone() const override { return new ExitCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>&) override {}



protected:
    virtual void execut() override;



private:
    Application* application;
};



#endif
