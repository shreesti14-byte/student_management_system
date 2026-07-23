#include "StudentLinkedList.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>

StudentLinkedList::StudentLinkedList() : head(nullptr), tail(nullptr), size(0) {}

StudentLinkedList::~StudentLinkedList() {
    clear();
}

void StudentLinkedList::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

int StudentLinkedList::getSize() const { return size; }
bool StudentLinkedList::isEmpty() const { return head == nullptr; }

void StudentLinkedList::insertHead(const Student& student) {
    Node* newNode = new Node(student);
    newNode->next = head;
    head = newNode;
    if (tail == nullptr) {
        tail = newNode;
    }
    size++;
}

void StudentLinkedList::insertTail(const Student& student) {
    Node* newNode = new Node(student);
    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    size++;
}

bool StudentLinkedList::removeById(const std::string& studentId, Student& outRemoved) {
    if (isEmpty()) return false;

    Node* current = head;
    Node* prev = nullptr;

    while (current != nullptr) {
        if (current->data.getStudentId() == studentId) {
            outRemoved = current->data;
            if (prev == nullptr) {
                head = current->next;
                if (head == nullptr) tail = nullptr;
            } else {
                prev->next = current->next;
                if (current == tail) tail = prev;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

Student* StudentLinkedList::findById(const std::string& studentId) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.getStudentId() == studentId) {
            return &(current->data);
        }
        current = current->next;
    }
    return nullptr;
}

/**
 * @brief Manual Linear Search Algorithm - O(N) Complexity
 * Searches for students whose name contains the query string (case-insensitive).
 */
std::vector<Student> StudentLinkedList::searchByName(const std::string& query) const {
    std::vector<Student> results;
    Node* current = head;
    while (current != nullptr) {
        if (Utils::caseInsensitiveSubstring(current->data.getName(), query)) {
            results.push_back(current->data);
        }
        current = current->next;
    }
    return results;
}

/**
 * @brief Manual Binary Search Algorithm - O(N log N) Sort + O(log N) Search
 * Demonstrates manual Quick Sort on array followed by manual Binary Search.
 */
Student* StudentLinkedList::searchByRollNumberBinary(int rollNumber) {
    std::vector<Student> list = toVector();
    if (list.empty()) return nullptr;

    // Step 1: Manual Quick Sort by Roll Number
    auto partition = [](std::vector<Student>& arr, int low, int high) -> int {
        int pivot = arr[high].getRollNumber();
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            if (arr[j].getRollNumber() <= pivot) {
                i++;
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i + 1], arr[high]);
        return i + 1;
    };

    auto quickSortRoll = [&](std::vector<Student>& arr, int low, int high, auto& selfRef) -> void {
        if (low < high) {
            int pi = partition(arr, low, high);
            selfRef(arr, low, pi - 1, selfRef);
            selfRef(arr, pi + 1, high, selfRef);
        }
    };

    quickSortRoll(list, 0, (int)list.size() - 1, quickSortRoll);

    // Step 2: Manual Binary Search
    int low = 0;
    int high = (int)list.size() - 1;
    std::string foundId = "";

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (list[mid].getRollNumber() == rollNumber) {
            foundId = list[mid].getStudentId();
            break;
        } else if (list[mid].getRollNumber() < rollNumber) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (!foundId.empty()) {
        return findById(foundId);
    }
    return nullptr;
}

void StudentLinkedList::displayAll() const {
    if (isEmpty()) {
        std::cout << " [!] No student records available.\n";
        return;
    }

    std::cout << "\n+" << std::string(10, '-') << "+" << std::string(8, '-') << "+"
              << std::string(22, '-') << "+" << std::string(10, '-') << "+"
              << std::string(6, '-') << "+" << std::string(10, '-') << "+"
              << std::string(8, '-') << "+\n";

    std::cout << "| " << std::left << std::setw(8) << "ID"
              << "| " << std::setw(6) << "Roll"
              << "| " << std::setw(20) << "Name"
              << "| " << std::setw(8) << "Dept"
              << "| " << std::setw(4) << "Sem"
              << "| " << std::setw(8) << "% Marks"
              << "| " << std::setw(6) << "Grade" << " |\n";

    std::cout << "+" << std::string(10, '=') << "+" << std::string(8, '=') << "+"
              << std::string(22, '=') << "+" << std::string(10, '=') << "+"
              << std::string(6, '=') << "+" << std::string(10, '=') << "+"
              << std::string(8, '=') << "+\n";

    Node* current = head;
    while (current != nullptr) {
        const Student& s = current->data;
        std::cout << "| " << std::left << std::setw(8) << s.getStudentId()
                  << "| " << std::setw(6) << s.getRollNumber()
                  << "| " << std::setw(20) << s.getName()
                  << "| " << std::setw(8) << s.getDepartment()
                  << "| " << std::setw(4) << s.getSemester()
                  << "| " << std::fixed << std::setprecision(2) << std::setw(8) << s.getPercentage()
                  << "| " << std::setw(6) << s.getGrade() << " |\n";
        current = current->next;
    }

    std::cout << "+" << std::string(10, '-') << "+" << std::string(8, '-') << "+"
              << std::string(22, '-') << "+" << std::string(10, '-') << "+"
              << std::string(6, '-') << "+" << std::string(10, '-') << "+"
              << std::string(8, '-') << "+\n";
    std::cout << " Total Records: " << size << "\n";
}

