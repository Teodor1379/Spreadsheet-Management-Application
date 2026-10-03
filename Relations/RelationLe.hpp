#ifndef _RELATION_LE_HEADER_INCLUDED_
#define _RELATION_LE_HEADER_INCLUDED_



#include "Relation.hpp"



class RelationLe : public Relation {
public:
    virtual std::size_t prcdn() const override { return 2; }



protected:
    virtual bool compute(long long, long long) const override;
};



#endif
