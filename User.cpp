#include "User.h"
#include <iostream>
#include <cstring>

// Constructor
User::User(int id, const std::string& n, const std::string& e, const std::string& p,
           const std::string& uname, const std::string& pwd, const std::string& regDate)
    : Person(id, n, e, p), username(uname), password(pwd), accountCount(0),
      registrationDate(regDate)
{
    // Initialize all account pointers to null
    for (int i = 0; i < 10; i++)
    {
        accounts[i] = nullptr;
    }
}

// Destructor
User::~User()
{
    // Clean up all accounts
    for (int i = 0; i < accountCount; i++)
    {
        if (accounts[i] != nullptr)
        {
            delete accounts[i];
            accounts[i] = nullptr;
        }
    }
}

// Override displayInfo
void User::displayInfo() const
{
    std::cout << "\n=== User Information ===";
    std::cout << "\nUser ID: " << getPersonID();
    std::cout << "\nName: " << getName();
    std::cout << "\nUsername: " << username;
    std::cout << "\nEmail: " << getEmail();
    std::cout << "\nPhone: " << getPhone();
    std::cout << "\nRegistration Date: " << registrationDate;
    std::cout << "\nNumber of Accounts: " << accountCount << std::endl;
}

// Verify password
bool User::verifyPassword(const std::string& inputPassword) const
{
    return (password == inputPassword);
}

// Add account to user
bool User::addAccount(Account* account)
{
    if (accountCount >= 10)
    {
        std::cout << "\nError: Maximum account limit (10) reached!" << std::endl;
        return false;
    }
    
    if (account == nullptr)
    {
        std::cout << "\nError: Invalid account pointer!" << std::endl;
        return false;
    }
    
    accounts[accountCount] = account;
    accountCount++;
    
    std::cout << "\nAccount added successfully to user " << getUsername() << std::endl;
    return true;
}

// Get account by ID
Account* User::getAccountByID(int accountID)
{
    for (int i = 0; i < accountCount; i++)
    {
        if (accounts[i] != nullptr && accounts[i]->getAccountID() == accountID)
        {
            return accounts[i];
        }
    }
    return nullptr;
}

// View account details
void User::viewAccountDetails(int accountID) const
{
    for (int i = 0; i < accountCount; i++)
    {
        if (accounts[i] != nullptr && accounts[i]->getAccountID() == accountID)
        {
            accounts[i]->displayBalance();
            return;
        }
    }
    std::cout << "\nError: Account with ID " << accountID << " not found!" << std::endl;
}

// Display transaction history of an account
void User::displayTransactionHistory(int accountID) const
{
    for (int i = 0; i < accountCount; i++)
    {
        if (accounts[i] != nullptr && accounts[i]->getAccountID() == accountID)
        {
            accounts[i]->displayTransactionHistory();
            return;
        }
    }
    std::cout << "\nError: Account with ID " << accountID << " not found!" << std::endl;
}

// Getters
std::string User::getUsername() const
{
    return username;
}

std::string User::getRegistrationDate() const
{
    return registrationDate;
}

int User::getAccountCount() const
{
    return accountCount;
}

Account* User::getAccount(int index) const
{
    if (index >= 0 && index < accountCount)
    {
        return accounts[index];
    }
    return nullptr;
}

// Set password
void User::setPassword(const std::string& newPassword)
{
    password = newPassword;
    std::cout << "\nPassword updated successfully!" << std::endl;
}

// Display all user accounts
void User::displayAllAccounts() const
{
    std::cout << "\n=== Accounts for User: " << username << " ===";
    if (accountCount == 0)
    {
        std::cout << "\nNo accounts found." << std::endl;
        return;
    }
    
    for (int i = 0; i < accountCount; i++)
    {
        if (accounts[i] != nullptr)
        {
            std::cout << "\nAccount " << (i + 1) << ":";
            std::cout << "\n  Account ID: " << accounts[i]->getAccountID();
            std::cout << "\n  Type: " << accounts[i]->getAccountType();
            std::cout << "\n  Balance: Rs. " << accounts[i]->getBalance();
        }
    }
    std::cout << std::endl;
}
