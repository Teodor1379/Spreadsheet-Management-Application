#include "Graph.hpp"



void Graph::setDependencies(const std::pair<std::size_t, std::size_t>& owner, const std::vector<std::pair<std::size_t, std::size_t>>& addresses, const std::vector<Area>& areas) {
    this->remDependencies(owner);

    Dependencies dependencies;

    std::unordered_set<std::pair<std::size_t, std::size_t>, Hash> unique;

    for (const std::pair<std::size_t, std::size_t>& address : addresses) {
        if (unique.insert(address).second) {
            dependencies.addrs.push_back(address);

            this->edges2[address].insert(owner);
        }
    }


    for (const Area& area : areas) {
        bool repeated = false;

        for (const Area& added : dependencies.areas) {
            repeated = repeated || (added.upper == area.upper && added.lower == area.lower);
        }

        if (repeated == false) {
            dependencies.areas.push_back(area);

            this->treeDS.insert(area, owner);
        }
    }

    if (dependencies.addrs.empty() == false || dependencies.areas.empty() == false) {
        this->edges1[owner] = dependencies;
    }
}

void Graph::remDependencies(const std::pair<std::size_t, std::size_t>& owner) {
    const std::unordered_map<std::pair<std::size_t, std::size_t>, Dependencies, Hash>::iterator iterator = this->edges1.find(owner);

    if (iterator == this->edges1.end()) {
        return;
    }

    for (const std::pair<std::size_t, std::size_t>& address : iterator->second.addrs) {
        std::unordered_set<std::pair<std::size_t, std::size_t>, Hash>& dependents = this->edges2[address];

        dependents.erase(owner);

        if (dependents.empty()) {
            this->edges2.erase(address);
        }
    }

    for (const Area& area : iterator->second.areas) {
        this->treeDS.remove(area, owner);
    }

    this->edges1.erase(iterator);
}



const std::vector<std::pair<std::size_t, std::size_t>>& Graph::getAddrs(const std::pair<std::size_t, std::size_t>& owner) const {
    static const std::vector<std::pair<std::size_t, std::size_t>> NONE;

    const std::unordered_map<std::pair<std::size_t, std::size_t>, Dependencies, Hash>::const_iterator iterator = this->edges1.find(owner);

    return iterator == this->edges1.end() ? NONE : iterator->second.addrs;
}

const std::vector<Area>& Graph::getAreas(const std::pair<std::size_t, std::size_t>& owner) const {
    static const std::vector<Area> NONE;

    const std::unordered_map<std::pair<std::size_t, std::size_t>, Dependencies, Hash>::const_iterator iterator = this->edges1.find(owner);

    return iterator == this->edges1.end() ? NONE : iterator->second.areas;
}

std::vector<std::pair<std::size_t, std::size_t>> Graph::getDepnd(const std::pair<std::size_t, std::size_t>& cell) const {

    std::vector<std::pair<std::size_t, std::size_t>> result;

    std::unordered_set<std::pair<std::size_t, std::size_t>, Hash> unique;

    const std::unordered_map<std::pair<std::size_t, std::size_t>, std::unordered_set<std::pair<std::size_t, std::size_t>, Hash>, Hash>::const_iterator iterator = this->edges2.find(cell);

    if (iterator != this->edges2.end()) {
        for (const std::pair<std::size_t, std::size_t>& dependent : iterator->second) {
            if (unique.insert(dependent).second) {
                result.push_back(dependent);
            }
        }
    }

    std::vector<std::pair<std::size_t, std::size_t>> owners;

    this->treeDS.query(cell, owners);

    for (const std::pair<std::size_t, std::size_t>& owner : owners) {
        if (unique.insert(owner).second) {
            result.push_back(owner);
        }
    }

    return result;
}



void Graph::sort(const std::vector<std::pair<std::size_t, std::size_t>>& sources, std::vector<std::pair<std::size_t, std::size_t>>& ordered, std::vector<std::pair<std::size_t, std::size_t>>& cyclic) const {

    std::unordered_map<std::pair<std::size_t, std::size_t>, std::size_t, Hash>                                          degrees;
    std::unordered_map<std::pair<std::size_t, std::size_t>, std::vector<std::pair<std::size_t, std::size_t>>, Hash>     edges;

    std::queue<std::pair<std::size_t, std::size_t>> queue;

    for (const std::pair<std::size_t, std::size_t>& source : sources) {
        if (degrees.emplace(source, 0).second) {
            queue.push(source);
        }
    }

    while (queue.empty() == false) {
        const std::pair<std::size_t, std::size_t> cell = queue.front();

        queue.pop();

        std::vector<std::pair<std::size_t, std::size_t>>& targets = edges[cell];

        targets = this->getDepnd(cell);

        for (const std::pair<std::size_t, std::size_t>& target : targets) {
            const std::unordered_map<std::pair<std::size_t, std::size_t>, std::size_t, Hash>::iterator degree = degrees.find(target);

            if (degree == degrees.end()) {
                degrees.emplace(target, 1);

                queue.push(target);
            } else {
                ++degree->second;
            }
        }
    }


    for (const std::pair<const std::pair<std::size_t, std::size_t>, std::size_t>& entry : degrees) {
        if (entry.second == 0) {
            queue.push(entry.first);
        }
    }

    while (queue.empty() == false) {
        const std::pair<std::size_t, std::size_t> cell = queue.front();

        queue.pop();

        ordered.push_back(cell);

        for (const std::pair<std::size_t, std::size_t>& target : edges[cell]) {
            if (--degrees[target] == 0) {
                queue.push(target);
            }
        }
    }


    for (const std::pair<const std::pair<std::size_t, std::size_t>, std::size_t>& entry : degrees) {
        if (entry.second > 0) {
            cyclic.push_back(entry.first);
        }
    }
}
