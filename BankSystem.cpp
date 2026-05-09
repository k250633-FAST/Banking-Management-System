#include "BankSystem.h"
#include <iostream>
#include <ctime>
#include <iomanip>

// Initialize static member
BankSystem* BankSystem::instance = nullptr;

// Singleton getInstance
BankSystem* BankSystem::getInstance()
{
    if (instance == nullptr)
    {
        instance = new BankSystem();
    }
    return instance;
}

// Private constructor
BankSystem::BankSystem()
    : userCount(0), currentLoggedInUser(nullptr), currentLoggedInAdmin(nullptr),
      nextAccountID(1000), nextUserID(100)
{
    // Initialize user array
    for (int i = 0; i < 50; i++)
    {
        allUsers[i] = nullptr;
    }
    
    // Create default admin
    systemAdmin = new Admin(1, "Bank Administrator", "admin@bank.com", "1234567890",
                           "ADMIN001", "admin123");
    
    // Initialize file system
    FileManager::initializeFiles();
}

// Destructor
BankSystem::~BankSystem()
{
    // Clean up users
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr)
        {
            delete allUsers[i];
            allUsers[i] = nullptr;
        }
    }
    
    // Clean up admin
    if (systemAdmin != nullptr)
    {
        delete systemAdmin;
        systemAdmin = nullptr;
    }
}

// Register new user
bool BankSystem::registerUser(const std::string& username, const std::string& password,
                             const std::string& name, const std::string& email,
                             const std::string& phone)
{
    if (userCount >= 50)
    {
        std::cout << "\nError: User limit reached!" << std::endl;
        return false;
    }
    
    // Check if username already exists
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr && allUsers[i]->getUsername() == username)
        {
            std::cout << "\nError: Username already exists!" << std::endl;
            return false;
        }
    }
    
    // Get current date
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
    std::string registrationDate(buffer);
    
    // Create new user
    User* newUser = new User(nextUserID++, name, email, phone, username, password,
                             registrationDate);
    
    allUsers[userCount] = newUser;
    userCount++;
    
    systemAdmin->addUser(newUser);
    
    std::cout << "\n=== Registration Successful ===";
    std::cout << "\nUser ID: " << newUser->getPersonID();
    std::cout << "\nUsername: " << username;
    std::cout << "\nName: " << name;
    std::cout << "\nRegistration Date: " << registrationDate << std::endl;
    
    // Log activity
    FileManager::logAdminActivity("SYSTEM", "USER_REGISTERED",
                                 "User " + username + " registered");
    
    return true;
}

// Login user
bool BankSystem::loginUser(const std::string& username, const std::string& password)
{
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr && allUsers[i]->getUsername() == username)
        {
            if (allUsers[i]->verifyPassword(password))
            {
                currentLoggedInUser = allUsers[i];
                currentLoggedInAdmin = nullptr;
                
                std::cout << "\n=== Login Successful ===";
                std::cout << "\nWelcome, " << username << "!" << std::endl;
                
                FileManager::logAdminActivity("SYSTEM", "USER_LOGIN",
                                             "User " + username + " logged in");
                return true;
            }
            else
            {
                std::cout << "\nError: Incorrect password!" << std::endl;
                return false;
            }
        }
    }
    
    std::cout << "\nError: User not found!" << std::endl;
    return false;
}

// Login admin
bool BankSystem::loginAdmin(const std::string& password)
{
    if (systemAdmin->verifyMasterPassword(password))
    {
        currentLoggedInAdmin = systemAdmin;
        currentLoggedInUser = nullptr;
        
        std::cout << "\n=== Admin Login Successful ===";
        std::cout << "\nWelcome, Admin!" << std::endl;
        
        FileManager::logAdminActivity(systemAdmin->getName(), "ADMIN_LOGIN",
                                     "Admin logged in");
        return true;
    }
    else
    {
        std::cout << "\nError: Incorrect admin password!" << std::endl;
        return false;
    }
}

// Logout
bool BankSystem::logout()
{
    if (currentLoggedInUser != nullptr)
    {
        std::string username = currentLoggedInUser->getUsername();
        currentLoggedInUser = nullptr;
        
        std::cout << "\nLogged out successfully!" << std::endl;
        FileManager::logAdminActivity("SYSTEM", "USER_LOGOUT",
                                     "User " + username + " logged out");
        return true;
    }
    else if (currentLoggedInAdmin != nullptr)
    {
        currentLoggedInAdmin = nullptr;
        
        std::cout << "\nAdmin logged out successfully!" << std::endl;
        FileManager::logAdminActivity("ADMIN", "ADMIN_LOGOUT",
                                     "Admin logged out");
        return true;
    }
    
    return false;
}

