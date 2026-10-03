#ifndef _BINARY_SUB_HEADER_INCLUDED_
#define _BINARY_SUB_HEADER_INCLUDED_



#include "BinaryOperation.hpp"



class BinarySub : public BinaryOperation {
public:
    virtual std::size_t prcdn() const override { return 3; }



protected:
    virtual Value compute(long long, long long) const override;
};



#endif
