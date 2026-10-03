#ifndef _FUNCTION_NG_HEADER_INCLUDED_
#define _FUNCTION_NG_HEADER_INCLUDED_



#include "../Function.hpp"



class FunctionNg : public Function {
public:
    virtual std::size_t minimum() const override { return 1; }
    virtual std::size_t maximum() const override { return 1; }



public:
    virtual Value apply(const std::vector<Value>&) const override;
};



#endif
