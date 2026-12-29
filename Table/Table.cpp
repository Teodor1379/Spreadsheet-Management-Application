#include "Table.hpp"

#include "../Expressions/Evaluator.hpp"

#include "../Utilities/Text.hpp"



Table::Table() {
    this->rows  =   0;
    this->cols  =   0;
}



void Table::setCell(std::size_t row, std::size_t col, const std::string& expression) {
    this->assign(row, col, expression);

    this->recalculate(std::vector<std::pair<std::size_t, std::size_t>>{ std::make_pair(row, col) });
}

void Table::loadCell(std::size_t row, std::size_t col, const std::string& expression) {
    this->assign(row, col, expression);
}



void Table::recalculate() {
    std::vector<std::pair<std::size_t, std::size_t>> sources;

    for (const std::pair<const std::pair<std::size_t, std::size_t>, Cell>& entry : this->cells) {
        sources.push_back(entry.first);
    }

    this->recalculate(sources);
}



std::string Table::getCellVal(std::size_t row, std::size_t col) const {
    const std::map<std::pair<std::size_t, std::size_t>, Cell>::const_iterator iterator = this->cells.find(std::make_pair(row, col));

    return iterator == this->cells.end() ? std::string() : Table::formatValue(iterator->second);
}

std::string Table::getCellExpr(std::size_t row, std::size_t col) const {
    const std::map<std::pair<std::size_t, std::size_t>, Cell>::const_iterator iterator = this->cells.find(std::make_pair(row, col));

    return iterator == this->cells.end() ? std::string() : iterator->second.expression;
}



const Cell* Table::getCell(std::size_t row, std::size_t col) const {
    const std::map<std::pair<std::size_t, std::size_t>, Cell>::const_iterator iterator = this->cells.find(std::make_pair(row, col));

    return iterator == this->cells.end() ? nullptr : &iterator->second;
}



void Table::forEachInArea(const Area& area, const std::function<void(const std::pair<std::size_t, std::size_t>&, const Cell&)>& function) const {

    if (area.upper.first > area.lower.first || area.upper.second > area.lower.second) {
        return;
    }

    std::map<std::pair<std::size_t, std::size_t>, Cell>::const_iterator iterator = this->cells.lower_bound(area.upper);

    while (iterator != this->cells.end() && iterator->first.first <= area.lower.first) {
        const std::pair<std::size_t, std::size_t>& key = iterator->first;

        if (key.second < area.upper.second) {
            iterator = this->cells.lower_bound(std::make_pair(key.first, area.upper.second));
        } else if (key.second > area.lower.second) {
            iterator = this->cells.lower_bound(std::make_pair(key.first + 1, area.upper.second));
        } else {
            function(key, iterator->second);

            ++iterator;
        }
    }
}



void Table::assign(std::size_t row, std::size_t col, const std::string& expression) {

    const std::pair<std::size_t, std::size_t> key = std::make_pair(row, col);

    if (Text::trim(expression).empty()) {
        this->cells.erase(key);

        this->graph.remDependencies(key);
    } else {
        Evaluator evaluator(expression, *this, row, col);

        const Value value = evaluator.evaluate();

        this->graph.setDependencies(key, evaluator.getAddrs(), evaluator.getAreas());

        this->cells[key] = Cell{ expression, value, false };
    }

    if (this->rows < row) { this->rows = row; }
    if (this->cols < col) { this->cols = col; }
}



void Table::recalculate(const std::vector<std::pair<std::size_t, std::size_t>>& sources) {
    std::vector<std::pair<std::size_t, std::size_t>> ordered;
    std::vector<std::pair<std::size_t, std::size_t>> cyclic;

    this->graph.sort(sources, ordered, cyclic);

    for (const std::pair<std::size_t, std::size_t>& key : ordered) {
        this->refresh(key);
    }

    for (const std::pair<std::size_t, std::size_t>& key : cyclic) {
        const std::map<std::pair<std::size_t, std::size_t>, Cell>::iterator iterator = this->cells.find(key);

        if (iterator != this->cells.end()) {
            iterator->second.value  =   Value::buildFailr();
            iterator->second.cyclic =   true;
        }
    }
}



