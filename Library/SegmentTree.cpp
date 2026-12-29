#include "SegmentTree.hpp"



SegmentTree::SegmentTree() {
    this->root  =   nullptr ;
    this->size  =   1       ;
}

SegmentTree::SegmentTree(SegmentTree&& instance) noexcept {
    this->root  =   instance.root;
    this->size  =   instance.size;

    instance.root   =   nullptr ;
    instance.size   =   1       ;
}



SegmentTree::~SegmentTree() {
    SegmentTree::destroy(this->root);

    this->root = nullptr;
}



SegmentTree& SegmentTree::operator=(SegmentTree&& instance) noexcept {
    if (this != &instance) {
        SegmentTree::destroy(this->root);

        this->root  =   instance.root;
        this->size  =   instance.size;

        instance.root   =   nullptr ;
        instance.size   =   1       ;
    }

    return *this;
}



void SegmentTree::insert(const Area& area, const std::pair<std::size_t, std::size_t>& owner) {
    while (this->size < area.lower.first) {
        if (this->root != nullptr) {
            this->root = new RowNode{ ColumnTree{ nullptr, 1 }, this->root, nullptr };
        }

        this->size *= 2;
    }

    SegmentTree::insertRow(this->root, 1, this->size, area, owner);
}

void SegmentTree::remove(const Area& area, const std::pair<std::size_t, std::size_t>& owner) {
    if (area.lower.first > this->size) {
        return;
    }

    SegmentTree::removeRow(this->root, 1, this->size, area, owner);
}



void SegmentTree::query(const std::pair<std::size_t, std::size_t>& cell, std::vector<std::pair<std::size_t, std::size_t>>& result) const {
    if (cell.first > this->size) {
        return;
    }

    const RowNode* node = this->root;

    std::size_t lo = 1;
    std::size_t hi = this->size;

    while (node != nullptr) {
        SegmentTree::queryColumn(node->tree, cell.second, result);

        const std::size_t mid = lo + (hi - lo) / 2;

        if (cell.first <= mid) {
            node    =   node->l;
            hi      =   mid         ;
        } else {
            node    =   node->r;
            lo      =   mid + 1     ;
        }
    }
}



void SegmentTree::insertRow(RowNode*& node, std::size_t lo, std::size_t hi, const Area& area, const std::pair<std::size_t, std::size_t>& owner) {
    if (node == nullptr) {
        node = new RowNode{ ColumnTree{ nullptr, 1 }, nullptr, nullptr };
    }

    if (area.upper.first <= lo && hi <= area.lower.first) {
        SegmentTree::insertColumn(node->tree, area.upper.second, area.lower.second, owner);

        return;
    }

    const std::size_t mid = lo + (hi - lo) / 2;

    if (area.upper.first <= mid) {
        SegmentTree::insertRow(node->l, lo,         mid,    area, owner);
    }

    if (area.lower.first > mid) {
        SegmentTree::insertRow(node->r, mid + 1,    hi,     area, owner);
    }
}

void SegmentTree::removeRow(RowNode*& node, std::size_t lo, std::size_t hi, const Area& area, const std::pair<std::size_t, std::size_t>& owner) {
    if (node == nullptr) {
        return;
    }

    if (area.upper.first <= lo && hi <= area.lower.first) {
        if (area.lower.second <= node->tree.size) {
            SegmentTree::removeColNode(node->tree.root, 1, node->tree.size, area.upper.second, area.lower.second, owner);
        }
    } else {
        const std::size_t mid = lo + (hi - lo) / 2;

        if (area.upper.first <= mid) {
            SegmentTree::removeRow(node->l, lo,         mid,    area, owner);
        }

        if (area.lower.first > mid) {
            SegmentTree::removeRow(node->r, mid + 1,    hi,     area, owner);
        }
    }

    if (SegmentTree::empty(node)) {
        delete node;

        node = nullptr;
    }
}



void SegmentTree::insertColumn(ColumnTree& tree, std::size_t a, std::size_t b, const std::pair<std::size_t, std::size_t>& owner) {
    while (tree.size < b) {
        if (tree.root != nullptr) {
            tree.root = new ColNode{ std::vector<std::pair<std::size_t, std::size_t>>(), tree.root, nullptr };
        }

        tree.size *= 2;
    }

    SegmentTree::insertColNode(tree.root, 1, tree.size, a, b, owner);
}



void SegmentTree::queryColumn(const ColumnTree& tree, std::size_t col, std::vector<std::pair<std::size_t, std::size_t>>& result) {
    if (col > tree.size) {
        return;
    }

    const ColNode* node = tree.root;

    std::size_t lo = 1;
    std::size_t hi = tree.size;

    while (node != nullptr) {
        result.insert(result.end(), node->owners.begin(), node->owners.end());

        const std::size_t mid = lo + (hi - lo) / 2;

        if (col <= mid) {
            node    =   node->l;
            hi      =   mid         ;
        } else {
            node    =   node->r;
            lo      =   mid + 1     ;
        }
    }
}



void SegmentTree::insertColNode(ColNode*& node, std::size_t lo, std::size_t hi, std::size_t a, std::size_t b, const std::pair<std::size_t, std::size_t>& owner) {
    if (node == nullptr) {
        node = new ColNode{ std::vector<std::pair<std::size_t, std::size_t>>(), nullptr, nullptr };
    }

    if (a <= lo && hi <= b) {
        node->owners.push_back(owner);

        return;
    }

    const std::size_t mid = lo + (hi - lo) / 2;

    if (a <= mid) {
        SegmentTree::insertColNode(node->l, lo,         mid,    a, b, owner);
    }

    if (b > mid) {
        SegmentTree::insertColNode(node->r, mid + 1,    hi,     a, b, owner);
    }
}

void SegmentTree::removeColNode(ColNode*& node, std::size_t lo, std::size_t hi, std::size_t a, std::size_t b, const std::pair<std::size_t, std::size_t>& owner) {
    if (node == nullptr) {
        return;
    }

    if (a <= lo && hi <= b) {
        for (std::size_t i = 0; i < node->owners.size(); ++i) {
            if (node->owners[i] == owner) {
                node->owners[i] = node->owners.back();

                node->owners.pop_back();

                break;
            }
        }
    } else {
        const std::size_t mid = lo + (hi - lo) / 2;

        if (a <= mid) {
            SegmentTree::removeColNode(node->l, lo,         mid,    a, b, owner);
        }

        if (b > mid) {
            SegmentTree::removeColNode(node->r, mid + 1,    hi,     a, b, owner);
        }
    }

    if (SegmentTree::empty(node)) {
        delete node;

        node = nullptr;
    }
}



void SegmentTree::destroy(RowNode* node) {
    if (node == nullptr) {
        return;
    }

    SegmentTree::destroy(node->l);
    SegmentTree::destroy(node->r);
    SegmentTree::destroy(node->tree.root);

    delete node;
}

void SegmentTree::destroy(ColNode* node) {
    if (node == nullptr) {
        return;
    }

    SegmentTree::destroy(node->l);
    SegmentTree::destroy(node->r);

    delete node;
}
