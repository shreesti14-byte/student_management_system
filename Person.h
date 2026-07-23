#ifndef PERSON_H
#define PERSON_H

#include <string>

/**
 * @class Person
 * @brief Base class representing a person with general attributes.
 * Demonstrates Encapsulation and Polymorphism (Abstract Base Class).
 */
class Person {
protected:
    std::string name;
    int age;
    std::string gender;
    std::string phone;
    std::string email;

public:
    // Constructors & Destructor
    Person();
    Person(std::string name, int age, std::string gender, std::string phone, std::string email);
    virtual ~Person();

    // Virtual methods for polymorphism
    virtual void display() const;
    virtual std::string getRole() const;

    // Getters
    std::string getName() const;
    int getAge() const;
    std::string getGender() const;
    std::string getPhone() const;
    std::string getEmail() const;

    // Setters
    void setName(const std::string& name);
    void setAge(int age);
    void setGender(const std::string& gender);
    void setPhone(const std::string& phone);
    void setEmail(const std::string& email);
};

#endif // PERSON_H
