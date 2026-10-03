#ifndef _FUNCTION_PRD_HEADER_INCLUDED_
#define _FUNCTION_PRD_HEADER_INCLUDED_



#include "AggregateFunction.hpp"



class FunctionPrd : public AggregateFunction {
protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const override;
};



#endif
