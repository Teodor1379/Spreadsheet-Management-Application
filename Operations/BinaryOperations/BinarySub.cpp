#include "BinarySub.hpp"



Value BinarySub::compute(long long lhs, long long rhs) const {
    return Value::sub(lhs, rhs);
}