void Table::refresh(const std::pair<std::size_t, std::size_t>& key) {

    const std::map<std::pair<std::size_t, std::size_t>, Cell>::iterator iterator = this->cells.find(key);

    if (iterator == this->cells.end()) {
        return;
    }


    Cell& cell = iterator->second;

    cell.cyclic = this->dependsOnCycle(key);

    if (cell.cyclic) {
        cell.value = Value::buildFailr();
    } else {
        Evaluator evaluator(cell.expression, *this, key.first, key.second);

        cell.value = evaluator.evaluate();
    }
}



bool Table::dependsOnCycle(const std::pair<std::size_t, std::size_t>& key) const {
    for (const std::pair<std::size_t, std::size_t>& address : this->graph.getAddrs(key)) {
        const Cell* cell = this->getCell(address.first, address.second);

        if (cell != nullptr && cell->cyclic) {
            return true;
        }
    }

    bool cyclic = false;

    for (const Area& area : this->graph.getAreas(key)) {
        this->forEachInArea(area, [&cyclic](const std::pair<std::size_t, std::size_t>&, const Cell& cell) {
            cyclic = cyclic || cell.cyclic;
        });

        if (cyclic) {
            return true;
        }
    }

    return false;
}



void Table::printArea(std::ostream& stream, const Area& area, bool value) const {

    std::vector<std::size_t>    rows;
    std::set<std::size_t>       columns;

    this->forEachInArea(area, [&rows, &columns](const std::pair<std::size_t, std::size_t>& key, const Cell&) {
        if (rows.empty() || rows.back() != key.first) {
            rows.push_back(key.first);
        }

        columns.insert(key.second);
    });

    if (rows.empty()) {
        stream << "There are no non-empty cells to print!" << std::endl;

        return;
    }

    const std::vector<std::size_t> cols(columns.begin(), columns.end());

    std::size_t label = 0;

    for (std::size_t row : rows) {
        const std::size_t length = std::to_string(row).size() + 1;

        if (label < length) { label = length; }
    }

    std::vector<std::size_t> widths(cols.size());

    for (std::size_t i = 0; i < cols.size(); ++i) {
        widths[i] = std::to_string(cols[i]).size() + 1;
    }

    this->forEachInArea(area, [&cols, &widths, value](const std::pair<std::size_t, std::size_t>& key, const Cell& cell) {
        const std::size_t index     =   std::lower_bound(cols.begin(), cols.end(), key.second) - cols.begin();
        const std::size_t length    =   (value ? Table::formatValue(cell) : cell.expression).size();

        if (widths[index] < length) { widths[index] = length; }
    });


    std::size_t begin = 0;

    while (begin < cols.size()) {
        std::size_t width   =   label + Table::SEPARATOR + widths[begin];
        std::size_t end     =   begin + 1;

        while (end < cols.size() && width + Table::SEPARATOR + widths[end] <= Table::SCREEN_WIDTH) {
            width += Table::SEPARATOR + widths[end];

            ++end;
        }

        if (begin > 0) {
            stream << '\n';
        }

        this->printSubtable(stream, rows, cols, widths, label, begin, end, value);

        begin = end;
    }

    stream.flush();
}



void Table::printSubtable(std::ostream& stream, const std::vector<std::size_t>& rows, const std::vector<std::size_t>& cols, const std::vector<std::size_t>& widths, std::size_t label, std::size_t begin, std::size_t end, bool value) const {
    stream << std::string(label, ' ');

    for (std::size_t i = begin; i < end; ++i) {
        stream << " | " << Table::pad("C" + std::to_string(cols[i]), widths[i], false);
    }

    stream << '\n';


    for (std::size_t row : rows) {
        stream << Table::pad("R" + std::to_string(row), label, false);

        std::map<std::pair<std::size_t, std::size_t>, Cell>::const_iterator iterator = this->cells.lower_bound(std::make_pair(row, cols[begin]));

        for (std::size_t i = begin; i < end; ++i) {
            while (iterator != this->cells.end() && iterator->first.first == row && iterator->first.second < cols[i]) {
                ++iterator;
            }

            std::string text;

            if (iterator != this->cells.end() && iterator->first.first == row && iterator->first.second == cols[i]) {
                text = value ? Table::formatValue(iterator->second) : iterator->second.expression;
            }

            stream << " | " << Table::pad(text, widths[i], value);
        }

        stream << '\n';
    }
}



std::string Table::pad(const std::string& text, std::size_t width, bool right) {
    if (text.size() >= width) {
        return text;
    }

    const std::string spaces(width - text.size(), ' ');

    return right ? spaces + text : text + spaces;
}
