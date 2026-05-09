#include "Transaction.h"
#include <iostream>
#include <iomanip>

// Default constructor
Transaction::Transaction()
    : transactionID(0), accountID(0), type(""), amount(0.0), 
      balanceAfter(0.0), timestamp(""), status("")
{
}

// Parameterized constructor
Transaction::Transaction(int txnID, int accID, const std::string& txnType,
                         double amt, double balAfter, const std::string& ts, 
                         const std::string& stat)
    : transactionID(txnID), accountID(accID), type(txnType),
      amount(amt), balanceAfter(balAfter), timestamp(ts), status(stat)
{
}

// Destructor
Transaction::~Transaction()
{
}

// Getter implementations
int Transaction::getTransactionID() const
{
    return transactionID;
}

int Transaction::getAccountID() const
{
    return accountID;
}

std::string Transaction::getType() const
{
    return type;
}

double Transaction::getAmount() const
{
    return amount;
}

double Transaction::getBalanceAfter() const
{
    return balanceAfter;
}

std::string Transaction::getTimestamp() const
{
    return timestamp;
}

std::string Transaction::getStatus() const
{
    return status;
}

// Display transaction details
void Transaction::displayTransaction() const
{
    std::cout << "\n=== Transaction Details ===";
    std::cout << "\nTransaction ID: " << transactionID;
    std::cout << "\nType: " << type;
    std::cout << "\nAmount: Rs. " << std::fixed << std::setprecision(2) << amount;
    std::cout << "\nBalance After: Rs. " << balanceAfter;
    std::cout << "\nTimestamp: " << timestamp;
    std::cout << "\nStatus: " << status << std::endl;
}
