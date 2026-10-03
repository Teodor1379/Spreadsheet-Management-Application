#ifndef _FUNCTION_CJ_HEADER_INCLUDED_
#define _FUNCTION_CJ_HEADER_INCLUDED_



#include "../Function.hpp"



class FunctionCj : public Function {
public:
    virtual std::size_t minimum() const override { return 2;        }
    virtual std::size_t maximum() const override { return SIZE_MAX; }



public:
    virtual bool evaluates(const std::vector<Value>&, std::size_t) const override;



public:
    virtual Value apply(const std::vector<Value>&) const override;
};



#endif
