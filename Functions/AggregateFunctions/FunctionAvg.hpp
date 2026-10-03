#ifndef _FUNCTION_AVG_HEADER_INCLUDED_
#define _FUNCTION_AVG_HEADER_INCLUDED_



#include "AggregateFunction.hpp"



class FunctionAvg : public AggregateFunction {
protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const override;
};



#endif
