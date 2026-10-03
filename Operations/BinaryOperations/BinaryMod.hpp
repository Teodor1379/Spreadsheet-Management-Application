#ifndef _BINARY_MOD_HEADER_INCLUDED_
#define _BINARY_MOD_HEADER_INCLUDED_



#include "BinaryOperation.hpp"



class BinaryMod : public BinaryOperation {
public:
    virtual std::size_t prcdn() const override { return 4; }



protected:
    virtual Value compute(long long, long long) const override;
};



#endif