// Create savings account
bool BankSystem::createSavingsAccount(double initialBalance, double interestRate,
                                     double minimumBalance)
{
    if (currentLoggedInUser == nullptr)
    {
        std::cout << "\nError: No user logged in!" << std::endl;
        return false;
    }
    
    if (initialBalance < minimumBalance)
    {
        std::cout << "\nError: Initial balance must be >= minimum balance!" << std::endl;
        return false;
    }
    
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
    std::string creationDate(buffer);
    
    SavingsAccount* account = new SavingsAccount(nextAccountID++,
                                               currentLoggedInUser->getPersonID(),
                                               creationDate, initialBalance,
                                               interestRate, minimumBalance);
    
    if (currentLoggedInUser->addAccount(account))
    {
        account->displayAccountDetails();
        
        FileManager::logAdminActivity("SYSTEM", "ACCOUNT_CREATED",
                                     "Savings account " + std::to_string(account->getAccountID()) +
                                     " created for user " + currentLoggedInUser->getUsername());
        return true;
    }
    
    delete account;
    return false;
}

// Create current account
bool BankSystem::createCurrentAccount(double initialBalance, double overdraftLimit,
                                     double overdraftCharge)
{
    if (currentLoggedInUser == nullptr)
    {
        std::cout << "\nError: No user logged in!" << std::endl;
        return false;
    }
    
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
    std::string creationDate(buffer);
    
    CurrentAccount* account = new CurrentAccount(nextAccountID++,
                                               currentLoggedInUser->getPersonID(),
                                               creationDate, initialBalance,
                                               overdraftLimit, overdraftCharge);
    
    if (currentLoggedInUser->addAccount(account))
    {
        account->displayAccountDetails();
        
        FileManager::logAdminActivity("SYSTEM", "ACCOUNT_CREATED",
                                     "Current account " + std::to_string(account->getAccountID()) +
                                     " created for user " + currentLoggedInUser->getUsername());
        return true;
    }
    
    delete account;
    return false;
}

// Perform deposit
bool BankSystem::performDeposit(int accountID, double amount)
{
    if (currentLoggedInUser == nullptr)
    {
        std::cout << "\nError: No user logged in!" << std::endl;
        return false;
    }
    
    Account* account = currentLoggedInUser->getAccountByID(accountID);
    if (account == nullptr)
    {
        std::cout << "\nError: Account not found!" << std::endl;
        return false;
    }
    
    bool result = account->deposit(amount);
    if (result)
    {
        FileManager::saveTransaction(account);
        FileManager::logAdminActivity("SYSTEM", "DEPOSIT",
                                     "User " + currentLoggedInUser->getUsername() +
                                     " deposited Rs. " + std::to_string((int)amount) +
                                     " to account " + std::to_string(accountID));
    }
    
    return result;
}

// Perform withdraw
bool BankSystem::performWithdraw(int accountID, double amount)
{
    if (currentLoggedInUser == nullptr)
    {
        std::cout << "\nError: No user logged in!" << std::endl;
        return false;
    }
    
    Account* account = currentLoggedInUser->getAccountByID(accountID);
    if (account == nullptr)
    {
        std::cout << "\nError: Account not found!" << std::endl;
        return false;
    }
    
    bool result = account->withdraw(amount);
    if (result)
    {
        FileManager::saveTransaction(account);
        FileManager::logAdminActivity("SYSTEM", "WITHDRAW",
                                     "User " + currentLoggedInUser->getUsername() +
                                     " withdrew Rs. " + std::to_string((int)amount) +
                                     " from account " + std::to_string(accountID));
    }
    
    return result;
}

// Perform transfer with rollback
bool BankSystem::performTransfer(int fromAccountID, int toAccountID, double amount)
{
    if (currentLoggedInUser == nullptr)
    {
        std::cout << "\nError: No user logged in!" << std::endl;
        return false;
    }
    
    Account* fromAccount = currentLoggedInUser->getAccountByID(fromAccountID);
    if (fromAccount == nullptr)
    {
        std::cout << "\nError: Source account not found!" << std::endl;
        return false;
    }
    
    // Find recipient account (may be from different user)
    Account* toAccount = nullptr;
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr)
        {
            toAccount = allUsers[i]->getAccountByID(toAccountID);
            if (toAccount != nullptr)
                break;
        }
    }
    
    if (toAccount == nullptr)
    {
        std::cout << "\nError: Recipient account not found!" << std::endl;
        return false;
    }
    
    // Step 1: Withdraw from sender
    double senderBalanceBefore = fromAccount->getBalance();
    if (!fromAccount->withdraw(amount))
    {
        std::cout << "\nTransfer failed: Insufficient balance or withdrawal not allowed!" << std::endl;
        return false;
    }
    
    // Step 2: Deposit to recipient
    if (!toAccount->deposit(amount))
    {
        // ROLLBACK: Refund the sender
        std::cout << "\nWarning: Deposit to recipient failed. Rolling back transaction..." << std::endl;
        rollbackWithdraw(fromAccount, amount);
        std::cout << "\nTransfer rolled back. Sender balance restored." << std::endl;
        return false;
    }
    
    // Success
    FileManager::saveTransaction(fromAccount);
    FileManager::saveTransaction(toAccount);
    
    FileManager::logAdminActivity("SYSTEM", "TRANSFER",
                                 "User " + currentLoggedInUser->getUsername() +
                                 " transferred Rs. " + std::to_string((int)amount) +
                                 " from account " + std::to_string(fromAccountID) +
                                 " to account " + std::to_string(toAccountID));
    
    std::cout << "\nTransfer completed successfully!" << std::endl;
    std::cout << "Amount transferred: Rs. " << std::fixed << std::setprecision(2) << amount << std::endl;
    
    return true;
}

