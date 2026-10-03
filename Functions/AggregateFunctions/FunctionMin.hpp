#ifndef _FUNCTION_MIN_HEADER_INCLUDED_
#define _FUNCTION_MIN_HEADER_INCLUDED_



#include "AggregateFunction.hpp"



class FunctionMin : public AggregateFunction {
protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const override;
};



#endif
