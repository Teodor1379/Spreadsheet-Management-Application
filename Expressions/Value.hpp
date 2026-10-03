#ifndef _VALUE_HEADER_INCLUDED_
#define _VALUE_HEADER_INCLUDED_



#include <climits>

#include <cstddef>
#include <cstdlib>


#include <utility>



struct Area {
    std::pair<std::size_t, std::size_t> upper;
    std::pair<std::size_t, std::size_t> lower;
};



struct Value {
    long long   value;
    bool        error;
    bool        empty;



    static Value buildNumbr (long long v)   { return Value { v, 0, 0 }; }
    static Value buildFailr (           )   { return Value { 0, 1, 0 }; }
    static Value buildEmpty (           )   { return Value { 0, 0, 1 }; }



    static Value add(long long, long long);
    static Value sub(long long, long long);
    static Value mul(long long, long long);
};



#endif
