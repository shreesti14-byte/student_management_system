#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <vector>
#include <string>
#include <iostream>

/**
 * @class Student
 * @brief Derived class representing a Student inheriting from Person.
 * Demonstrates Inheritance, Polymorphism, and Function Overloading.
 */
class Student : public Person {
private:
    std::string studentId;
    int rollNumber;
    std::string department;
    int semester;
    float marks[5];
    float percentage;
    std::string grade;

    void calculatePercentageAndGrade();

public:
    // Constructors & Destructor
    Student();
    Student(std::string name, int age, std::string gender, std::string phone, std::string email,
            std::string studentId, int rollNumber, std::string department, int semester, const float subjectMarks[5]);
    
    // Overloaded Constructor for easy initialization with vector/list
    Student(std::string name, int age, std::string gender, std::string phone, std::string email,
            std::string studentId, int rollNumber, std::string department, int semester, const std::vector<float>& subjectMarks);

    ~Student() override;

    // Polymorphic overrides
    void display() const override;
    std::string getRole() const override;

    // Function Overloading demonstration
    void updateDetails(const std::string& newDepartment, int newSemester);
    void updateDetails(const float newMarks[5]);
    void updateDetails(const std::string& newPhone, const std::string& newEmail, const std::string& newDept, int newSem);

    // Getters
    std::string getStudentId() const;
    int getRollNumber() const;
    std::string getDepartment() const;
    int getSemester() const;
    const float* getMarks() const;
    float getPercentage() const;
    std::string getGrade() const;

    // Setters
    void setStudentId(const std::string& id);
    void setRollNumber(int roll);
    void setDepartment(const std::string& dept);
    void setSemester(int sem);
    void setMarks(const float newMarks[5]);

    // File I/O Helpers
    std::string toCSV() const;
    static Student fromCSV(const std::string& csvLine);

    // Operator Overloading for stream printing
    friend std::ostream& operator<<(std::ostream& os, const Student& student);
};

#endif // STUDENT_H
