//
// Created by aldin on 26/05/2025.
//

#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H
#include <fstream>
#include <string>
#include <vector>
#include "Entry.h"
#include "Node.h"

class BinarySearchTree {
public:
    BinarySearchTree();
    ~BinarySearchTree();
    std::vector<Entry> get(std::string searchable_name);
    void put(std::string searchable_name, Entry entry);
    void inorder_sort(const std::string& file_path);
    // Add any additional public methods required for binary search trees to work

private:
    Node* root;

    Node* insert(Node* node, const std::string& key, const Entry& entry);
    Node* find(Node* node, const std::string& key, int& edges) const;
    void inorder(Node* node, std::ofstream& out) const;
    void destroy(Node* node);
};

#endif //BINARYSEARCHTREE_H