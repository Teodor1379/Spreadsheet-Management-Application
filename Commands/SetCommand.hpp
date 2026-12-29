#ifndef _SET_COMMAND_HEADER_INCLUDED_
#define _SET_COMMAND_HEADER_INCLUDED_



#include "AddressCommand.hpp"

#include <iostream>


#include <utility>


#include <string>
#include <vector>



class SetCommand : public AddressCommand {
public:
    explicit SetCommand(Application*);



public:
    virtual Command* clone() const override { return new SetCommand(*this); }



public:
    virtual void setArguments(const std::vector<std::string>&) override;



protected:
    virtual void validt() override { this->coordinates = AddressCommand::parseAddress(this->address); }
    virtual void execut() override;



private:
    std::string                         expression;
    std::pair<std::size_t, std::size_t> coordinates;
};



#endif
