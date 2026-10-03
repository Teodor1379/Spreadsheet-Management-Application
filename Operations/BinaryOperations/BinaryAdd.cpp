#include "BinaryAdd.hpp"



Value BinaryAdd::compute(long long lhs, long long rhs) const {
    return Value::add(lhs, rhs);
}
