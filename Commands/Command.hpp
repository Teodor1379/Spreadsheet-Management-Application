#ifndef _COMMAND_HEADER_INCLUDED_
#define _COMMAND_HEADER_INCLUDED_



#include <string>
#include <vector>



class Command {
public:
    Command() = default;



public:
    virtual ~Command() = default;



public:
    void operator()();



public:
    virtual Command* clone() const = 0;



public:
    virtual void setArguments(const std::vector<std::string>&) = 0;



protected:
    virtual void validt()       { return; }
    virtual void execut() = 0   ;
};



#endif
