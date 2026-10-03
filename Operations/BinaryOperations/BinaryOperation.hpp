#ifndef _BINARY_OPERATION_HEADER_INCLUDED_
#define _BINARY_OPERATION_HEADER_INCLUDED_



#include "../Operation.hpp"


#include <exception>
#include <stdexcept>



class BinaryOperation : public Operation {
public:
    virtual std::size_t arity() const override { return 2; }
    virtual std::size_t assoc() const override { return 1; }



public:
    virtual Value apply(const Value&                ) const override;
    virtual Value apply(const Value&, const Value&  ) const override;



protected:
    virtual Value compute(long long, long long) const = 0;
};



#endif
