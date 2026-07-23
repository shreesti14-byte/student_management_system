#include "Person.h"
#include <iostream>
#include <iomanip>

Person::Person() : name(""), age(0), gender("N/A"), phone("N/A"), email("N/A") {}

Person::Person(std::string name, int age, std::string gender, std::string phone, std::string email)
    : name(name), age(age), gender(gender), phone(phone), email(email) {}

Person::~Person() {}

void Person::display() const {
    std::cout << "Name   : " << name << "\n"
              << "Age    : " << age << "\n"
              << "Gender : " << gender << "\n"
              << "Phone  : " << phone << "\n"
              << "Email  : " << email << "\n";
}

std::string Person::getRole() const {
    return "Person";
}

std::string Person::getName() const { return name; }
int Person::getAge() const { return age; }
std::string Person::getGender() const { return gender; }
std::string Person::getPhone() const { return phone; }
std::string Person::getEmail() const { return email; }

void Person::setName(const std::string& n) { name = n; }
void Person::setAge(int a) { age = a; }
void Person::setGender(const std::string& g) { gender = g; }
void Person::setPhone(const std::string& p) { phone = p; }
void Person::setEmail(const std::string& e) { email = e; }
