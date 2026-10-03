#include "UnaryPlus.hpp"



Value UnaryPlus::compute(long long ths) const {
    return Value::buildNumbr(+ths);
}
