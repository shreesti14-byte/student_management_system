#ifndef NODE_H
#define NODE_H

#include "Student.h"

/**
 * @struct Node
 * @brief Represents a single node in the Student Linked List data structure.
 */
struct Node {
    Student data;
    Node* next;

    explicit Node(const Student& student) : data(student), next(nullptr) {}
};

#endif // NODE_H
