#include "Person.h"

// Constructor implementation
Person::Person(int id, const std::string& n, const std::string& e, const std::string& p)
    : personID(id), name(n), email(e), phone(p)
{
}

// Pure virtual destructor implementation
Person::~Person()
{
}

// Getter implementations
int Person::getPersonID() const
{
    return personID;
}

std::string Person::getName() const
{
    return name;
}

std::string Person::getEmail() const
{
    return email;
}

std::string Person::getPhone() const
{
    return phone;
}
