#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

// Abstract base class for all persons in the system
class Person
{
private:
    int personID;
    std::string name;
    std::string email;
    std::string phone;

public:
    // Constructor
    Person(int id, const std::string& n, const std::string& e, const std::string& p);
    
    // Pure virtual destructor (makes class abstract)
    virtual ~Person() = 0;
    
    // Getters (const member functions)
    int getPersonID() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    
    // Pure virtual function (must be implemented by derived classes)
    virtual void displayInfo() const = 0;
};

#endif
