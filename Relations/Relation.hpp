#ifndef _RELATION_HEADER_INCLUDED_
#define _RELATION_HEADER_INCLUDED_



#include "../Expressions/Value.hpp"


#include <cstddef>
#include <cstdlib>



class Relation {
public:
    virtual ~Relation() = default;



public:
    virtual std::size_t prcdn() const = 0;
    virtual std::size_t assoc() const       { return 1; }



public:
    Value apply(const Value&, const Value&) const;



protected:
    virtual bool compute(long long, long long) const = 0;
};



#endif
