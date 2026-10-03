#ifndef _FUNCTION_SUM_HEADER_INCLUDED_
#define _FUNCTION_SUM_HEADER_INCLUDED_



#include "AggregateFunction.hpp"



class FunctionSum : public AggregateFunction {
protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const override;
};



#endif
