#ifndef ADMIN_H
#define ADMIN_H

#include "Person.h"
#include "User.h"
#include <string>

// Concrete class - Admin
class Admin : public Person
{
private:
    std::string adminID;
    std::string masterPassword;     // Encapsulated and private
    User* allUsers[50];             // Admin manages up to 50 users
    int userCount;

public:
    // Constructor
    Admin(int id, const std::string& n, const std::string& e, const std::string& p,
          const std::string& aID, const std::string& masterPwd);
    
    // Destructor
    ~Admin();
    
    // Override pure virtual method from Person
    void displayInfo() const override;
    
    // Authentication
    bool verifyMasterPassword(const std::string& inputPassword) const;
    
    // User management
    bool addUser(User* user);
    User* getUserByID(int userID);
    User* getUserByUsername(const std::string& username);
    
    // View functions
    void viewAllAccounts() const;
    void viewUserDetails(int userID) const;
    void viewGlobalActivityLog() const;
    void viewAllUsers() const;
    
    // Getters
    std::string getAdminID() const;
    int getUserCount() const;
    User* getUser(int index) const;
    
    // Setters
    void setMasterPassword(const std::string& newPassword);
};

#endif
