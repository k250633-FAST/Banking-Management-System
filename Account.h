#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <ctime>
#include "Transaction.h"

// Forward declaration
class FileManager;

// Abstract base class for all account types
class Account
{
protected:
    int accountID;
    int ownerID;
    std::string accountType;        // "Savings", "Current"
    std::string creationDate;
    double balance;
    Transaction transactions[100];
    int transactionCount;

    // Protected constructor (cannot instantiate directly)
    Account(int accID, int owner, const std::string& type, 
            const std::string& date, double initialBalance);

public:
    // Pure virtual destructor
    virtual ~Account() = 0;
    
    // Pure virtual methods - polymorphic behavior
    virtual bool deposit(double amount) = 0;
    virtual bool withdraw(double amount) = 0;
    virtual void applyMonthlyRules() = 0;
    
    // Concrete methods
    void addTransaction(const Transaction& txn);
    void displayBalance() const;
    void displayTransactionHistory() const;
    
    // Getters
    int getAccountID() const;
    int getOwnerID() const;
    std::string getAccountType() const;
    std::string getCreationDate() const;
    double getBalance() const;
    int getTransactionCount() const;
    Transaction getTransaction(int index) const;
    
    // Friend class for file persistence
    friend class FileManager;
};

#endif
