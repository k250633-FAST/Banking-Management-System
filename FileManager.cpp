#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>
#include <iomanip>

// Initialize file paths
const std::string FileManager::USERS_FILE = "users.txt";
const std::string FileManager::ACCOUNTS_FILE = "accounts.txt";
const std::string FileManager::TRANSACTIONS_FILE = "transactions.txt";
const std::string FileManager::ACTIVITY_LOG_FILE = "activity_log.txt";

// Get current timestamp
std::string FileManager::getCurrentTimestamp()
{
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return std::string(buffer);
}

// Initialize files (create if they don't exist)
void FileManager::initializeFiles()
{
    std::ofstream usersFile(USERS_FILE, std::ios::app);
    std::ofstream accountsFile(ACCOUNTS_FILE, std::ios::app);
    std::ofstream transactionsFile(TRANSACTIONS_FILE, std::ios::app);
    std::ofstream activityLogFile(ACTIVITY_LOG_FILE, std::ios::app);
    
    usersFile.close();
    accountsFile.close();
    transactionsFile.close();
    activityLogFile.close();
    
    std::cout << "\nFile system initialized." << std::endl;
}

// Save users to file
bool FileManager::saveUsers(User* users[], int userCount)
{
    std::ofstream file(USERS_FILE);
    if (!file.is_open())
    {
        std::cout << "\nError: Could not open " << USERS_FILE << std::endl;
        return false;
    }
    
    for (int i = 0; i < userCount; i++)
    {
        if (users[i] != nullptr)
        {
            // Format: UserID|Username|Password|Name|Email|Phone|RegistrationDate
            file << users[i]->getPersonID() << "|"
                 << users[i]->getUsername() << "|"
                 << "[ENCRYPTED]" << "|"
                 << users[i]->getName() << "|"
                 << users[i]->getEmail() << "|"
                 << users[i]->getPhone() << "|"
                 << users[i]->getRegistrationDate() << "\n";
        }
    }
    
    file.close();
    std::cout << "\nUsers saved to " << USERS_FILE << std::endl;
    return true;
}

// Load users from file
bool FileManager::loadUsers(User* users[], int& userCount)
{
    std::ifstream file(USERS_FILE);
    if (!file.is_open())
    {
        std::cout << "\nNote: " << USERS_FILE << " not found. Starting with no users." << std::endl;
        return false;
    }
    
    std::string line;
    userCount = 0;
    
    while (std::getline(file, line) && userCount < 50)
    {
        std::istringstream iss(line);
        std::string token;
        
        int userID;
        std::string username, password, name, email, phone, regDate;
        
        // Parse: UserID|Username|Password|Name|Email|Phone|RegistrationDate
        std::getline(iss, token, '|');
        userID = std::stoi(token);
        
        std::getline(iss, username, '|');
        std::getline(iss, password, '|');  // Encrypted in file
        std::getline(iss, name, '|');
        std::getline(iss, email, '|');
        std::getline(iss, phone, '|');
        std::getline(iss, regDate, '|');
        
        // Note: Password is stored as [ENCRYPTED] in file
        // In production, implement proper encryption
        User* newUser = new User(userID, name, email, phone, username, "password", regDate);
        users[userCount] = newUser;
        userCount++;
    }
    
    file.close();
    std::cout << "\nLoaded " << userCount << " users from " << USERS_FILE << std::endl;
    return true;
}

// Save accounts (iterates through users and saves their accounts)
bool FileManager::saveAccounts(Admin* admin)
{
    std::ofstream file(ACCOUNTS_FILE);
    if (!file.is_open())
    {
        std::cout << "\nError: Could not open " << ACCOUNTS_FILE << std::endl;
        return false;
    }
    
    // Format: AccountID|OwnerID|Type|Balance|CreationDate|Params
    for (int i = 0; i < admin->getUserCount(); i++)
    {
        User* user = admin->getUser(i);
        if (user != nullptr)
        {
            for (int j = 0; j < user->getAccountCount(); j++)
            {
                Account* acc = user->getAccount(j);
                if (acc != nullptr)
                {
                    file << acc->getAccountID() << "|"
                         << acc->getOwnerID() << "|"
                         << acc->getAccountType() << "|"
                         << acc->getBalance() << "|"
                         << acc->getCreationDate() << "";
                    
                    // Additional parameters based on account type
                    if (acc->getAccountType() == "Savings")
                    {
                        SavingsAccount* savAcc = dynamic_cast<SavingsAccount*>(acc);
                        if (savAcc != nullptr)
                        {
                            file << "|" << savAcc->getInterestRate()
                                 << "|" << savAcc->getMinimumBalance();
                        }
                    }
                    else if (acc->getAccountType() == "Current")
                    {
                        CurrentAccount* currAcc = dynamic_cast<CurrentAccount*>(acc);
                        if (currAcc != nullptr)
                        {
                            file << "|" << currAcc->getOverdraftLimit()
                                 << "|" << currAcc->getOverdraftCharge();
                        }
                    }
                    
                    file << "\n";
                }
            }
        }
    }
    
    file.close();
    std::cout << "\nAccounts saved to " << ACCOUNTS_FILE << std::endl;
    return true;
}

