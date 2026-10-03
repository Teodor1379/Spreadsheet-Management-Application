#ifndef _BINARY_DIV_HEADER_INCLUDED_
#define _BINARY_DIV_HEADER_INCLUDED_



#include "BinaryOperation.hpp"



class BinaryDiv : public BinaryOperation {
public:
    virtual std::size_t prcdn() const override { return 4; }



protected:
    virtual Value compute(long long, long long) const override;
};



#endif
