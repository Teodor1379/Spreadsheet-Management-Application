#include "BinaryMul.hpp"



Value BinaryMul::compute(long long lhs, long long rhs) const {
    return Value::mul(lhs, rhs);
}