// Load accounts for user (placeholder - would be called from BankSystem)
void FileManager::loadAccountsForUser(User* user)
{
    if (user == nullptr) return;
    
    std::ifstream file(ACCOUNTS_FILE);
    if (!file.is_open())
    {
        return;
    }
    
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string token;
        
        int accountID, ownerID;
        std::string type, creationDate;
        double balance;
        
        std::getline(iss, token, '|');
        accountID = std::stoi(token);
        
        std::getline(iss, token, '|');
        ownerID = std::stoi(token);
        
        if (ownerID != user->getPersonID())
            continue;
        
        std::getline(iss, type, '|');
        
        std::getline(iss, token, '|');
        balance = std::stod(token);
        
        std::getline(iss, creationDate, '|');
        
        // Create appropriate account type
        if (type == "Savings")
        {
            std::getline(iss, token, '|');
            double interestRate = std::stod(token);
            std::getline(iss, token, '|');
            double minimumBalance = std::stod(token);
            
            SavingsAccount* savAcc = new SavingsAccount(accountID, ownerID, 
                                                         creationDate, balance,
                                                         interestRate, minimumBalance);
            user->addAccount(savAcc);
        }
        else if (type == "Current")
        {
            std::getline(iss, token, '|');
            double overdraftLimit = std::stod(token);
            std::getline(iss, token, '|');
            double overdraftCharge = std::stod(token);
            
            CurrentAccount* currAcc = new CurrentAccount(accountID, ownerID,
                                                         creationDate, balance,
                                                         overdraftLimit, overdraftCharge);
            user->addAccount(currAcc);
        }
    }
    
    file.close();
}

// Save transaction to file
bool FileManager::saveTransaction(Account* account)
{
    if (account == nullptr) return false;
    
    std::ofstream file(TRANSACTIONS_FILE, std::ios::app);
    if (!file.is_open())
    {
        std::cout << "\nError: Could not open " << TRANSACTIONS_FILE << std::endl;
        return false;
    }
    
    // Save last transaction
    if (account->getTransactionCount() > 0)
    {
        int lastIndex = account->getTransactionCount() - 1;
        Transaction txn = account->getTransaction(lastIndex);
        
        // Format: TransactionID|AccountID|Type|Amount|BalanceAfter|Timestamp|Status
        file << txn.getTransactionID() << "|"
             << txn.getAccountID() << "|"
             << txn.getType() << "|"
             << txn.getAmount() << "|"
             << txn.getBalanceAfter() << "|"
             << txn.getTimestamp() << "|"
             << txn.getStatus() << "\n";
    }
    
    file.close();
    return true;
}

// Load transactions for account (placeholder)
void FileManager::loadTransactionsForAccount(Account* account)
{
    if (account == nullptr) return;
    
    std::ifstream file(TRANSACTIONS_FILE);
    if (!file.is_open())
    {
        return;
    }
    
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string token;
        
        int txnID, accID;
        std::string type, timestamp, status;
        double amount, balanceAfter;
        
        std::getline(iss, token, '|');
        txnID = std::stoi(token);
        
        std::getline(iss, token, '|');
        accID = std::stoi(token);
        
        if (accID != account->getAccountID())
            continue;
        
        std::getline(iss, type, '|');
        
        std::getline(iss, token, '|');
        amount = std::stod(token);
        
        std::getline(iss, token, '|');
        balanceAfter = std::stod(token);
        
        std::getline(iss, timestamp, '|');
        std::getline(iss, status, '|');
        
        Transaction txn(txnID, accID, type, amount, balanceAfter, timestamp, status);
        account->addTransaction(txn);
    }
    
    file.close();
}

// Log admin activity
bool FileManager::logAdminActivity(const std::string& adminName, const std::string& action,
                                   const std::string& details)
{
    std::ofstream file(ACTIVITY_LOG_FILE, std::ios::app);
    if (!file.is_open())
    {
        std::cout << "\nError: Could not open " << ACTIVITY_LOG_FILE << std::endl;
        return false;
    }
    
    // Format: Timestamp|Admin|Action|Details
    file << getCurrentTimestamp() << "|"
         << adminName << "|"
         << action << "|"
         << details << "\n";
    
    file.close();
    return true;
}
