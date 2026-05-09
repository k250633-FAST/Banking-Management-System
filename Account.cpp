#include "Account.h"
#include <iostream>
#include <iomanip>

// Protected constructor
Account::Account(int accID, int owner, const std::string& type,
                 const std::string& date, double initialBalance)
    : accountID(accID), ownerID(owner), accountType(type),
      creationDate(date), balance(initialBalance), transactionCount(0)
{
}

// Pure virtual destructor implementation
Account::~Account()
{
}

// Add transaction to history
void Account::addTransaction(const Transaction& txn)
{
    if (transactionCount < 100)
    {
        transactions[transactionCount] = txn;
        transactionCount++;
    }
    else
    {
        std::cout << "Transaction history full!" << std::endl;
    }
}

// Display current balance
void Account::displayBalance() const
{
    std::cout << "\n=== Account Balance ===";
    std::cout << "\nAccount ID: " << accountID;
    std::cout << "\nAccount Type: " << accountType;
    std::cout << "\nBalance: Rs. " << std::fixed << std::setprecision(2) << balance << std::endl;
}

// Display transaction history
void Account::displayTransactionHistory() const
{
    std::cout << "\n=== Transaction History (Account ID: " << accountID << ") ===";
    if (transactionCount == 0)
    {
        std::cout << "\nNo transactions yet." << std::endl;
        return;
    }
    
    for (int i = 0; i < transactionCount; i++)
    {
        std::cout << "\n--- Transaction " << (i + 1) << " ---";
        std::cout << "\nType: " << transactions[i].getType();
        std::cout << "\nAmount: Rs. " << std::fixed << std::setprecision(2) 
                  << transactions[i].getAmount();
        std::cout << "\nStatus: " << transactions[i].getStatus();
        std::cout << "\nTimestamp: " << transactions[i].getTimestamp();
    }
    std::cout << std::endl;
}

// Getter implementations
int Account::getAccountID() const
{
    return accountID;
}

int Account::getOwnerID() const
{
    return ownerID;
}

std::string Account::getAccountType() const
{
    return accountType;
}

std::string Account::getCreationDate() const
{
    return creationDate;
}

double Account::getBalance() const
{
    return balance;
}

int Account::getTransactionCount() const
{
    return transactionCount;
}

Transaction Account::getTransaction(int index) const
{
    if (index >= 0 && index < transactionCount)
    {
        return transactions[index];
    }
    return Transaction();
}
