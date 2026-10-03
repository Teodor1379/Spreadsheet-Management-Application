#ifndef _FUNCTION_HEADER_INCLUDED_
#define _FUNCTION_HEADER_INCLUDED_



#include "../Expressions/Value.hpp"


#include <cstddef>
#include <cstdint>
#include <cstdlib>


#include <exception>
#include <stdexcept>


#include <vector>



class Table;



class Function {
public:
    virtual ~Function() = default;



public:
    virtual std::size_t minimum() const = 0;
    virtual std::size_t maximum() const = 0;



public:
    virtual bool areas() const { return false; }



public:
    virtual bool evaluates(const std::vector<Value>&, std::size_t) const { return true; }



public:
    virtual Value apply     (const std::vector<Value>&  ) const = 0 ;
    virtual Value applyArea (const Table&, const Area&  ) const     ;
};



#endif
