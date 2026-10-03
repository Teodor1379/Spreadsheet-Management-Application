#include "UnaryMinus.hpp"



Value UnaryMinus::compute(long long ths) const {
    if (ths == LLONG_MIN) {
        return Value::buildFailr();
    }

    return Value::buildNumbr(-ths);
}
