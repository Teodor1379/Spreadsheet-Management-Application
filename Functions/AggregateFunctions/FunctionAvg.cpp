#include "FunctionAvg.hpp"



Value FunctionAvg::aggregate(const std::vector<Value>& values, std::size_t) const {
    if (AggregateFunction::failed(values)) {
        return Value::buildFailr();
    }

    if (values.empty()) {
        return Value::buildNumbr(0);
    }

    Value sum = Value::buildNumbr(0);

    for (std::size_t i = 0; i < values.size(); ++i) {
        sum = Value::add(sum.value, values[i].value);

        if (sum.error) {
            return sum;
        }
    }

    return Value::buildNumbr(sum.value / static_cast<long long>(values.size()));
}
