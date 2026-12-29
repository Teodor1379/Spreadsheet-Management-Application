#ifndef _CSV_FORMAT_HEADER_INCLUDED_
#define _CSV_FORMAT_HEADER_INCLUDED_



#include "Table.hpp"

#include <cstddef>


#include <istream>
#include <ostream>


#include <exception>
#include <stdexcept>


#include <string>



class CsvFormat {
public:
    CsvFormat() = delete;



public:
    static void save(std::ostream&, const   Table&);
    static void load(std::istream&,         Table&);



private:
    static const char SEPARATOR = ';';
};



#endif
