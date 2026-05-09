#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"
#include <string>

// Concrete class - Savings Account
class SavingsAccount : public Account
{
private:
    double interestRate;            // Annual interest rate (e.g., 0.05 for 5%)
    double minimumBalance;          // Minimum balance requirement

public:
    // Constructor
    SavingsAccount(int accID, int owner, const std::string& date, 
                   double initialBalance, double intRate, double minBalance);
    
    // Destructor
    ~SavingsAccount();
    
    // Override pure virtual methods
    bool deposit(double amount) override;
    bool withdraw(double amount) override;
    void applyMonthlyRules() override;
    
    // Getters for Savings Account specific fields
    double getInterestRate() const;
    double getMinimumBalance() const;
    
    // Display account details
    void displayAccountDetails() const;
};

#endif
