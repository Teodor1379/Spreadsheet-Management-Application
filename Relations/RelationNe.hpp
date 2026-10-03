#ifndef _RELATION_NE_HEADER_INCLUDED_
#define _RELATION_NE_HEADER_INCLUDED_



#include "Relation.hpp"



class RelationNe : public Relation {
public:
    virtual std::size_t prcdn() const override { return 1; }



protected:
    virtual bool compute(long long, long long) const override;
};



#endif
