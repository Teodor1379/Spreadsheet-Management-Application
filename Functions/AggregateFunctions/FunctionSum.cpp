#include "FunctionSum.hpp"



Value FunctionSum::aggregate(const std::vector<Value>& values, std::size_t) const {
    if (AggregateFunction::failed(values)) {
        return Value::buildFailr();
    }

    Value result = Value::buildNumbr(0);

    for (std::size_t i = 0; i < values.size(); ++i) {
        result = Value::add(result.value, values[i].value);

        if (result.error) {
            break;
        }
    }

    return result;
}
