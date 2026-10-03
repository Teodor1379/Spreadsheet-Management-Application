#ifndef _FUNCTION_IF_HEADER_INCLUDED_
#define _FUNCTION_IF_HEADER_INCLUDED_



#include "../Function.hpp"



class FunctionIf : public Function {
public:
    virtual std::size_t minimum() const override { return 3; }
    virtual std::size_t maximum() const override { return 3; }



public:
    virtual bool evaluates(const std::vector<Value>&, std::size_t) const override;



public:
    virtual Value apply(const std::vector<Value>&) const override;
};



#endif
