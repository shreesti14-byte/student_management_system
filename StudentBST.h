#ifndef STUDENT_BST_H
#define STUDENT_BST_H

#include "BSTNode.h"
#include <string>
#include <vector>

/**
 * @class StudentBST
 * @brief Binary Search Tree data structure for O(log N) average search, insertion, and deletion by Student ID.
 */
class StudentBST {
private:
    BSTNode* root;

    // Helper recursive functions
    BSTNode* insertHelper(BSTNode* node, const Student& s);
    Student* searchHelper(BSTNode* node, const std::string& studentId) const;
    BSTNode* removeHelper(BSTNode* node, const std::string& studentId, bool& found);
    BSTNode* findMin(BSTNode* node) const;
    void inorderHelper(BSTNode* node, std::vector<Student>& result) const;
    void destroyTree(BSTNode* node);

public:
    StudentBST();
    ~StudentBST();

    // Prevent copy operations
    StudentBST(const StudentBST&) = delete;
    StudentBST& operator=(const StudentBST&) = delete;

    void insert(const Student& student);
    Student* search(const std::string& studentId) const; // O(log N) search
    bool remove(const std::string& studentId);
    void clear();

    std::vector<Student> getInorderStudents() const;
    bool isEmpty() const;
};

#endif // STUDENT_BST_H
