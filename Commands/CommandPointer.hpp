#ifndef _COMMAND_POINTER_HEADER_INCLUDED_
#define _COMMAND_POINTER_HEADER_INCLUDED_



#include "Command.hpp"

#include <exception>
#include <stdexcept>



class CommandPointer {
public:
    CommandPointer(                         )                           { this->comm = nullptr; }
    CommandPointer(         Command* comm   )                           { this->comm = comm;    }
    CommandPointer(const    CommandPointer& )               =   delete  ;
    CommandPointer(         CommandPointer&&)   noexcept                ;



public:
    ~CommandPointer();



public:
    CommandPointer& operator=(const CommandPointer&     )               =   delete  ;
    CommandPointer& operator=(      CommandPointer&&    )   noexcept                ;



public:
            Command& operator*()            { return *(this->comm); }
    const   Command& operator*()    const   { return *(this->comm); }

            Command* operator->()           { return this->comm; }
    const   Command* operator->()   const   { return this->comm; }



public:
    explicit operator bool() const { return this->comm != nullptr; }



public:
    void operator()();



private:
    Command* comm;
};



#endif
