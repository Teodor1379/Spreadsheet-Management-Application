#include "BinaryOperation.hpp"



Value BinaryOperation::apply(const Value&) const {
    throw std::logic_error("Invalid Application of Binary Operation!");
}

Value BinaryOperation::apply(const Value& lhs, const Value& rhs) const {
    if (lhs.error || rhs.error) {
        return Value::buildFailr();
    }

    return this->compute(lhs.value, rhs.value);
}
