#include "CurrentAccount.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

// Constructor
CurrentAccount::CurrentAccount(int accID, int owner, const std::string& date,
                               double initialBalance, double ovLimit, double ovCharge)
    : Account(accID, owner, "Current", date, initialBalance),
      overdraftLimit(ovLimit), overdraftCharge(ovCharge)
{
}

// Destructor
CurrentAccount::~CurrentAccount()
{
}

// Deposit implementation
bool CurrentAccount::deposit(double amount)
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
    static int txnID = 2000;
    Transaction txn(txnID++, accountID, "Deposit", amount, balance, timestamp, "Success");
    addTransaction(txn);
    
    std::cout << "\nDeposit successful!" << std::endl;
    std::cout << "Amount deposited: Rs. " << std::fixed << std::setprecision(2) << amount << std::endl;
    std::cout << "New balance: Rs. " << balance << std::endl;
    
    return true;
}

// Withdraw implementation - with overdraft allowed
bool CurrentAccount::withdraw(double amount)
{
    if (amount <= 0)
    {
        std::cout << "\nError: Withdrawal amount must be positive!" << std::endl;
        return false;
    }
    
    // Check if withdrawal exceeds balance + overdraft limit
    if (amount > (balance + overdraftLimit))
    {
        std::cout << "\nError: Withdrawal exceeds available balance + overdraft limit!" << std::endl;
        std::cout << "Current balance: Rs. " << std::fixed << std::setprecision(2) << balance << std::endl;
        std::cout << "Overdraft limit: Rs. " << overdraftLimit << std::endl;
        std::cout << "Maximum withdrawable: Rs. " << (balance + overdraftLimit) << std::endl;
        return false;
    }
    
    bool isOverdraft = false;
    double chargeApplied = 0;
    
    // Check if this withdrawal causes overdraft
    if (balance - amount < 0)
    {
        isOverdraft = true;
        chargeApplied = overdraftCharge;
        balance -= (amount + chargeApplied);
        
        std::cout << "\nWarning: Overdraft used!" << std::endl;
        std::cout << "Overdraft charge applied: Rs. " << std::fixed << std::setprecision(2) 
                  << chargeApplied << std::endl;
    }
    else
    {
        balance -= amount;
    }
    
    // Get current timestamp
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    std::string timestamp(buffer);
    
    // Create and add transaction
    static int txnID = 2000;
    double totalAmount = amount + chargeApplied;
    Transaction txn(txnID++, accountID, "Withdraw", totalAmount, balance, timestamp, "Success");
    addTransaction(txn);
    
    std::cout << "\nWithdrawal successful!" << std::endl;
    std::cout << "Amount withdrawn: Rs. " << std::fixed << std::setprecision(2) << amount << std::endl;
    std::cout << "New balance: Rs. " << balance << std::endl;
    
    return true;
}

// Apply monthly rules - charge maintenance fee if in overdraft
void CurrentAccount::applyMonthlyRules()
{
    // If balance is negative (in overdraft), apply overdraft charge
    if (balance < 0)
    {
        balance -= overdraftCharge;
        
        // Get current timestamp
        time_t now = time(0);
        struct tm* timeinfo = localtime(&now);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
        std::string timestamp(buffer);
        
        // Record transaction
        static int txnID = 2000;
        Transaction txn(txnID++, accountID, "Overdraft Charge", overdraftCharge,
                        balance, timestamp, "Success");
        addTransaction(txn);
        
        std::cout << "\nMonthly overdraft charge applied to Account " << accountID << std::endl;
        std::cout << "Charge amount: Rs. " << std::fixed << std::setprecision(2) 
                  << overdraftCharge << std::endl;
        std::cout << "New balance: Rs. " << balance << std::endl;
    }
    else
    {
        std::cout << "\nNo overdraft charges for Account " << accountID 
                  << " (positive balance maintained)" << std::endl;
    }
}

// Getters
double CurrentAccount::getOverdraftLimit() const
{
    return overdraftLimit;
}

double CurrentAccount::getOverdraftCharge() const
{
    return overdraftCharge;
}

// Display account details
void CurrentAccount::displayAccountDetails() const
{
    std::cout << "\n=== Current Account Details ===";
    std::cout << "\nAccount ID: " << accountID;
    std::cout << "\nOwner ID: " << ownerID;
    std::cout << "\nCreation Date: " << creationDate;
    std::cout << "\nBalance: Rs. " << std::fixed << std::setprecision(2) << balance;
    std::cout << "\nOverdraft Limit: Rs. " << overdraftLimit;
    std::cout << "\nOverdraft Charge: Rs. " << overdraftCharge;
    std::cout << "\nTotal Transactions: " << transactionCount << std::endl;
}
