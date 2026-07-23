#ifndef STUDENT_MANAGEMENT_SYSTEM_H
#define STUDENT_MANAGEMENT_SYSTEM_H

#include "StudentLinkedList.h"
#include "StudentBST.h"
#include "AdmissionQueue.h"
#include "UndoStack.h"
#include <string>

/**
 * @class StudentManagementSystem
 * @brief Coordinator class connecting all custom Data Structures, OOP logic, File I/O, and UI.
 */
class StudentManagementSystem {
private:
    StudentLinkedList studentList;
    StudentBST studentBST;
    AdmissionQueue admissionQueue;
    UndoStack undoStack;
    std::string filename;

    // Helper functions
    bool isStudentIdExists(const std::string& id) const;
    bool isRollNumberExists(int roll) const;
    Student inputStudentDetails(std::string prefilledId = "");
    void displayWelcomeScreen();

public:
    explicit StudentManagementSystem(std::string dataFile = "students_database.txt");
    ~StudentManagementSystem();

    // Menu Action Handlers
    void addStudent();
    void displayAllStudents();
    void searchStudentById();
    void searchStudentByName();
    void updateStudent();
    void deleteStudent();
    void sortByName();
    void sortByPercentage();
    void displayTopper();
    void displayDepartmentWise();
    void admissionQueueMenu();
    void undoLastAction();
    void saveDataToFile();
    void loadDataFromFile();
    void displayComplexityAnalysis();

    // Main Control Loop
    void run();
};

#endif // STUDENT_MANAGEMENT_SYSTEM_H
