#ifndef _BINARY_MUL_HEADER_INCLUDED_
#define _BINARY_MUL_HEADER_INCLUDED_



#include "BinaryOperation.hpp"



class BinaryMul : public BinaryOperation {
public:
    virtual std::size_t prcdn() const override { return 4; }



protected:
    virtual Value compute(long long, long long) const override;
};



#endif
