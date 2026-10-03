#ifndef _RELATION_GE_HEADER_INCLUDED_
#define _RELATION_GE_HEADER_INCLUDED_



#include "Relation.hpp"



class RelationGe : public Relation {
public:
    virtual std::size_t prcdn() const override { return 2; }



protected:
    virtual bool compute(long long, long long) const override;
};



#endif
