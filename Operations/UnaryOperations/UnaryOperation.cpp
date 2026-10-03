#include "UnaryOperation.hpp"



Value UnaryOperation::apply(const Value& ths) const {
    if (ths.error) {
        return Value::buildFailr();
    }

    return this->compute(ths.value);
}

Value UnaryOperation::apply(const Value&, const Value&) const {
    throw std::logic_error("Invalid Application of Unary Operation!");
}
