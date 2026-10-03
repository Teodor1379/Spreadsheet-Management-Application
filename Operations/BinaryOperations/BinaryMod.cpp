#include "BinaryMod.hpp"



Value BinaryMod::compute(long long lhs, long long rhs) const {
    if (rhs == 0) {
        return Value::buildFailr();
    }

    if (rhs == -1) {
        return Value::buildNumbr(0);
    }

    return Value::buildNumbr(lhs % rhs);
}
