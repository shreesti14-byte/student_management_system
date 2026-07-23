#include "StudentManagementSystem.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>

StudentManagementSystem::StudentManagementSystem(std::string dataFile)
    : filename(dataFile) {
    loadDataFromFile();
}

StudentManagementSystem::~StudentManagementSystem() {
    saveDataToFile();
}

bool StudentManagementSystem::isStudentIdExists(const std::string& id) const {
    return studentBST.search(id) != nullptr;
}

bool StudentManagementSystem::isRollNumberExists(int roll) const {
    std::vector<Student> all = studentList.toVector();
    for (const auto& s : all) {
        if (s.getRollNumber() == roll) return true;
    }
    return false;
}

Student StudentManagementSystem::inputStudentDetails(std::string prefilledId) {
    std::string id = prefilledId;
    if (id.empty()) {
        while (true) {
            id = Utils::getValidString("Enter Student ID (e.g., S101): ", false);
            if (isStudentIdExists(id)) {
                std::cout << " [!] Student ID '" << id << "' already exists! Please enter a unique ID.\n";
            } else {
                break;
            }
        }
    }

    int roll;
    while (true) {
        roll = Utils::getValidInt("Enter Roll Number (e.g., 1001): ", 1, 999999);
        if (isRollNumberExists(roll)) {
            std::cout << " [!] Roll Number '" << roll << "' is already assigned! Please enter a unique Roll Number.\n";
        } else {
            break;
        }
    }

    std::string name = Utils::getValidString("Enter Full Name: ", true);
    int age = Utils::getValidInt("Enter Age (15 - 100): ", 18, 100);
    std::string gender = Utils::getValidGender("Enter Gender (Male/Female/Other): ");
    std::string dept = Utils::getValidString("Enter Department (e.g., CSE, ECE, ME): ", false);
    int sem = Utils::getValidInt("Enter Semester (1 - 8): ", 1, 8);
    std::string phone = Utils::getValidPhone("Enter Phone Number: ");
    std::string email = Utils::getValidEmail("Enter Email Address: ");

    std::cout << "\n--- Enter Marks in 5 Subjects (0 to 100) ---\n";
    float marks[5];
    for (int i = 0; i < 5; ++i) {
        std::string prompt = " Subject " + std::to_string(i + 1) + " Marks: ";
        marks[i] = Utils::getValidFloat(prompt, 0.0f, 100.0f);
    }

    return Student(name, age, gender, phone, email, id, roll, dept, sem, marks);
}

void StudentManagementSystem::addStudent() {
    Utils::printHeader("ADD NEW STUDENT RECORD");
    Student newStudent = inputStudentDetails();

    studentList.insertTail(newStudent);
    studentBST.insert(newStudent);

    std::cout << "\n Welcome " << newStudent.getName() << " to the Student Management System!\n";
    std::cout << "     Student record (ID: " << newStudent.getStudentId() << ") has been successfully registered!\n\n";
    std::cout << newStudent << "\n";
}

void StudentManagementSystem::displayAllStudents() {
    Utils::printHeader("ALL REGISTERED STUDENT RECORDS");
    studentList.displayAll();
}

void StudentManagementSystem::searchStudentById() {
    Utils::printHeader("SEARCH STUDENT BY ID (BST Search - O(log N))");
    std::string id = Utils::getValidString("Enter Student ID to search: ", false);

    // Fast search via BST
    Student* s = studentBST.search(id);
    if (s != nullptr) {
        std::cout << "\n Record Found (via Binary Search Tree):\n";
        s->display();
    } else {
        std::cout << " [!] Student with ID '" << id << "' was not found in the system.\n";
    }
}

void StudentManagementSystem::searchStudentByName() {
    Utils::printHeader("SEARCH STUDENT BY NAME (Linear Search - O(N))");
    std::string query = Utils::getValidString("Enter Student Name (or partial name): ", true);

    std::vector<Student> results = studentList.searchByName(query);
    if (results.empty()) {
        std::cout << " [!] No students found matching query '" << query << "'.\n";
    } else {
        std::cout << "\n Found " << results.size() << " matching record(s):\n";
        for (const auto& s : results) {
            std::cout << s << "\n";
        }
    }
}

