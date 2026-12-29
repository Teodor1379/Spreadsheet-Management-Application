#ifndef _PRINT_EXPR_COMMAND_HEADER_INCLUDED_
#define _PRINT_EXPR_COMMAND_HEADER_INCLUDED_



#include "AddressCommand.hpp"

#include <iostream>


#include <utility>


#include <string>



class PrintExprCommand : public AddressCommand {
public:
    explicit PrintExprCommand(Application*);



public:
    virtual Command* clone() const override { return new PrintExprCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>& arguments) override { this->address = arguments[0]; }



protected:
    virtual void validt() override;
    virtual void execut() override;



private:
    void printCellExprExecute();
    void printAreaExprExecute();



private:
    bool                                area;
    std::pair<std::size_t, std::size_t> upper;
    std::pair<std::size_t, std::size_t> lower;
};



#endif
