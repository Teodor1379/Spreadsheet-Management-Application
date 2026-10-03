#ifndef _FUNCTION_MAX_HEADER_INCLUDED_
#define _FUNCTION_MAX_HEADER_INCLUDED_



#include "AggregateFunction.hpp"



class FunctionMax : public AggregateFunction {
protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const override;
};



#endif
