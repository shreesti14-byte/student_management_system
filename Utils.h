#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

namespace Utils {
    // Input Validation Helpers
    int getValidInt(const std::string& prompt, int minVal = 0, int maxVal = 2147483647);
    float getValidFloat(const std::string& prompt, float minVal = 0.0f, float maxVal = 100.0f);
    std::string getValidString(const std::string& prompt, bool allowSpaces = true);
    std::string getValidEmail(const std::string& prompt);
    std::string getValidPhone(const std::string& prompt);
    std::string getValidGender(const std::string& prompt);

    // String Utilities
    std::string toLower(const std::string& str);
    std::string trim(const std::string& str);
    bool caseInsensitiveSubstring(const std::string& str, const std::string& query);

    // UI Formatting
    void printHeader(const std::string& title);
    void printDivider(char symbol = '-', int length = 70);
    void pauseConsole();
    void clearScreen();
}

#endif // UTILS_H
