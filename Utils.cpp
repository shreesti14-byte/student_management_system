#include "Utils.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <cstdlib>

namespace Utils {

int getValidInt(const std::string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            if (val >= minVal && val <= maxVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return val;
            } else {
                std::cout << " Error: Value must be between " << minVal << " and " << maxVal << ". Please try again.\n";
            }
        } else {
            std::cout << " Error: Invalid integer format. Please enter a valid number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

float getValidFloat(const std::string& prompt, float minVal, float maxVal) {
    float val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            if (val >= minVal && val <= maxVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return val;
            } else {
                std::cout << " Error: Value must be between " << minVal << " and " << maxVal << ". Please try again.\n";
            }
        } else {
            std::cout << " Error: Invalid number format. Please try again.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

std::string getValidString(const std::string& prompt, bool allowSpaces) {
    std::string str;
    while (true) {
        std::cout << prompt;
        if (allowSpaces) {
            std::getline(std::cin, str);
        } else {
            std::cin >> str;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        str = trim(str);
        if (!str.empty()) {
            return str;
        }
        std::cout << " Error: Input cannot be empty. Please try again.\n";
    }
}

std::string getValidEmail(const std::string& prompt) {
    while (true) {
        std::string email = getValidString(prompt, false);
        size_t atPos = email.find('@');
        size_t dotPos = email.find('.', atPos != std::string::npos ? atPos : 0);
        if (atPos != std::string::npos && dotPos != std::string::npos && atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1) {
            return email;
        }
        std::cout << " Error: Invalid email address format (example@domain.com). Please try again.\n";
    }
}

std::string getValidPhone(const std::string& prompt) {
    while (true) {
        std::string phone = getValidString(prompt, false);
        bool valid = true;
        for (char c : phone) {
            if (!std::isdigit(c) && c != '+' && c != '-' && c != ' ') {
                valid = false;
                break;
            }
        }
        if (valid && phone.length() >= 7 && phone.length() <= 15) {
            return phone;
        }
        std::cout << " Error: Invalid phone number format (7-15 digits). Please try again.\n";
    }
}

std::string getValidGender(const std::string& prompt) {
    while (true) {
        std::string g = getValidString(prompt, false);
        std::string lowerG = toLower(g);
        if (lowerG == "m" || lowerG == "male") return "Male";
        if (lowerG == "f" || lowerG == "female") return "Female";
        if (lowerG == "o" || lowerG == "other") return "Other";
        std::cout << " Error: Please enter Male, Female, or Other.\n";
    }
}

std::string toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

bool caseInsensitiveSubstring(const std::string& str, const std::string& query) {
    std::string lowerStr = toLower(str);
    std::string lowerQuery = toLower(query);
    return lowerStr.find(lowerQuery) != std::string::npos;
}

void printHeader(const std::string& title) {
    std::cout << "\n================================================================================\n";
    std::cout << "   " << title << "\n";
    std::cout << "================================================================================\n";
}

void printDivider(char symbol, int length) {
    std::cout << std::string(length, symbol) << "\n";
}

void pauseConsole() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

} // namespace Utils
