#include "AggregateFunction.hpp"


#include "../../Table/Table.hpp"



Value AggregateFunction::apply(const std::vector<Value>&) const {
    throw std::logic_error("Invalid Value Application of Aggregate Function!");
}



Value AggregateFunction::applyArea(const Table& table, const Area& area) const {
    std::vector<Value> values;

    table.forEachInArea(area, [&values](const std::pair<std::size_t, std::size_t>&, const Cell& cell) {
        values.push_back(cell.value);
    });

    const std::size_t rows      =   area.lower.first    -   area.upper.first    +   1;
    const std::size_t cols      =   area.lower.second   -   area.upper.second   +   1;

    return this->aggregate(values, rows * cols - values.size());
}



bool AggregateFunction::failed(const std::vector<Value>& values) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i].error) {
            return true;
        }
    }

    return false;
}
