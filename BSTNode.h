#ifndef BST_NODE_H
#define BST_NODE_H

#include "Student.h"

/**
 * @struct BSTNode
 * @brief Node for Binary Search Tree indexing students by Student ID.
 */
struct BSTNode {
    Student student;
    BSTNode* left;
    BSTNode* right;

    explicit BSTNode(const Student& s) : student(s), left(nullptr), right(nullptr) {}
};

#endif // BST_NODE_H
