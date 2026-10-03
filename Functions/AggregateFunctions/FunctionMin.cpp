#include "FunctionMin.hpp"



Value FunctionMin::aggregate(const std::vector<Value>& values, std::size_t empties) const {
    if (AggregateFunction::failed(values)) {
        return Value::buildFailr();
    }

    long long result = LLONG_MAX;

    if (empties > 0 && 0 < result) {
        result = 0;
    }

    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i].value < result) {
            result = values[i].value;
        }
    }

    return Value::buildNumbr(result);
}
