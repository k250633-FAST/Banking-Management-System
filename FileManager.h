#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include "User.h"
#include "Admin.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"

// Friend class for file persistence
class FileManager
{
public:
    // File paths
    static const std::string USERS_FILE;
    static const std::string ACCOUNTS_FILE;
    static const std::string TRANSACTIONS_FILE;
    static const std::string ACTIVITY_LOG_FILE;
    
    // User file operations
    static bool saveUsers(User* users[], int userCount);
    static bool loadUsers(User* users[], int& userCount);
    
    // Account file operations
    static bool saveAccounts(Admin* admin);
    static void loadAccountsForUser(User* user);
    
    // Transaction file operations
    static bool saveTransaction(Account* account);
    static void loadTransactionsForAccount(Account* account);
    
    // Activity log operations
    static bool logAdminActivity(const std::string& adminName, const std::string& action,
                                const std::string& details);
    
    // Utility
    static void initializeFiles();
    static std::string getCurrentTimestamp();
};

#endif
