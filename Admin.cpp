#include "Admin.h"
#include <iostream>

// Constructor
Admin::Admin(int id, const std::string& n, const std::string& e, const std::string& p,
             const std::string& aID, const std::string& masterPwd)
    : Person(id, n, e, p), adminID(aID), masterPassword(masterPwd), userCount(0)
{
    // Initialize all user pointers to null
    for (int i = 0; i < 50; i++)
    {
        allUsers[i] = nullptr;
    }
}

// Destructor
Admin::~Admin()
{
    // Note: We don't delete users here as they may be managed elsewhere
    // In a real system, proper memory management strategy would be needed
}

// Override displayInfo
void Admin::displayInfo() const
{
    std::cout << "\n=== Admin Information ===";
    std::cout << "\nAdmin ID: " << adminID;
    std::cout << "\nName: " << getName();
    std::cout << "\nEmail: " << getEmail();
    std::cout << "\nPhone: " << getPhone();
    std::cout << "\nTotal Users Managed: " << userCount << std::endl;
}

// Verify master password
bool Admin::verifyMasterPassword(const std::string& inputPassword) const
{
    return (masterPassword == inputPassword);
}

// Add user
bool Admin::addUser(User* user)
{
    if (userCount >= 50)
    {
        std::cout << "\nError: Maximum user limit (50) reached!" << std::endl;
        return false;
    }
    
    if (user == nullptr)
    {
        std::cout << "\nError: Invalid user pointer!" << std::endl;
        return false;
    }
    
    allUsers[userCount] = user;
    userCount++;
    
    std::cout << "\nUser " << user->getUsername() << " added successfully!" << std::endl;
    return true;
}

// Get user by ID
User* Admin::getUserByID(int userID)
{
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr && allUsers[i]->getPersonID() == userID)
        {
            return allUsers[i];
        }
    }
    return nullptr;
}

// Get user by username
User* Admin::getUserByUsername(const std::string& username)
{
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr && allUsers[i]->getUsername() == username)
        {
            return allUsers[i];
        }
    }
    return nullptr;
}

// View all accounts across all users
void Admin::viewAllAccounts() const
{
    std::cout << "\n=== All Accounts in System ===";
    int totalAccounts = 0;
    
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr && allUsers[i]->getAccountCount() > 0)
        {
            std::cout << "\nUser: " << allUsers[i]->getUsername();
            for (int j = 0; j < allUsers[i]->getAccountCount(); j++)
            {
                Account* acc = allUsers[i]->getAccount(j);
                if (acc != nullptr)
                {
                    std::cout << "\n  Account " << (j + 1) << ":";
                    std::cout << "\n    ID: " << acc->getAccountID();
                    std::cout << "\n    Type: " << acc->getAccountType();
                    std::cout << "\n    Balance: Rs. " << acc->getBalance();
                    totalAccounts++;
                }
            }
        }
    }
    
    std::cout << "\n\nTotal accounts: " << totalAccounts << std::endl;
}

// View user details
void Admin::viewUserDetails(int userID) const
{
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr && allUsers[i]->getPersonID() == userID)
        {
            allUsers[i]->displayInfo();
            return;
        }
    }
    std::cout << "\nError: User with ID " << userID << " not found!" << std::endl;
}

// View global activity log (placeholder)
void Admin::viewGlobalActivityLog() const
{
    std::cout << "\n=== Global Activity Log ===";
    std::cout << "\n[This would display all system activities from the activity_log.txt file]";
    std::cout << "\nPlease refer to activity_log.txt for detailed logs." << std::endl;
}

// View all users
void Admin::viewAllUsers() const
{
    std::cout << "\n=== All Users in System ===";
    if (userCount == 0)
    {
        std::cout << "\nNo users found." << std::endl;
        return;
    }
    
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr)
        {
            std::cout << "\nUser " << (i + 1) << ":";
            std::cout << "\n  ID: " << allUsers[i]->getPersonID();
            std::cout << "\n  Username: " << allUsers[i]->getUsername();
            std::cout << "\n  Name: " << allUsers[i]->getName();
            std::cout << "\n  Email: " << allUsers[i]->getEmail();
            std::cout << "\n  Accounts: " << allUsers[i]->getAccountCount();
        }
    }
    std::cout << std::endl;
}

// Getters
std::string Admin::getAdminID() const
{
    return adminID;
}

int Admin::getUserCount() const
{
    return userCount;
}

User* Admin::getUser(int index) const
{
    if (index >= 0 && index < userCount)
    {
        return allUsers[index];
    }
    return nullptr;
}

// Set master password
void Admin::setMasterPassword(const std::string& newPassword)
{
    masterPassword = newPassword;
    std::cout << "\nMaster password updated successfully!" << std::endl;
}
