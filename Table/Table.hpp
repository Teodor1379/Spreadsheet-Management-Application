#ifndef _TABLE_HEADER_INCLUDED_
#define _TABLE_HEADER_INCLUDED_



#include "../Expressions/Value.hpp"


#include "../Library/Graph.hpp"


#include <cstddef>
#include <cstdlib>


#include <ostream>


#include <exception>
#include <stdexcept>


#include <algorithm>


#include <functional>


#include <utility>


#include <string>
#include <vector>

#include <map>
#include <set>



struct Cell {
    std::string expression;
    Value       value;
    bool        cyclic;
};



class Table {
public:
    Table();



public:
    void setCell (std::size_t, std::size_t, const std::string&);
    void loadCell(std::size_t, std::size_t, const std::string&);



public:
    void recalculate();



public:
    inline void setDimensions(std::size_t rows, std::size_t cols) { this->rows = rows; this->cols = cols; }



public:
    std::string getCellVal (std::size_t, std::size_t) const;
    std::string getCellExpr(std::size_t, std::size_t) const;



public:
    const Cell* getCell(std::size_t, std::size_t) const;



public:
    inline std::size_t getRows() const { return this->rows; }
    inline std::size_t getCols() const { return this->cols; }



public:
    inline const std::map<std::pair<std::size_t, std::size_t>, Cell>& getCells() const { return this->cells; }



public:
    void forEachInArea(const Area&, const std::function<void(const std::pair<std::size_t, std::size_t>&, const Cell&)>&) const;



public:
    inline void printTableVal   (std::ostream& stream                                                                                                    ) const { this->printArea(stream, this->getArea(),        true ); }
    inline void printTableExpr  (std::ostream& stream                                                                                                    ) const { this->printArea(stream, this->getArea(),        false); }
    inline void printAreaVal    (std::ostream& stream, const std::pair<std::size_t, std::size_t>& upper, const std::pair<std::size_t, std::size_t>& lower) const { this->printArea(stream, Area{ upper, lower },   true ); }
    inline void printAreaExpr   (std::ostream& stream, const std::pair<std::size_t, std::size_t>& upper, const std::pair<std::size_t, std::size_t>& lower) const { this->printArea(stream, Area{ upper, lower },   false); }



public:
    static std::string formatAddress(const std::pair<std::size_t, std::size_t>& address) { return "R" + std::to_string(address.first) + "C" + std::to_string(address.second); }



private:
    void assign(std::size_t, std::size_t, const std::string&);



private:
    void recalculate(const std::vector<std::pair<std::size_t, std::size_t>>&    );
    void refresh    (const std::pair<std::size_t, std::size_t>&                 );



private:
    bool dependsOnCycle(const std::pair<std::size_t, std::size_t>&) const;



private:
    inline Area getArea() const { return Area{ std::make_pair(1, 1), std::make_pair(this->rows, this->cols) }; }



private:
    void printArea(std::ostream&, const Area&, bool) const;



private:
    void printSubtable(std::ostream&, const std::vector<std::size_t>&, const std::vector<std::size_t>&, const std::vector<std::size_t>&, std::size_t, std::size_t, std::size_t, bool) const;



private:
    static std::string formatValue  (const Cell& cell                       ) { return cell.value.error ? std::string("#ERROR") : std::to_string(cell.value.value); }
    static std::string pad          (const std::string&, std::size_t, bool  );



private:
    static const std::size_t SCREEN_WIDTH   =   80;
    static const std::size_t SEPARATOR      =    3;



private:
    std::map<std::pair<std::size_t, std::size_t>, Cell> cells;
    Graph                                               graph;
    std::size_t                                         rows;
    std::size_t                                         cols;
};



#endif
