#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

#include <string>
#include "User.h"
#include "Admin.h"
#include "FileManager.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"

// Singleton + Facade Pattern
class BankSystem
{
private:
    // Singleton instance
    static BankSystem* instance;
    
    // Private constructor (Singleton pattern)
    BankSystem();
    
    // System data
    User* allUsers[50];
    int userCount;
    Admin* systemAdmin;
    User* currentLoggedInUser;
    Admin* currentLoggedInAdmin;
    
    // Account ID generator
    int nextAccountID;
    int nextUserID;
    
    // Transfer helper
    bool rollbackWithdraw(Account* account, double amount);

public:
    // Singleton accessor
    static BankSystem* getInstance();
    
    // Destructor
    ~BankSystem();
    
    // Prevent copy
    BankSystem(const BankSystem&) = delete;
    void operator=(const BankSystem&) = delete;
    
    // Authentication
    bool registerUser(const std::string& username, const std::string& password,
                     const std::string& name, const std::string& email,
                     const std::string& phone);
    
    bool loginUser(const std::string& username, const std::string& password);
    bool loginAdmin(const std::string& password);
    bool logout();
    
    // Account operations
    bool createSavingsAccount(double initialBalance, double interestRate, 
                             double minimumBalance);
    
    bool createCurrentAccount(double initialBalance, double overdraftLimit,
                             double overdraftCharge);
    
    // Transaction operations
    bool performDeposit(int accountID, double amount);
    bool performWithdraw(int accountID, double amount);
    bool performTransfer(int fromAccountID, int toAccountID, double amount);
    
    // View operations
    void displayUserMenu();
    void displayAdminMenu();
    void displayMainMenu();
    
    // User display functions
    void userViewBalance(int accountID);
    void userViewTransactions(int accountID);
    void userViewAllAccounts();
    void userViewDetails();
    
    // Admin display functions
    void adminViewAllAccounts();
    void adminViewAllUsers();
    void adminViewUserDetails(int userID);
    void adminViewActivityLog();
    
    // Getters
    User* getCurrentLoggedInUser() const;
    Admin* getCurrentLoggedInAdmin() const;
    bool isUserLoggedIn() const;
    bool isAdminLoggedIn() const;
    
    // File management
    void saveAllData();
    void loadAllData();
};

#endif
