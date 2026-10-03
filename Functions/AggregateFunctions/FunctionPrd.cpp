#include "FunctionPrd.hpp"



Value FunctionPrd::aggregate(const std::vector<Value>& values, std::size_t empties) const {
    if (AggregateFunction::failed(values)) {
        return Value::buildFailr();
    }

    if (empties > 0) {
        return Value::buildNumbr(0);
    }

    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i].value == 0) {
            return Value::buildNumbr(0);
        }
    }

    Value result = Value::buildNumbr(1);

    for (std::size_t i = 0; i < values.size(); ++i) {
        result = Value::mul(result.value, values[i].value);

        if (result.error) {
            break;
        }
    }

    return result;
}
