#ifndef _FUNCTION_CNT_HEADER_INCLUDED_
#define _FUNCTION_CNT_HEADER_INCLUDED_



#include "AggregateFunction.hpp"



class FunctionCnt : public AggregateFunction {
protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const override;
};



#endif
