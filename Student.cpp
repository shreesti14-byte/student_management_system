#include "Student.h"
#include <iostream>
#include <iomanip>
#include <sstream>

void Student::calculatePercentageAndGrade() {
    float total = 0.0f;
    for (int i = 0; i < 5; ++i) {
        total += marks[i];
    }
    percentage = total / 5.0f;

    if (percentage >= 90.0f) grade = "A+";
    else if (percentage >= 80.0f) grade = "A";
    else if (percentage >= 70.0f) grade = "B+";
    else if (percentage >= 60.0f) grade = "B";
    else if (percentage >= 50.0f) grade = "C";
    else if (percentage >= 40.0f) grade = "D";
    else grade = "F";
}

Student::Student()
    : Person(), studentId(""), rollNumber(0), department("N/A"), semester(0), percentage(0.0f), grade("F") {
    for (int i = 0; i < 5; ++i) marks[i] = 0.0f;
}

Student::Student(std::string name, int age, std::string gender, std::string phone, std::string email,
                 std::string studentId, int rollNumber, std::string department, int semester, const float subjectMarks[5])
    : Person(name, age, gender, phone, email),
      studentId(studentId), rollNumber(rollNumber), department(department), semester(semester) {
    for (int i = 0; i < 5; ++i) {
        marks[i] = subjectMarks[i];
    }
    calculatePercentageAndGrade();
}

Student::Student(std::string name, int age, std::string gender, std::string phone, std::string email,
                 std::string studentId, int rollNumber, std::string department, int semester, const std::vector<float>& subjectMarks)
    : Person(name, age, gender, phone, email),
      studentId(studentId), rollNumber(rollNumber), department(department), semester(semester) {
    for (int i = 0; i < 5 && i < (int)subjectMarks.size(); ++i) {
        marks[i] = subjectMarks[i];
    }
    for (int i = (int)subjectMarks.size(); i < 5; ++i) {
        marks[i] = 0.0f;
    }
    calculatePercentageAndGrade();
}

Student::~Student() {}

void Student::display() const {
    std::cout << "========================================================\n";
    std::cout << " STUDENT RECORD: " << studentId << " (Roll No: " << rollNumber << ")\n";
    std::cout << "========================================================\n";
    Person::display();
    std::cout << "Department : " << department << "\n"
              << "Semester   : " << semester << "\n"
              << "Marks      : [ " << marks[0] << ", " << marks[1] << ", " << marks[2]
              << ", " << marks[3] << ", " << marks[4] << " ]\n"
              << "Percentage : " << std::fixed << std::setprecision(2) << percentage << "%\n"
              << "Grade      : " << grade << "\n";
    std::cout << "--------------------------------------------------------\n";
}

std::string Student::getRole() const {
    return "Student";
}

void Student::updateDetails(const std::string& newDepartment, int newSemester) {
    this->department = newDepartment;
    this->semester = newSemester;
}

void Student::updateDetails(const float newMarks[5]) {
    for (int i = 0; i < 5; ++i) {
        this->marks[i] = newMarks[i];
    }
    calculatePercentageAndGrade();
}

void Student::updateDetails(const std::string& newPhone, const std::string& newEmail, const std::string& newDept, int newSem) {
    this->setPhone(newPhone);
    this->setEmail(newEmail);
    this->department = newDept;
    this->semester = newSem;
}

std::string Student::getStudentId() const { return studentId; }
int Student::getRollNumber() const { return rollNumber; }
std::string Student::getDepartment() const { return department; }
int Student::getSemester() const { return semester; }
const float* Student::getMarks() const { return marks; }
float Student::getPercentage() const { return percentage; }
std::string Student::getGrade() const { return grade; }

void Student::setStudentId(const std::string& id) { studentId = id; }
void Student::setRollNumber(int roll) { rollNumber = roll; }
void Student::setDepartment(const std::string& dept) { department = dept; }
void Student::setSemester(int sem) { semester = sem; }

void Student::setMarks(const float newMarks[5]) {
    for (int i = 0; i < 5; ++i) {
        marks[i] = newMarks[i];
    }
    calculatePercentageAndGrade();
}

std::string Student::toCSV() const {
    std::stringstream ss;
    ss << studentId << "," << rollNumber << "," << name << "," << age << ","
       << gender << "," << department << "," << semester << ","
       << phone << "," << email << ","
       << marks[0] << "," << marks[1] << "," << marks[2] << "," << marks[3] << "," << marks[4] << ","
       << percentage << "," << grade;
    return ss.str();
}

Student Student::fromCSV(const std::string& csvLine) {
    std::stringstream ss(csvLine);
    std::string item;
    std::vector<std::string> tokens;

    while (std::getline(ss, item, ',')) {
        tokens.push_back(item);
    }

    if (tokens.size() < 16) {
        return Student();
    }

    std::string id = tokens[0];
    int roll = std::stoi(tokens[1]);
    std::string name = tokens[2];
    int age = std::stoi(tokens[3]);
    std::string gender = tokens[4];
    std::string dept = tokens[5];
    int sem = std::stoi(tokens[6]);
    std::string phone = tokens[7];
    std::string email = tokens[8];

    float m[5];
    m[0] = std::stof(tokens[9]);
    m[1] = std::stof(tokens[10]);
    m[2] = std::stof(tokens[11]);
    m[3] = std::stof(tokens[12]);
    m[4] = std::stof(tokens[13]);

    return Student(name, age, gender, phone, email, id, roll, dept, sem, m);
}

std::ostream& operator<<(std::ostream& os, const Student& student) {
    os << "ID: " << student.studentId << " | Roll: " << student.rollNumber
       << " | Name: " << student.name << " | Dept: " << student.department
       << " | Sem: " << student.semester << " | %: " << std::fixed << std::setprecision(2)
       << student.percentage << "% | Grade: " << student.grade;
    return os;
}
