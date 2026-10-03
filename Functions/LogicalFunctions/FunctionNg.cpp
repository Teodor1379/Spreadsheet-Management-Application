#include "FunctionNg.hpp"



Value FunctionNg::apply(const std::vector<Value>& arguments) const {
    if (arguments[0].error) {
        return Value::buildFailr();
    }

    return Value::buildNumbr(arguments[0].value == 0 ? 1 : 0);
}
