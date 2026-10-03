#include "FunctionIf.hpp"



bool FunctionIf::evaluates(const std::vector<Value>& arguments, std::size_t index) const {
    if (index == 0) {
        return true;
    }

    const Value& condition = arguments[0];

    if (condition.error) {
        return false;
    }

    return (index == 1) ? (condition.value != 0) : (condition.value == 0);
}



Value FunctionIf::apply(const std::vector<Value>& arguments) const {
    const Value& condition = arguments[0];

    if (condition.error) {
        return Value::buildFailr();
    }

    Value result = (condition.value != 0) ? arguments[1] : arguments[2];

    result.empty = false;

    return result;
}
