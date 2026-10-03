#ifndef _UNARY_MINUS_HEADER_INCLUDED_
#define _UNARY_MINUS_HEADER_INCLUDED_



#include "UnaryOperation.hpp"



class UnaryMinus : public UnaryOperation {
protected:
    virtual Value compute(long long) const override;
};



#endif
