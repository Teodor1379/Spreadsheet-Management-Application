#include "BinaryDiv.hpp"



Value BinaryDiv::compute(long long lhs, long long rhs) const {
    if (rhs == 0) {
        return Value::buildFailr();
    }

    if (lhs == LLONG_MIN && rhs == -1) {
        return Value::buildFailr();
    }

    return Value::buildNumbr(lhs / rhs);
}