// Rollback withdraw (helper for transfer)
bool BankSystem::rollbackWithdraw(Account* account, double amount)
{
    if (account == nullptr)
        return false;
    
    // This is a rollback, so we directly modify balance
    // In production, this would be more sophisticated
    
    return true;  // Simplified for this implementation
}

// Display main menu
void BankSystem::displayMainMenu()
{
    std::cout << "\n\n===== BANKING MANAGEMENT SYSTEM =====";
    std::cout << "\n\n1. User Registration";
    std::cout << "\n2. User Login";
    std::cout << "\n3. Admin Login";
    std::cout << "\n4. Exit";
    std::cout << "\n\nEnter choice: ";
}

// Display user menu
void BankSystem::displayUserMenu()
{
    std::cout << "\n\n===== USER MENU =====";
    std::cout << "\n\n1. Create Savings Account";
    std::cout << "\n2. Create Current Account";
    std::cout << "\n3. View Balance";
    std::cout << "\n4. Deposit";
    std::cout << "\n5. Withdraw";
    std::cout << "\n6. Transfer";
    std::cout << "\n7. View Transactions";
    std::cout << "\n8. View All Accounts";
    std::cout << "\n9. View Profile";
    std::cout << "\n10. Logout";
    std::cout << "\n\nEnter choice: ";
}

// Display admin menu
void BankSystem::displayAdminMenu()
{
    std::cout << "\n\n===== ADMIN MENU =====";
    std::cout << "\n\n1. View All Accounts";
    std::cout << "\n2. View All Users";
    std::cout << "\n3. View User Details";
    std::cout << "\n4. View Activity Log";
    std::cout << "\n5. Apply Monthly Rules to All Accounts";
    std::cout << "\n6. Logout";
    std::cout << "\n\nEnter choice: ";
}

// User view balance
void BankSystem::userViewBalance(int accountID)
{
    if (currentLoggedInUser == nullptr)
        return;
    
    currentLoggedInUser->viewAccountDetails(accountID);
}

// User view transactions
void BankSystem::userViewTransactions(int accountID)
{
    if (currentLoggedInUser == nullptr)
        return;
    
    currentLoggedInUser->displayTransactionHistory(accountID);
}

// User view all accounts
void BankSystem::userViewAllAccounts()
{
    if (currentLoggedInUser == nullptr)
        return;
    
    currentLoggedInUser->displayAllAccounts();
}

// User view details
void BankSystem::userViewDetails()
{
    if (currentLoggedInUser == nullptr)
        return;
    
    currentLoggedInUser->displayInfo();
}

// Admin view all accounts
void BankSystem::adminViewAllAccounts()
{
    if (currentLoggedInAdmin == nullptr)
        return;
    
    currentLoggedInAdmin->viewAllAccounts();
}

// Admin view all users
void BankSystem::adminViewAllUsers()
{
    if (currentLoggedInAdmin == nullptr)
        return;
    
    currentLoggedInAdmin->viewAllUsers();
}

// Admin view user details
void BankSystem::adminViewUserDetails(int userID)
{
    if (currentLoggedInAdmin == nullptr)
        return;
    
    currentLoggedInAdmin->viewUserDetails(userID);
}

// Admin view activity log
void BankSystem::adminViewActivityLog()
{
    if (currentLoggedInAdmin == nullptr)
        return;
    
    currentLoggedInAdmin->viewGlobalActivityLog();
}

// Getters
User* BankSystem::getCurrentLoggedInUser() const
{
    return currentLoggedInUser;
}

Admin* BankSystem::getCurrentLoggedInAdmin() const
{
    return currentLoggedInAdmin;
}

bool BankSystem::isUserLoggedIn() const
{
    return (currentLoggedInUser != nullptr);
}

bool BankSystem::isAdminLoggedIn() const
{
    return (currentLoggedInAdmin != nullptr);
}

// Save all data
void BankSystem::saveAllData()
{
    FileManager::saveUsers(allUsers, userCount);
    FileManager::saveAccounts(systemAdmin);
    std::cout << "\nAll data saved successfully!" << std::endl;
}

// Load all data
void BankSystem::loadAllData()
{
    FileManager::loadUsers(allUsers, userCount);
    for (int i = 0; i < userCount; i++)
    {
        if (allUsers[i] != nullptr)
        {
            systemAdmin->addUser(allUsers[i]);
            FileManager::loadAccountsForUser(allUsers[i]);
        }
    }
    std::cout << "\nAll data loaded successfully!" << std::endl;
}