void StudentManagementSystem::updateStudent() {
    Utils::printHeader("UPDATE STUDENT DETAILS");
    std::string id = Utils::getValidString("Enter Student ID to update: ", false);

    Student* existing = studentBST.search(id);
    if (existing == nullptr) {
        std::cout << " [!] Student with ID '" << id << "' does not exist.\n";
        return;
    }

    std::cout << "\n Current Record:\n";
    existing->display();

    // Push previous state to UndoStack
    UndoAction action;
    action.type = UndoActionType::ACTION_UPDATE;
    action.previousStudentState = *existing;

    std::cout << "\nSelect what you want to update:\n";
    std::cout << " 1. Department & Semester\n";
    std::cout << " 2. Subject Marks\n";
    std::cout << " 3. Contact Details (Phone & Email)\n";
    std::cout << " 4. Full Re-entry of Record\n";
    int choice = Utils::getValidInt("Choice (1-4): ", 1, 4);

    if (choice == 1) {
        std::string newDept = Utils::getValidString("Enter New Department: ", false);
        int newSem = Utils::getValidInt("Enter New Semester (1-8): ", 1, 8);
        existing->updateDetails(newDept, newSem);
    } else if (choice == 2) {
        float newMarks[5];
        std::cout << "Enter 5 New Subject Marks (0-100):\n";
        for (int i = 0; i < 5; ++i) {
            newMarks[i] = Utils::getValidFloat(" Subject " + std::to_string(i + 1) + ": ", 0.0f, 100.0f);
        }
        existing->updateDetails(newMarks);
    } else if (choice == 3) {
        std::string newPhone = Utils::getValidPhone("Enter New Phone: ");
        std::string newEmail = Utils::getValidEmail("Enter New Email: ");
        existing->updateDetails(newPhone, newEmail, existing->getDepartment(), existing->getSemester());
    } else if (choice == 4) {
        std::string name = Utils::getValidString("Enter Full Name: ", true);
        int age = Utils::getValidInt("Enter Age (15-100): ", 15, 100);
        std::string gender = Utils::getValidGender("Enter Gender: ");
        std::string dept = Utils::getValidString("Enter Department: ", false);
        int sem = Utils::getValidInt("Enter Semester (1-8): ", 1, 8);
        std::string phone = Utils::getValidPhone("Enter Phone Number: ");
        std::string email = Utils::getValidEmail("Enter Email Address: ");

        float marks[5];
        for (int i = 0; i < 5; ++i) {
            marks[i] = Utils::getValidFloat(" Subject " + std::to_string(i + 1) + ": ", 0.0f, 100.0f);
        }
        *existing = Student(name, age, gender, phone, email, id, existing->getRollNumber(), dept, sem, marks);
    }

    // Sync LinkedList copy
    Student* listStudent = studentList.findById(id);
    if (listStudent != nullptr) {
        *listStudent = *existing;
    }

    action.updatedStudentState = *existing;
    undoStack.push(action);

    std::cout << "\n Student Record successfully updated!\n";
}

void StudentManagementSystem::deleteStudent() {
    Utils::printHeader("DELETE STUDENT RECORD");
    std::string id = Utils::getValidString("Enter Student ID to delete: ", false);

    Student removed;
    if (studentList.removeById(id, removed)) {
        studentBST.remove(id);

        // Push to Undo stack
        UndoAction action;
        action.type = UndoActionType::ACTION_DELETE;
        action.previousStudentState = removed;
        undoStack.push(action);

        std::cout << "\n Student record '" << id << "' (" << removed.getName() << ") has been deleted.\n";
        std::cout << " (Tip: You can use the 'Undo Last Action' option from the main menu to restore this record).\n";
    } else {
        std::cout << " [!] Student record with ID '" << id << "' not found.\n";
    }
}

void StudentManagementSystem::sortByName() {
    Utils::printHeader("SORT STUDENTS BY NAME (Manual Merge Sort - O(N log N))");
    studentList.sortByName();
    std::cout << " Student list sorted alphabetically by Name.\n";
    studentList.displayAll();
}

void StudentManagementSystem::sortByPercentage() {
    Utils::printHeader("SORT STUDENTS BY PERCENTAGE (Manual Merge Sort - O(N log N))");
    studentList.sortByPercentage();
    std::cout << " Student list sorted in descending order of Percentage.\n";
    studentList.displayAll();
}

