#ifndef _SEGMENT_TREE_HEADER_INCLUDED_
#define _SEGMENT_TREE_HEADER_INCLUDED_



#include "../Expressions/Value.hpp"


#include <cstddef>
#include <cstdlib>


#include <utility>


#include <vector>



class SegmentTree {
public:
    SegmentTree();

    SegmentTree(const   SegmentTree&    )           = delete;
    SegmentTree(        SegmentTree&&   ) noexcept          ;



public:
    ~SegmentTree();



public:
    SegmentTree& operator=(const    SegmentTree&    )           = delete;
    SegmentTree& operator=(         SegmentTree&&   ) noexcept          ;



public:
    void insert(const Area&, const std::pair<std::size_t, std::size_t>&);
    void remove(const Area&, const std::pair<std::size_t, std::size_t>&);



public:
    void query(const std::pair<std::size_t, std::size_t>&, std::vector<std::pair<std::size_t, std::size_t>>&) const;



private:
    struct ColNode {
        std::vector<std::pair<std::size_t, std::size_t>>    owners;

        ColNode* l;
        ColNode* r;
    };

    struct ColumnTree {
        ColNode*    root;
        std::size_t size;
    };

    struct RowNode {
        ColumnTree  tree;

        RowNode*    l;
        RowNode*    r;
    };



private:
    static void insertRow(RowNode*&, std::size_t, std::size_t, const Area&, const std::pair<std::size_t, std::size_t>&);
    static void removeRow(RowNode*&, std::size_t, std::size_t, const Area&, const std::pair<std::size_t, std::size_t>&);



private:
    static void insertColumn(ColumnTree&, std::size_t, std::size_t, const std::pair<std::size_t, std::size_t>&);



private:
    static void queryColumn(const ColumnTree&, std::size_t, std::vector<std::pair<std::size_t, std::size_t>>&);



private:
    static void insertColNode(ColNode*&, std::size_t, std::size_t, std::size_t, std::size_t, const std::pair<std::size_t, std::size_t>&);
    static void removeColNode(ColNode*&, std::size_t, std::size_t, std::size_t, std::size_t, const std::pair<std::size_t, std::size_t>&);



private:
    static void destroy(RowNode*);
    static void destroy(ColNode*);



private:
    static bool empty(const RowNode* node) { return node->tree.root == nullptr && node->l == nullptr && node->r == nullptr; }
    static bool empty(const ColNode* node) { return node->owners.empty()       && node->l == nullptr && node->r == nullptr; }



private:
    RowNode*    root;
    std::size_t size;
};



#endif
