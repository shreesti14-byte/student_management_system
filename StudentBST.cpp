#include "StudentBST.h"
#include <iostream>

StudentBST::StudentBST() : root(nullptr) {}

StudentBST::~StudentBST() {
    clear();
}

void StudentBST::destroyTree(BSTNode* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

void StudentBST::clear() {
    destroyTree(root);
    root = nullptr;
}

bool StudentBST::isEmpty() const {
    return root == nullptr;
}

BSTNode* StudentBST::insertHelper(BSTNode* node, const Student& s) {
    if (node == nullptr) {
        return new BSTNode(s);
    }
    if (s.getStudentId() < node->student.getStudentId()) {
        node->left = insertHelper(node->left, s);
    } else if (s.getStudentId() > node->student.getStudentId()) {
        node->right = insertHelper(node->right, s);
    } else {
        // ID already exists, update data
        node->student = s;
    }
    return node;
}

void StudentBST::insert(const Student& s) {
    root = insertHelper(root, s);
}

/**
 * @brief Manual BST Search Algorithm - O(log N) Average Time Complexity
 * Searches for a student by ID in the Binary Search Tree.
 */
Student* StudentBST::searchHelper(BSTNode* node, const std::string& studentId) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (studentId == node->student.getStudentId()) {
        return &(node->student);
    }
    if (studentId < node->student.getStudentId()) {
        return searchHelper(node->left, studentId);
    } else {
        return searchHelper(node->right, studentId);
    }
}

Student* StudentBST::search(const std::string& studentId) const {
    return searchHelper(root, studentId);
}

BSTNode* StudentBST::findMin(BSTNode* node) const {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

BSTNode* StudentBST::removeHelper(BSTNode* node, const std::string& studentId, bool& found) {
    if (node == nullptr) {
        found = false;
        return nullptr;
    }

    if (studentId < node->student.getStudentId()) {
        node->left = removeHelper(node->left, studentId, found);
    } else if (studentId > node->student.getStudentId()) {
        node->right = removeHelper(node->right, studentId, found);
    } else {
        // Node found
        found = true;
        // Case 1: No child or 1 child
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        // Case 2: Two children -> find in-order successor (min in right subtree)
        BSTNode* temp = findMin(node->right);
        node->student = temp->student;
        node->right = removeHelper(node->right, temp->student.getStudentId(), found);
    }
    return node;
}

bool StudentBST::remove(const std::string& studentId) {
    bool found = false;
    root = removeHelper(root, studentId, found);
    return found;
}

void StudentBST::inorderHelper(BSTNode* node, std::vector<Student>& result) const {
    if (node != nullptr) {
        inorderHelper(node->left, result);
        result.push_back(node->student);
        inorderHelper(node->right, result);
    }
}

std::vector<Student> StudentBST::getInorderStudents() const {
    std::vector<Student> result;
    inorderHelper(root, result);
    return result;
}
