#include "CsvFormat.hpp"

#include "../Utilities/Text.hpp"



void CsvFormat::save(std::ostream& stream, const Table& table) {

    std::size_t row = 1;
    std::size_t col = 1;

    for (const std::pair<const std::pair<std::size_t, std::size_t>, Cell>& entry : table.getCells()) {
        while (row < entry.first.first) {
            stream << '\n';

            ++row;

            col = 1;
        }

        while (col < entry.first.second) {
            stream << CsvFormat::SEPARATOR;

            ++col;
        }

        stream << entry.second.expression;
    }

    if (table.getCells().empty() == false) {
        stream << '\n';
    }
}

void CsvFormat::load(std::istream& stream, Table& table) {
    std::size_t rows = 0;
    std::size_t cols = 0;

    std::string line;

    while (std::getline(stream, line)) {
        ++rows;

        if (line.empty() == false && line.back() == '\r') {
            line.pop_back();
        }


        if (rows == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }

        if (line.empty()) {
            continue;
        }

        std::size_t col     =   0;
        std::size_t begin   =   0;

        while (true) {
            const std::size_t end = line.find(CsvFormat::SEPARATOR, begin);

            ++col;

            const std::string expression = Text::trim(line.substr(begin, end == std::string::npos ? std::string::npos : end - begin));

            if (expression.empty() == false) {
                try {
                    table.loadCell(rows, col, expression);
                } catch (std::exception& exception) {
                    throw std::invalid_argument("Line " + std::to_string(rows) + ", Column " + std::to_string(col) + ": " + exception.what());
                }
            }

            if (end == std::string::npos) {
                break;
            }

            begin = end + 1;
        }

        if (cols < col) {
            cols = col;
        }
    }

    if (stream.bad()) {
        throw std::runtime_error("The file could not be read. Check that the path is a file and not a directory!");
    }


    table.recalculate();

    table.setDimensions(rows, cols);
}
