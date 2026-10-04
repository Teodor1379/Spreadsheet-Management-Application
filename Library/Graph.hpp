#ifndef _GRAPH_HEADER_INCLUDED_
#define _GRAPH_HEADER_INCLUDED_



#include "SegmentTree.hpp"


#include "../Expressions/Value.hpp"


#include <cstddef>
#include <cstdlib>


#include <functional>


#include <utility>


#include <queue>

#include <vector>

#include <unordered_map>
#include <unordered_set>



class Graph {
public:
    struct Hash {
        std::size_t operator()(const std::pair<std::size_t, std::size_t>& key) const { return std::hash<unsigned long long>()((static_cast<unsigned long long>(key.first) << 32) | key.second); }
    };



public:
    void setDependencies(const std::pair<std::size_t, std::size_t>&, const std::vector<std::pair<std::size_t, std::size_t>>&, const std::vector<Area>&  );
    void remDependencies(const std::pair<std::size_t, std::size_t>&                                                                                     );



public:
    const std::vector<std::pair<std::size_t, std::size_t>>& getAddrs(const std::pair<std::size_t, std::size_t>&) const;
    const std::vector<Area>&                                getAreas(const std::pair<std::size_t, std::size_t>&) const;
    std::vector<std::pair<std::size_t, std::size_t>>        getDepnd(const std::pair<std::size_t, std::size_t>&) const;



public:
    void sort(const std::vector<std::pair<std::size_t, std::size_t>>&, std::vector<std::pair<std::size_t, std::size_t>>&, std::vector<std::pair<std::size_t, std::size_t>>&) const;



private:
    struct Dependencies {
        std::vector<std::pair<std::size_t, std::size_t>>    addrs;
        std::vector<Area>                                   areas;
    };



private:
    std::unordered_map<std::pair<std::size_t, std::size_t>, Dependencies, Hash>                                                     edges1;
    std::unordered_map<std::pair<std::size_t, std::size_t>, std::unordered_set<std::pair<std::size_t, std::size_t>, Hash>, Hash>    edges2;
    SegmentTree                                                                                                                     treeDS;
};



#endif
