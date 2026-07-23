#ifndef ADMISSION_QUEUE_H
#define ADMISSION_QUEUE_H

#include "Student.h"
#include <string>

/**
 * @struct QueueNode
 * @brief Node element for the custom Admission Queue.
 */
struct QueueNode {
    Student applicant;
    QueueNode* next;

    explicit QueueNode(const Student& s) : applicant(s), next(nullptr) {}
};

/**
 * @class AdmissionQueue
 * @brief Custom FIFO Queue implementation to handle pending student admission requests.
 */
class AdmissionQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    AdmissionQueue();
    ~AdmissionQueue();

    // Prevent deep copy issues
    AdmissionQueue(const AdmissionQueue&) = delete;
    AdmissionQueue& operator=(const AdmissionQueue&) = delete;

    void enqueue(const Student& applicant); // O(1) Time Complexity
    bool dequeue(Student& outApplicant);   // O(1) Time Complexity
    bool peek(Student& outApplicant) const;
    void displayQueue() const;

    int getSize() const;
    bool isEmpty() const;
    void clear();
};

#endif // ADMISSION_QUEUE_H
