#include "SavingsAccount.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

// Constructor
SavingsAccount::SavingsAccount(int accID, int owner, const std::string& date,
                               double initialBalance, double intRate, double minBalance)
    : Account(accID, owner, "Savings", date, initialBalance),
      interestRate(intRate), minimumBalance(minBalance)
{
}

// Destructor
SavingsAccount::~SavingsAccount()
{
}

// Deposit implementation
bool SavingsAccount::deposit(double amount)
{
    if (amount <= 0)
    {
        std::cout << "\nError: Deposit amount must be positive!" << std::endl;
        return false;
    }
    
    balance += amount;
    
    // Get current timestamp
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    std::string timestamp(buffer);
    
    // Create and add transaction
    static int txnID = 1000;
    Transaction txn(txnID++, accountID, "Deposit", amount, balance, timestamp, "Success");
    addTransaction(txn);
    
    std::cout << "\nDeposit successful!" << std::endl;
    std::cout << "Amount deposited: Rs. " << std::fixed << std::setprecision(2) << amount << std::endl;
    std::cout << "New balance: Rs. " << balance << std::endl;
    
    return true;
}

// Withdraw implementation - with minimum balance check
bool SavingsAccount::withdraw(double amount)
{
    if (amount <= 0)
    {
        std::cout << "\nError: Withdrawal amount must be positive!" << std::endl;
        return false;
    }
    
    // Check if withdrawal would violate minimum balance
    if (balance - amount < minimumBalance)
    {
        std::cout << "\nError: Cannot withdraw! Minimum balance must be maintained." << std::endl;
        std::cout << "Current balance: Rs. " << std::fixed << std::setprecision(2) << balance << std::endl;
        std::cout << "Minimum balance required: Rs. " << minimumBalance << std::endl;
        std::cout << "Maximum withdrawable: Rs. " << (balance - minimumBalance) << std::endl;
        return false;
    }
    
    balance -= amount;
    
    // Get current timestamp
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    std::string timestamp(buffer);
    
    // Create and add transaction
    static int txnID = 1000;
    Transaction txn(txnID++, accountID, "Withdraw", amount, balance, timestamp, "Success");
    addTransaction(txn);
    
    std::cout << "\nWithdrawal successful!" << std::endl;
    std::cout << "Amount withdrawn: Rs. " << std::fixed << std::setprecision(2) << amount << std::endl;
    std::cout << "New balance: Rs. " << balance << std::endl;
    
    return true;
}

// Apply monthly interest - specific to Savings Account
void SavingsAccount::applyMonthlyRules()
{
    // Calculate monthly interest (annual rate / 12)
    double monthlyInterest = balance * (interestRate / 12);
    balance += monthlyInterest;
    
    // Get current timestamp
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    std::string timestamp(buffer);
    
    // Record transaction
    static int txnID = 1000;
    Transaction txn(txnID++, accountID, "Interest Credited", monthlyInterest, 
                    balance, timestamp, "Success");
    addTransaction(txn);
    
    std::cout << "\nMonthly interest applied to Account " << accountID << std::endl;
    std::cout << "Interest amount: Rs. " << std::fixed << std::setprecision(2) << monthlyInterest << std::endl;
    std::cout << "New balance: Rs. " << balance << std::endl;
}

// Getters
double SavingsAccount::getInterestRate() const
{
    return interestRate;
}

double SavingsAccount::getMinimumBalance() const
{
    return minimumBalance;
}

// Display account details
void SavingsAccount::displayAccountDetails() const
{
    std::cout << "\n=== Savings Account Details ===";
    std::cout << "\nAccount ID: " << accountID;
    std::cout << "\nOwner ID: " << ownerID;
    std::cout << "\nCreation Date: " << creationDate;
    std::cout << "\nBalance: Rs. " << std::fixed << std::setprecision(2) << balance;
    std::cout << "\nInterest Rate: " << (interestRate * 100) << "%";
    std::cout << "\nMinimum Balance: Rs. " << minimumBalance;
    std::cout << "\nTotal Transactions: " << transactionCount << std::endl;
}
