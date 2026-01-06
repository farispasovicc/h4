//
// Created by aldin on 16/06/2025.
//

#ifndef NODE_H
#define NODE_H
#include <string>
#include <vector>
#include "Entry.h"

struct Node {
    std::string key;
    std::vector<Entry> values;
    Node* left;
    Node* right;

    explicit Node(const std::string& k, const Entry& entry)
        : key(k), values{entry}, left(nullptr), right(nullptr) {}
};

#endif //NODE_H