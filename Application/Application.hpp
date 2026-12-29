#ifndef _APPLICATION_HEADER_INCLUDED_
#define _APPLICATION_HEADER_INCLUDED_



#include "../Table/Table.hpp"


#include <iostream>


#include <exception>
#include <stdexcept>


#include <utility>


#include <string>



enum class State {
    S = 0,
    E = 1,
};



class Application {
public:
    Application(const   Application&    )   =   delete  ;
    Application(        Application&&   )   =   delete  ;



public:
    Application& operator=(const    Application&    )   =   delete  ;
    Application& operator=(         Application&&   )   =   delete  ;



public:
    static Application& getInstance();



public:
    static void run();



public:
    inline void setState(State   state) { this->state = state;                  }
    inline void setTable(Table&& table) { this->table = std::move(table);       }

    inline Table& getTable()            { return this->table;                   }



private:
     Application()  =   default;
    ~Application()  =   default;



private:
    static void print();



private:
    State   state = State::S;
    Table   table;
};



#endif
