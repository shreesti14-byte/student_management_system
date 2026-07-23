#include "AdmissionQueue.h"
#include <iostream>
#include <iomanip>

AdmissionQueue::AdmissionQueue() : front(nullptr), rear(nullptr), count(0) {}

AdmissionQueue::~AdmissionQueue() {
    clear();
}

void AdmissionQueue::clear() {
    while (!isEmpty()) {
        Student dummy;
        dequeue(dummy);
    }
}

bool AdmissionQueue::isEmpty() const {
    return front == nullptr;
}

int AdmissionQueue::getSize() const {
    return count;
}

void AdmissionQueue::enqueue(const Student& applicant) {
    QueueNode* newNode = new QueueNode(applicant);
    if (isEmpty()) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    count++;
}

bool AdmissionQueue::dequeue(Student& outApplicant) {
    if (isEmpty()) return false;

    QueueNode* temp = front;
    outApplicant = temp->applicant;
    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }
    delete temp;
    count--;
    return true;
}

bool AdmissionQueue::peek(Student& outApplicant) const {
    if (isEmpty()) return false;
    outApplicant = front->applicant;
    return true;
}

void AdmissionQueue::displayQueue() const {
    if (isEmpty()) {
        std::cout << " [!] Admission Queue is currently empty.\n";
        return;
    }

    std::cout << "\n================================================================================\n";
    std::cout << " PENDING ADMISSION APPLICATIONS QUEUE (Total Pending: " << count << ")\n";
    std::cout << "================================================================================\n";

    QueueNode* curr = front;
    int pos = 1;
    while (curr != nullptr) {
        std::cout << " [" << pos++ << "] ID: " << curr->applicant.getStudentId()
                  << " | Name: " << curr->applicant.getName()
                  << " | Dept: " << curr->applicant.getDepartment()
                  << " | %: " << std::fixed << std::setprecision(2) << curr->applicant.getPercentage() << "%\n";
        curr = curr->next;
    }
    std::cout << "--------------------------------------------------------------------------------\n";
}
