#ifndef STUDENT_LINKED_LIST_H
#define STUDENT_LINKED_LIST_H

#include "Node.h"
#include <string>
#include <vector>
#include <functional>

/**
 * @class StudentLinkedList
 * @brief Custom Linked List data structure to store student records.
 * Demonstrates manual Linked List operations, Merge Sort, and Linear Search algorithms.
 */
class StudentLinkedList {
private:
    Node* head;
    Node* tail;
    int size;

    // Helper static functions for manual Merge Sort on Linked List
    static void splitList(Node* source, Node** frontRef, Node** backRef);
    static Node* mergeByName(Node* a, Node* b);
    static Node* mergeByPercentage(Node* a, Node* b);
    static void mergeSortByName(Node** headRef);
    static void mergeSortByPercentage(Node** headRef);

public:
    StudentLinkedList();
    ~StudentLinkedList();

    // Prevent copying to avoid shallow pointer copies
    StudentLinkedList(const StudentLinkedList&) = delete;
    StudentLinkedList& operator=(const StudentLinkedList&) = delete;

    // Core DSA operations
    void insertHead(const Student& student);
    void insertTail(const Student& student);
    bool removeById(const std::string& studentId, Student& outRemoved);
    Student* findById(const std::string& studentId);
    
    // Manual Searching algorithms
    std::vector<Student> searchByName(const std::string& query) const; // Manual Linear Search
    Student* searchByRollNumberBinary(int rollNumber);                 // Manual Binary Search

    // Display & Analytics
    void displayAll() const;
    void displayDepartmentWise(const std::string& dept) const;
    Student* getTopper() const;

    // Manual Sorting Algorithms (Merge Sort)
    void sortByName();        // O(N log N) Merge Sort
    void sortByPercentage();  // O(N log N) Merge Sort

    // Utility
    int getSize() const;
    bool isEmpty() const;
    void clear();
    std::vector<Student> toVector() const;
};

#endif // STUDENT_LINKED_LIST_H
