#include "FunctionCnt.hpp"



Value FunctionCnt::aggregate(const std::vector<Value>& values, std::size_t) const {
    return Value::buildNumbr(static_cast<long long>(values.size()));
}
