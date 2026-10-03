#ifndef _OPERATION_HEADER_INCLUDED_
#define _OPERATION_HEADER_INCLUDED_



#include "../Expressions/Value.hpp"


#include <cstddef>
#include <cstdlib>



class Operation {
public:
    virtual ~Operation() = default;



public:
    virtual std::size_t prcdn() const = 0;
    virtual std::size_t arity() const = 0;
    virtual std::size_t assoc() const = 0;



public:
    virtual bool shortCircuit(const Value&, Value&) const { return false; }



public:
    virtual Value apply(const Value&                ) const = 0;
    virtual Value apply(const Value&, const Value&  ) const = 0;
};



#endif