void StudentManagementSystem::displayTopper() {
    Utils::printHeader("DISPLAY ACADEMIC TOPPER");
    Student* topper = studentList.getTopper();
    if (topper != nullptr) {
        std::cout << " ACADEMIC TOPPER RECORD:\n";
        topper->display();
    } else {
        std::cout << " [!] No student records available.\n";
    }
}

void StudentManagementSystem::displayDepartmentWise() {
    Utils::printHeader("DEPARTMENT-WISE STUDENT FILTER");
    std::string dept = Utils::getValidString("Enter Department Name (e.g., CSE, ECE): ", false);
    studentList.displayDepartmentWise(dept);
}

void StudentManagementSystem::admissionQueueMenu() {
    while (true) {
        Utils::printHeader("ADMISSION QUEUE MANAGEMENT (FIFO Queue DSA)");
        std::cout << " 1. Enqueue New Applicant\n";
        std::cout << " 2. Process Next Admission Application\n";
        std::cout << " 3. View Pending Admission Queue\n";
        std::cout << " 4. Back to Main Menu\n";

        int choice = Utils::getValidInt("Select option (1-4): ", 1, 4);

        if (choice == 1) {
            std::cout << "\n--- Enqueue New Admission Applicant ---\n";
            Student applicant = inputStudentDetails();
            admissionQueue.enqueue(applicant);
            std::cout << "\n Welcome applicant " << applicant.getName() << "! Your application has been added to the Admission Queue.\n";
        } else if (choice == 2) {
            if (admissionQueue.isEmpty()) {
                std::cout << " [!] Admission Queue is empty.\n";
            } else {
                Student admitted;
                admissionQueue.dequeue(admitted);

                // Add to active LinkedList and BST
                studentList.insertTail(admitted);
                studentBST.insert(admitted);

                std::cout << "\n Welcome to the Student Management System, " << admitted.getName() << "!\n";
                std::cout << "     Student (ID: " << admitted.getStudentId() << ") has been formally admitted into active records!\n";
            }
        } else if (choice == 3) {
            admissionQueue.displayQueue();
        } else {
            break;
        }
        Utils::pauseConsole();
    }
}

void StudentManagementSystem::undoLastAction() {
    Utils::printHeader("UNDO LAST DELETE / UPDATE OPERATION (Stack DSA)");

    if (undoStack.isEmpty()) {
        std::cout << " [!] Undo Stack is empty. No operations to undo.\n";
        return;
    }

    UndoAction action;
    undoStack.pop(action);

    if (action.type == UndoActionType::ACTION_DELETE) {
        // Re-insert deleted student
        studentList.insertTail(action.previousStudentState);
        studentBST.insert(action.previousStudentState);

        std::cout << " UNDO SUCCESSFUL: Restored deleted student record:\n";
        std::cout << action.previousStudentState << "\n";
    } else if (action.type == UndoActionType::ACTION_UPDATE) {
        // Revert update to previous state
        Student* curr = studentBST.search(action.previousStudentState.getStudentId());
        if (curr != nullptr) {
            *curr = action.previousStudentState;
        }

        Student* currList = studentList.findById(action.previousStudentState.getStudentId());
        if (currList != nullptr) {
            *currList = action.previousStudentState;
        }

        std::cout << " UNDO SUCCESSFUL: Reverted student record update to previous state:\n";
        std::cout << action.previousStudentState << "\n";
    }
}

void StudentManagementSystem::saveDataToFile() {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << " [!] Error: Unable to open file '" << filename << "' for saving data.\n";
        return;
    }

    std::vector<Student> all = studentList.toVector();
    for (const auto& s : all) {
        outFile << s.toCSV() << "\n";
    }

    outFile.close();
    std::cout << " Successfully saved " << all.size() << " student records to '" << filename << "'.\n";
}

void StudentManagementSystem::loadDataFromFile() {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return; // File does not exist yet
    }

    studentList.clear();
    studentBST.clear();

    std::string line;
    int count = 0;
    while (std::getline(inFile, line)) {
        line = Utils::trim(line);
        if (!line.empty()) {
            Student s = Student::fromCSV(line);
            if (!s.getStudentId().empty()) {
                studentList.insertTail(s);
                studentBST.insert(s);
                count++;
            }
        }
    }
    inFile.close();
}

