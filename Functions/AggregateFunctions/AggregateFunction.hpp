#ifndef _AGGREGATE_FUNCTION_HEADER_INCLUDED_
#define _AGGREGATE_FUNCTION_HEADER_INCLUDED_



#include "../Function.hpp"


#include <cstddef>
#include <cstdlib>


#include <exception>
#include <stdexcept>


#include <utility>


#include <vector>



class AggregateFunction : public Function {
public:
    virtual std::size_t minimum()   const override { return 1;      }
    virtual std::size_t maximum()   const override { return 1;      }



public:
    virtual bool        areas()     const override { return true;   }



public:
    virtual Value apply     (const std::vector<Value>&  ) const override;
    virtual Value applyArea (const Table&, const Area&  ) const override;



protected:
    virtual Value aggregate(const std::vector<Value>&, std::size_t) const = 0;



protected:
    static bool failed(const std::vector<Value>&);
};



#endif
