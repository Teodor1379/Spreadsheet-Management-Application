#include "Relation.hpp"



Value Relation::apply(const Value& lhs, const Value& rhs) const {
    if (lhs.error || rhs.error) {
        return Value::buildFailr();
    }

    return Value::buildNumbr(this->compute(lhs.value, rhs.value) ? 1 : 0);
}
