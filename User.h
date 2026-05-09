#ifndef USER_H
#define USER_H

#include "Person.h"
#include "Account.h"
#include <string>
#include <cstring>

// Concrete class - User
class User : public Person
{
private:
    std::string username;
    std::string password;           // Encapsulated and private
    Account* accounts[10];          // User can own up to 10 accounts
    int accountCount;
    std::string registrationDate;

public:
    // Constructor
    User(int id, const std::string& n, const std::string& e, const std::string& p,
         const std::string& uname, const std::string& pwd, const std::string& regDate);
    
    // Destructor
    ~User();
    
    // Override pure virtual method from Person
    void displayInfo() const override;
    
    // Authentication
    bool verifyPassword(const std::string& inputPassword) const;
    
    // Account management
    bool addAccount(Account* account);
    Account* getAccountByID(int accountID);
    void viewAccountDetails(int accountID) const;
    void displayTransactionHistory(int accountID) const;
    
    // Getters
    std::string getUsername() const;
    std::string getRegistrationDate() const;
    int getAccountCount() const;
    Account* getAccount(int index) const;
    
    // Setters
    void setPassword(const std::string& newPassword);
    
    // Display all user accounts
    void displayAllAccounts() const;
};

#endif