void StudentManagementSystem::displayComplexityAnalysis() {
    Utils::printHeader("DATA STRUCTURES & ALGORITHMS COMPLEXITY ANALYSIS");
    
    std::cout << " +--------------------------+-----------------------+-----------------------+---------------------------------+\n";
    std::cout << " | Operation / Feature      | Time Complexity (Avg) | Time Complexity (Wst) | Underlying Data Structure / Alg |\n";
    std::cout << " +--------------------------+-----------------------+-----------------------+---------------------------------+\n";
    std::cout << " | Add Student              | O(log N)              | O(N)                  | Singly Linked List + BST        |\n";
    std::cout << " | Search Student by ID     | O(log N)              | O(N)                  | Binary Search Tree (BST)        |\n";
    std::cout << " | Search Student by Name   | O(N)                  | O(N)                  | Manual Linear Search on List    |\n";
    std::cout << " | Search by Roll (Binary)  | O(N log N)            | O(N log N)            | Manual Quick Sort + Binary Srch |\n";
    std::cout << " | Sort by Name / % Marks   | O(N log N)            | O(N log N)            | Manual Linked List Merge Sort   |\n";
    std::cout << " | Delete Student           | O(log N)              | O(N)                  | BST Delete + Linked List Delete |\n";
    std::cout << " | Undo Last Action         | O(1) + O(log N)       | O(N)                  | LIFO Undo Stack + BST Sync      |\n";
    std::cout << " | Admission Processing     | O(1)                  | O(1)                  | FIFO Admission Queue            |\n";
    std::cout << " | Display / Traverse All   | O(N)                  | O(N)                  | Linked List Traversal / Inorder |\n";
    std::cout << " +--------------------------+-----------------------+-----------------------+---------------------------------+\n";
    std::cout << " Auxiliary Space Complexity: O(N) for Linked List & BST nodes, O(1) extra for iterative operations.\n";
}

void StudentManagementSystem::displayWelcomeScreen() {
    Utils::clearScreen();
    std::cout << "\n";
    std::cout << "================================================================================\n";
    std::cout << "             WELCOME TO THE STUDENT MANAGEMENT SYSTEM                          \n";
    std::cout << "================================================================================\n";
    std::cout << "  Greetings Admin & Management Team!\n";
    std::cout << "  Welcome to our portal for managing student records, admissions, and analytics.\n";
    std::cout << "================================================================================\n";
    Utils::pauseConsole();
}

void StudentManagementSystem::run() {
    displayWelcomeScreen();
    while (true) {
        Utils::clearScreen();
        std::cout << "================================================================================\n";
        std::cout << "                     STUDENT MANAGEMENT SYSTEM (C++ OOP & DSA)                   \n";
        std::cout << "================================================================================\n";
        std::cout << "  1. Add Student                          9. Display Academic Topper\n";
        std::cout << "  2. Display All Students                10. Display Department-wise Students\n";
        std::cout << "  3. Search Student by ID (BST Search)   11. Admission Queue Management\n";
        std::cout << "  4. Search Student by Name              12. Undo Last Delete / Update\n";
        std::cout << "  5. Update Student                      13. Save Data to File\n";
        std::cout << "  6. Delete Student                      14. Load Data from File\n";
        std::cout << "  7. Sort Students by Name (Merge Sort)  15. View Time Complexity Table\n";
        std::cout << "  8. Sort by Percentage (Merge Sort)     16. Exit Application\n";
        std::cout << "================================================================================\n";

        int choice = Utils::getValidInt("Select an option (1 - 16): ", 1, 16);

        switch (choice) {
            case 1:  addStudent(); break;
            case 2:  displayAllStudents(); break;
            case 3:  searchStudentById(); break;
            case 4:  searchStudentByName(); break;
            case 5:  updateStudent(); break;
            case 6:  deleteStudent(); break;
            case 7:  sortByName(); break;
            case 8:  sortByPercentage(); break;
            case 9:  displayTopper(); break;
            case 10: displayDepartmentWise(); break;
            case 11: admissionQueueMenu(); continue;
            case 12: undoLastAction(); break;
            case 13: saveDataToFile(); break;
            case 14: loadDataFromFile(); std::cout << " Reloaded student records from database file.\n"; break;
            case 15: displayComplexityAnalysis(); break;
            case 16:
                saveDataToFile();
                std::cout << "\n Thank you for using Student Management System. Exiting...\n";
                return;
        }

        Utils::pauseConsole();
    }
}
