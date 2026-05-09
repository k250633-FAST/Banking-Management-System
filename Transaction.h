#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

// Immutable transaction record class
class Transaction
{
private:
    int transactionID;
    int accountID;
    std::string type;           // "Deposit", "Withdraw", "Transfer"
    double amount;
    double balanceAfter;
    std::string timestamp;
    std::string status;         // "Success", "Failed", "Pending"

public:
    // Constructor
    Transaction();
    Transaction(int txnID, int accID, const std::string& txnType, 
                double amt, double balAfter, const std::string& ts, const std::string& stat);
    
    // Destructor
    ~Transaction();
    
    // Getters (all const - transaction is immutable)
    int getTransactionID() const;
    int getAccountID() const;
    std::string getType() const;
    double getAmount() const;
    double getBalanceAfter() const;
    std::string getTimestamp() const;
    std::string getStatus() const;
    
    // Display transaction details
    void displayTransaction() const;
};

#endif
