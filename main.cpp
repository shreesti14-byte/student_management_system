#include "StudentManagementSystem.h"
#include <iostream>

int main() {
    try {
        StudentManagementSystem sms("students_database.txt");
        sms.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "An unknown fatal error occurred.\n";
        return 1;
    }
    return 0;
}
