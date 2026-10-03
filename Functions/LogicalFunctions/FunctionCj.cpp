#include "FunctionCj.hpp"



bool FunctionCj::evaluates(const std::vector<Value>& arguments, std::size_t) const {
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        if (arguments[i].error || arguments[i].value == 0) {
            return false;
        }
    }

    return true;
}



Value FunctionCj::apply(const std::vector<Value>& arguments) const {
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        if (arguments[i].error) {
            return Value::buildFailr();
        }

        if (arguments[i].value == 0) {
            return Value::buildNumbr(0);
        }
    }

    return Value::buildNumbr(1);
}
