#ifndef _UNARY_PLUS_HEADER_INCLUDED_
#define _UNARY_PLUS_HEADER_INCLUDED_



#include "UnaryOperation.hpp"



class UnaryPlus : public UnaryOperation {
protected:
    virtual Value compute(long long) const override;
};



#endif
