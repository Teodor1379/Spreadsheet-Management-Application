#ifndef _PRINT_VAL_COMMAND_HEADER_INCLUDED_
#define _PRINT_VAL_COMMAND_HEADER_INCLUDED_



#include "AddressCommand.hpp"

#include <iostream>


#include <utility>


#include <string>



class PrintValCommand : public AddressCommand {
public:
    explicit PrintValCommand(Application*);



public:
    virtual Command* clone() const override { return new PrintValCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>& arguments) override { this->address = arguments[0]; }



protected:
    virtual void validt() override;
    virtual void execut() override;



private:
    void printCellValExecute();
    void printAreaValExecute();



private:
    bool                                area;
    std::pair<std::size_t, std::size_t> upper;
    std::pair<std::size_t, std::size_t> lower;
};



#endif