void StudentLinkedList::displayDepartmentWise(const std::string& dept) const {
    if (isEmpty()) {
        std::cout << " [!] No student records available.\n";
        return;
    }
    int count = 0;
    std::cout << "\n--- Students in Department: " << dept << " ---\n";
    Node* current = head;
    while (current != nullptr) {
        if (Utils::toLower(current->data.getDepartment()) == Utils::toLower(dept)) {
            std::cout << current->data << "\n";
            count++;
        }
        current = current->next;
    }
    if (count == 0) {
        std::cout << " No students found in department '" << dept << "'.\n";
    } else {
        std::cout << " Total department count: " << count << "\n";
    }
}

Student* StudentLinkedList::getTopper() const {
    if (isEmpty()) return nullptr;
    Node* current = head;
    Node* topperNode = head;
    while (current != nullptr) {
        if (current->data.getPercentage() > topperNode->data.getPercentage()) {
            topperNode = current;
        }
        current = current->next;
    }
    return &(topperNode->data);
}

// -------------------------------------------------------------
// MANUAL MERGE SORT ALGORITHMS FOR LINKED LIST
// Time Complexity: O(N log N)
// Auxiliary Space: O(log N) call stack, O(1) pointer shifts
// -------------------------------------------------------------

void StudentLinkedList::splitList(Node* source, Node** frontRef, Node** backRef) {
    Node* fast;
    Node* slow;
    slow = source;
    fast = source->next;

    while (fast != nullptr) {
        fast = fast->next;
        if (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *frontRef = source;
    *backRef = slow->next;
    slow->next = nullptr;
}

Node* StudentLinkedList::mergeByName(Node* a, Node* b) {
    Node* result = nullptr;
    if (a == nullptr) return b;
    if (b == nullptr) return a;

    if (Utils::toLower(a->data.getName()) <= Utils::toLower(b->data.getName())) {
        result = a;
        result->next = mergeByName(a->next, b);
    } else {
        result = b;
        result->next = mergeByName(a, b->next);
    }
    return result;
}

Node* StudentLinkedList::mergeByPercentage(Node* a, Node* b) {
    Node* result = nullptr;
    if (a == nullptr) return b;
    if (b == nullptr) return a;

    // Descending order for Percentage
    if (a->data.getPercentage() >= b->data.getPercentage()) {
        result = a;
        result->next = mergeByPercentage(a->next, b);
    } else {
        result = b;
        result->next = mergeByPercentage(a, b->next);
    }
    return result;
}

void StudentLinkedList::mergeSortByName(Node** headRef) {
    Node* h = *headRef;
    if (h == nullptr || h->next == nullptr) return;

    Node* a;
    Node* b;

    splitList(h, &a, &b);

    mergeSortByName(&a);
    mergeSortByName(&b);

    *headRef = mergeByName(a, b);
}

void StudentLinkedList::mergeSortByPercentage(Node** headRef) {
    Node* h = *headRef;
    if (h == nullptr || h->next == nullptr) return;

    Node* a;
    Node* b;

    splitList(h, &a, &b);

    mergeSortByPercentage(&a);
    mergeSortByPercentage(&b);

    *headRef = mergeByPercentage(a, b);
}

void StudentLinkedList::sortByName() {
    if (head == nullptr || head->next == nullptr) return;
    mergeSortByName(&head);
    
    // Update tail pointer after sort
    Node* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    tail = curr;
}

void StudentLinkedList::sortByPercentage() {
    if (head == nullptr || head->next == nullptr) return;
    mergeSortByPercentage(&head);

    // Update tail pointer after sort
    Node* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    tail = curr;
}

std::vector<Student> StudentLinkedList::toVector() const {
    std::vector<Student> result;
    Node* current = head;
    while (current != nullptr) {
        result.push_back(current->data);
        current = current->next;
    }
    return result;
}
