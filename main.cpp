#include <iostream>
#include <string>
#include <limits>
#include "BankSystem.h"
#include "FileManager.h"

using namespace std;

// Helper function to clear input buffer
void clearInputBuffer()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Helper function to get integer input
int getIntInput()
{
    int choice;
    while (!(cin >> choice))
    {
        cout << "\nInvalid input! Please enter a valid number: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    return choice;
}

// Helper function to get double input
double getDoubleInput()
{
    double value;
    while (!(cin >> value))
    {
        cout << "\nInvalid input! Please enter a valid number: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    return value;
}

// Helper function to get string input
string getStringInput()
{
    string input;
    getline(cin, input);
    return input;
}

// Main menu handler
void handleMainMenu()
{
    BankSystem* system = BankSystem::getInstance();
    int choice;
    
    while (true)
    {
        system->displayMainMenu();
        choice = getIntInput();
        
        switch (choice)
        {
            case 1:  // User Registration
            {
                cout << "\n=== User Registration ===";
                cout << "\nEnter username: ";
                string username = getStringInput();
                
                cout << "Enter password: ";
                string password = getStringInput();
                
                cout << "Enter full name: ";
                string name = getStringInput();
                
                cout << "Enter email: ";
                string email = getStringInput();
                
                cout << "Enter phone: ";
                string phone = getStringInput();
                
                system->registerUser(username, password, name, email, phone);
                break;
            }
            
            case 2:  // User Login
            {
                cout << "\n=== User Login ===";
                cout << "\nEnter username: ";
                string username = getStringInput();
                
                cout << "Enter password: ";
                string password = getStringInput();
                
                if (system->loginUser(username, password))
                {
                    handleUserMenu();
                }
                break;
            }
            
            case 3:  // Admin Login
            {
                cout << "\n=== Admin Login ===";
                cout << "\nEnter admin password: ";
                string password = getStringInput();
                
                if (system->loginAdmin(password))
                {
                    handleAdminMenu();
                }
                break;
            }
            
            case 4:  // Exit
            {
                cout << "\n\nSaving all data...";
                system->saveAllData();
                cout << "\nThank you for using Banking Management System!" << endl;
                cout << "Goodbye!" << endl;
                return;
            }
            
            default:
                cout << "\nInvalid choice! Please try again." << endl;
        }
    }
}

// User menu handler
void handleUserMenu()
{
    BankSystem* system = BankSystem::getInstance();
    int choice;
    
    while (system->isUserLoggedIn())
    {
        system->displayUserMenu();
        choice = getIntInput();
        
        switch (choice)
        {
            case 1:  // Create Savings Account
            {
                cout << "\n=== Create Savings Account ===";
                cout << "\nEnter initial balance: Rs. ";
                double initialBalance = getDoubleInput();
                
                cout << "Enter annual interest rate (e.g., 0.05 for 5%): ";
                double interestRate = getDoubleInput();
                
                cout << "Enter minimum balance: Rs. ";
                double minimumBalance = getDoubleInput();
                
                system->createSavingsAccount(initialBalance, interestRate, minimumBalance);
                break;
            }
            
            case 2:  // Create Current Account
            {
                cout << "\n=== Create Current Account ===";
                cout << "\nEnter initial balance: Rs. ";
                double initialBalance = getDoubleInput();
                
                cout << "Enter overdraft limit: Rs. ";
                double overdraftLimit = getDoubleInput();
                
                cout << "Enter overdraft charge: Rs. ";
                double overdraftCharge = getDoubleInput();
                
                system->createCurrentAccount(initialBalance, overdraftLimit, overdraftCharge);
                break;
            }
            
            case 3:  // View Balance
            {
                cout << "\n=== View Balance ===";
                cout << "\nEnter account ID: ";
                int accountID = getIntInput();
                
                system->userViewBalance(accountID);
                break;
            }
            
            case 4:  // Deposit
            {
                cout << "\n=== Deposit ===";
                cout << "\nEnter account ID: ";
                int accountID = getIntInput();
                
                cout << "Enter deposit amount: Rs. ";
                double amount = getDoubleInput();
                
                system->performDeposit(accountID, amount);
                break;
            }
            
            case 5:  // Withdraw
            {
                cout << "\n=== Withdraw ===";
                cout << "\nEnter account ID: ";
                int accountID = getIntInput();
                
                cout << "Enter withdrawal amount: Rs. ";
                double amount = getDoubleInput();
                
                system->performWithdraw(accountID, amount);
                break;
            }
            
            case 6:  // Transfer
            {
                cout << "\n=== Transfer ===";
                cout << "\nEnter source account ID: ";
                int fromAccountID = getIntInput();
                
                cout << "Enter recipient account ID: ";
                int toAccountID = getIntInput();
                
                cout << "Enter transfer amount: Rs. ";
                double amount = getDoubleInput();
                
                system->performTransfer(fromAccountID, toAccountID, amount);
                break;
            }
            
            case 7:  // View Transactions
            {
                cout << "\n=== View Transactions ===";
                cout << "\nEnter account ID: ";
                int accountID = getIntInput();
                
                system->userViewTransactions(accountID);
                break;
            }
            
            case 8:  // View All Accounts
            {
                system->userViewAllAccounts();
                break;
            }
            
            case 9:  // View Profile
            {
                system->userViewDetails();
                break;
            }
            
            case 10:  // Logout
            {
                system->logout();
                cout << "\nReturning to main menu..." << endl;
                return;
            }
            
            default:
                cout << "\nInvalid choice! Please try again." << endl;
        }
    }
}

// Admin menu handler
void handleAdminMenu()
{
    BankSystem* system = BankSystem::getInstance();
    int choice;
    
    while (system->isAdminLoggedIn())
    {
        system->displayAdminMenu();
        choice = getIntInput();
        
        switch (choice)
        {
            case 1:  // View All Accounts
            {
                system->adminViewAllAccounts();
                break;
            }
            
            case 2:  // View All Users
            {
                system->adminViewAllUsers();
                break;
            }
            
            case 3:  // View User Details
            {
                cout << "\n=== View User Details ===";
                cout << "\nEnter user ID: ";
                int userID = getIntInput();
                
                system->adminViewUserDetails(userID);
                break;
            }
            
            case 4:  // View Activity Log
            {
                system->adminViewActivityLog();
                break;
            }
            
            case 5:  // Apply Monthly Rules
            {
                cout << "\n=== Apply Monthly Rules ===";
                cout << "\nApplying monthly rules to all accounts...";
                
                // Get all users and apply monthly rules
                for (int i = 0; i < 50; i++)
                {
                    User* user = system->getCurrentLoggedInAdmin()->getUser(i);
                    if (user != nullptr)
                    {
                        for (int j = 0; j < user->getAccountCount(); j++)
                        {
                            Account* account = user->getAccount(j);
                            if (account != nullptr)
                            {
                                account->applyMonthlyRules();
                            }
                        }
                    }
                }
                
                cout << "\nMonthly rules applied to all accounts!" << endl;
                
                FileManager::logAdminActivity("Admin", "MONTHLY_RULES_APPLIED",
                                             "Applied monthly rules to all accounts");
                break;
            }
            
            case 6:  // Logout
            {
                system->logout();
                cout << "\nReturning to main menu..." << endl;
                return;
            }
            
            default:
                cout << "\nInvalid choice! Please try again." << endl;
        }
    }
}

// Main function
int main()
{
    cout << "\n\n" << string(50, '=');
    cout << "\n" << string(10, ' ') << "BANKING MANAGEMENT SYSTEM";
    cout << "\n" << string(50, '=');
    
    // Get singleton instance
    BankSystem* system = BankSystem::getInstance();
    
    // Load any existing data
    system->loadAllData();
    
    // Start main menu loop
    handleMainMenu();
    
    return 0;
}
