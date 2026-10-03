#ifndef _UNARY_OPERATION_HEADER_INCLUDED_
#define _UNARY_OPERATION_HEADER_INCLUDED_



#include "../Operation.hpp"


#include <exception>
#include <stdexcept>



class UnaryOperation : public Operation {
public:
    virtual std::size_t prcdn() const override { return 5; }
    virtual std::size_t arity() const override { return 1; }
    virtual std::size_t assoc() const override { return 0; }



public:
    virtual Value apply(const Value&                ) const override;
    virtual Value apply(const Value&, const Value&  ) const override;



protected:
    virtual Value compute(long long) const = 0;
};



#endif
