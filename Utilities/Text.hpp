#ifndef _TEXT_HEADER_INCLUDED_
#define _TEXT_HEADER_INCLUDED_



#include <cctype>

#include <cstddef>
#include <cstdlib>


#include <string>



class Text {
public:
    Text() = delete;



public:
    static std::string toLower(const std::string&);
    static std::string toUpper(const std::string&);



public:
    static std::string trim(const std::string&);
};



#endif
