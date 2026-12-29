#ifndef _PRINT_EXPR_ALL_COMMAND_HEADER_INCLUDED_
#define _PRINT_EXPR_ALL_COMMAND_HEADER_INCLUDED_



#include "Command.hpp"

#include <iostream>



class Application;



class PrintExprAllCommand : public Command {
public:
    explicit PrintExprAllCommand(Application* application) { this->application = application; }



public:
    virtual Command* clone() const override { return new PrintExprAllCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>&) override {}



protected:
    virtual void execut() override;



private:
    Application* application;
};



#endif
