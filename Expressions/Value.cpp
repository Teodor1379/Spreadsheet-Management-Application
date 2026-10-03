#include "Value.hpp"



Value Value::add(long long lhs, long long rhs) {
    if (
        (rhs > 0 && lhs > LLONG_MAX - rhs) ||
        (rhs < 0 && lhs < LLONG_MIN - rhs)
    ) {
        return Value::buildFailr();
    }

    return Value::buildNumbr(lhs + rhs);
}

Value Value::sub(long long lhs, long long rhs) {
    if (
        (rhs < 0 && lhs > LLONG_MAX + rhs) ||
        (rhs > 0 && lhs < LLONG_MIN + rhs)
    ) {
        return Value::buildFailr();
    }

    return Value::buildNumbr(lhs - rhs);
}

Value Value::mul(long long lhs, long long rhs) {
    if (lhs == 0 || rhs == 0) {
        return Value::buildNumbr(0);
    }

    bool overflow = false;

    if (lhs > 0 && rhs > 0) { overflow = (lhs > LLONG_MAX / rhs); }
    if (lhs > 0 && rhs < 0) { overflow = (rhs < LLONG_MIN / lhs); }
    if (lhs < 0 && rhs > 0) { overflow = (lhs < LLONG_MIN / rhs); }
    if (lhs < 0 && rhs < 0) { overflow = (rhs < LLONG_MAX / lhs); }

    return overflow ? Value::buildFailr() : Value::buildNumbr(lhs * rhs);
}
